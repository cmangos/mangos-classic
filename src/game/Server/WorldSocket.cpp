/*
 * This file is part of the CMaNGOS Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 */

#include "Server/WorldSocket.h"
#include "Common.h"

#include "Util/Util.h"
#include "World/World.h"
#include "Server/WorldPacket.h"
#include "Globals/SharedDefines.h"
#include "Util/ByteBuffer.h"
#include "Server/Opcodes.h"
#include "Server/PacketLog.h"
#include "Database/DatabaseEnv.h"
#include "Auth/CryptoHash.h"
#include "Server/WorldSession.h"
#include "Log/Log.h"
#include "Server/DBCStores.h"
#include "Util/CommonDefines.h"
#include "Anticheat/Anticheat.hpp"
#include "Config/Config.h"

#include <algorithm>
#include <cctype>
#include <chrono>
#include <cstdlib>
#include <functional>
#include <limits>
#include <memory>

#include <boost/asio.hpp>
#include <cm/net/Address.h>
#include <utility>
#include <vector>

namespace
{
    // size (big endian) and opcode (little endian); the size counts what follows it
    constexpr std::size_t CLIENT_HEADER_SIZE = 2 + 4;
    constexpr std::size_t SERVER_HEADER_SIZE = 2 + 2;
    constexpr uint32 MAX_CLIENT_PACKET_SIZE = 0x2800;

    // a client has this long to send CMSG_AUTH_SESSION
    constexpr std::chrono::seconds AUTH_TIMEOUT(30);

    void AddToHistory(std::deque<uint32>& history, uint32 opcode)
    {
        history.push_front(opcode);
        if (history.size() > 50)
            history.resize(30);
    }
}

std::vector<uint32> WorldSocket::m_packetCooldowns(NUM_MSG_TYPES, 0);

void WorldSocket::LoadPacketCooldowns()
{
    std::fill(m_packetCooldowns.begin(), m_packetCooldowns.end(), 0);

    std::string const list = sConfig.GetStringDefault("Network.PacketCooldowns", "CMSG_WHO:5000 CMSG_WHOIS:5000");
    for (std::string const& entry : StrSplit(list, " "))
    {
        std::string::size_type const colon = entry.find(':');
        char* end = nullptr;
        unsigned long long const cooldown = colon == std::string::npos ? 0 : std::strtoull(entry.c_str() + colon + 1, &end, 10);
        if (colon == std::string::npos || !std::isdigit(static_cast<unsigned char>(entry[colon + 1])) || *end != '\0'
            || cooldown > std::numeric_limits<uint32>::max())
        {
            sLog.outError("Network.PacketCooldowns: '%s' is not OPCODE_NAME:milliseconds, ignored.", entry.c_str());
            continue;
        }

        std::string const name = entry.substr(0, colon);
        uint32 opcode = 0;
        while (opcode < NUM_MSG_TYPES && name != opcodeTable[opcode].name)
            ++opcode;

        if (opcode == NUM_MSG_TYPES || opcodeTable[opcode].status == STATUS_NEVER)
        {
            sLog.outError("Network.PacketCooldowns: '%s' is not an opcode the server handles, ignored.", name.c_str());
            continue;
        }

        m_packetCooldowns[opcode] = uint32(cooldown);
    }
}

std::deque<uint32> WorldSocket::GetOutOpcodeHistory()
{
    std::lock_guard<std::mutex> guard(m_historyMutex);
    return m_opcodeHistoryOut;
}

std::deque<uint32> WorldSocket::GetIncOpcodeHistory()
{
    std::lock_guard<std::mutex> guard(m_historyMutex);
    return m_opcodeHistoryInc;
}

WorldSocket::WorldSocket(std::shared_ptr<cm::net::Connection> connection) : m_connection(std::move(connection)),
    m_remoteEndpoint(m_connection->address() + ":" + std::to_string(m_connection->port())), m_closed(false),
    m_lastPingTime(std::chrono::system_clock::time_point::min()), m_overSpeedPings(0), m_session(nullptr), m_seed(urand()), m_loggingPackets(false)
{
}

void WorldSocket::Close()
{
    m_closed = true;
    m_connection->close_after_sending();
}

void WorldSocket::FinalizeSession()
{
    std::lock_guard<std::mutex> guard(m_sessionMutex);
    m_session = nullptr;
}

void WorldSocket::SendPacket(const WorldPacket& pct)
{
    if (IsClosed())
        return;

    if (sPacketLog->CanLogPacket() && IsLoggingPackets())
        sPacketLog->LogPacket(pct, SERVER_TO_CLIENT, cm::net::parse_address(GetRemoteAddress()).value_or(boost::asio::ip::address()), m_connection->port());

    // Dump outgoing packet.
    sLog.outWorldPacketDump(GetRemoteEndpoint().c_str(), pct.GetOpcode(), pct.GetOpcodeName(), pct, false);

    {
        std::lock_guard<std::mutex> guard(m_historyMutex);
        AddToHistory(m_opcodeHistoryOut, pct.GetOpcode());
    }

    // Written in place, one packet at a time whatever the threads: the headers are encrypted in the order in which they leave
    m_connection->send(SERVER_HEADER_SIZE + pct.size(), [&](std::span<uint8> out)
    {
        std::size_t const size = pct.size() + 2;
        out[0] = uint8(size >> 8);
        out[1] = uint8(size);
        out[2] = uint8(pct.GetOpcode());
        out[3] = uint8(pct.GetOpcode() >> 8);
        m_crypt.EncryptSend(out.data(), SERVER_HEADER_SIZE);

        if (!pct.empty())
            std::memcpy(out.data() + SERVER_HEADER_SIZE, pct.contents(), pct.size());
    });
}

boost::asio::awaitable<void> WorldSocket::Run()
{
    if (!sConfig.GetBoolDefault("Network.TcpNodelay", true))
    {
        boost::system::error_code ec;
        m_connection->socket().set_option(boost::asio::ip::tcp::no_delay(false), ec);
    }

    // Send startup packet.
    WorldPacket packet(SMSG_AUTH_CHALLENGE, 4);
    packet << m_seed;
    SendPacket(packet);

    m_connection->expires_after(AUTH_TIMEOUT);

    while (true)
    {
        auto const header = co_await m_connection->read(CLIENT_HEADER_SIZE);
        if (!header)
        {
            DETAIL_LOG("WorldSocket: %s: %s", GetRemoteEndpoint().c_str(), std::string(cm::net::to_string(header.error())).c_str());
            break;
        }

        // only the network reads, one packet after the other
        uint8 clear[CLIENT_HEADER_SIZE];
        std::copy(header->begin(), header->end(), clear);
        m_crypt.DecryptRecv(clear, CLIENT_HEADER_SIZE);

        uint32 const size = (uint32(clear[0]) << 8) | clear[1];
        uint32 const cmd = uint32(clear[2]) | (uint32(clear[3]) << 8) | (uint32(clear[4]) << 16) | (uint32(clear[5]) << 24);

        if (size < 4 || size > MAX_CLIENT_PACKET_SIZE || cmd >= NUM_MSG_TYPES)
        {
            sLog.outError("WorldSocket::Run: client %s sent malformed packet size = %u , cmd = %u", GetRemoteEndpoint().c_str(), size, cmd);
            break;
        }

        auto const body = co_await m_connection->read(size - 4);
        if (!body)
            break;

        std::unique_ptr<WorldPacket> pct = std::make_unique<WorldPacket>(static_cast<Opcodes>(cmd), body->size());
        if (!body->empty())
            pct->append(body->data(), body->size());

        if (!ProcessPacket(std::move(pct)))
            break;
    }

    m_closed = true;
}

bool WorldSocket::ProcessPacket(std::unique_ptr<WorldPacket> pct)
{
    Opcodes const opcode = pct->GetOpcode();

    if (sPacketLog->CanLogPacket() && IsLoggingPackets())
        sPacketLog->LogPacket(*pct, CLIENT_TO_SERVER, cm::net::parse_address(GetRemoteAddress()).value_or(boost::asio::ip::address()), m_connection->port());

    sLog.outWorldPacketDump(GetRemoteEndpoint().c_str(), pct->GetOpcode(), pct->GetOpcodeName(), *pct, true);

    if (m_packetCooldowns[opcode])
    {
        auto now = std::chrono::time_point_cast<std::chrono::milliseconds>(Clock::now());
        if (now < m_lastPacket[opcode])                     // packet on cooldown
            return true;

        // start cooldown and allow execution
        m_lastPacket[opcode] = now + std::chrono::milliseconds(m_packetCooldowns[opcode]);
    }

    try
    {
        switch (opcode)
        {
            case CMSG_AUTH_SESSION:
                if (m_session)
                {
                    sLog.outError("WorldSocket::ProcessPacket: Player send CMSG_AUTH_SESSION again");
                    return false;
                }

                if (!HandleAuthSession(*pct))
                    return false;

                m_connection->expires_never();
                return true;
            case CMSG_PING:
                return HandlePing(*pct);
            default:
                break;
        }

        {
            std::lock_guard<std::mutex> guard(m_historyMutex);
            AddToHistory(m_opcodeHistoryInc, pct->GetOpcode());
        }

        std::lock_guard<std::mutex> guard(m_sessionMutex);
        if (!m_session)
        {
            sLog.outError("WorldSocket::ProcessPacket: Client not authed opcode = %u", uint32(opcode));
            return false;
        }

        m_session->QueuePacket(std::move(pct));
    }
    catch (ByteBufferException&)
    {
        std::lock_guard<std::mutex> guard(m_sessionMutex);
        int32 const accountId = m_session ? int32(m_session->GetAccountId()) : -1;

        sLog.outError("WorldSocket::ProcessPacket ByteBufferException occured while parsing an instant handled packet (opcode: %u) from client %s, accountid=%i.",
                      opcode, GetRemoteAddress().c_str(), accountId);

        if (pct && sLog.HasLogLevelOrHigher(LOG_LVL_DEBUG))
        {
            DEBUG_LOG("Dumping error-causing packet:");
            pct->hexlike();
        }

        if (sWorld.getConfig(CONFIG_BOOL_KICK_PLAYER_ON_BAD_PACKET))
        {
            DETAIL_LOG("Disconnecting session [account id %i / address %s] for badly formatted packet.", accountId, GetRemoteAddress().c_str());
            return false;
        }
    }

    return true;
}

bool WorldSocket::HandleAuthSession(WorldPacket& recvPacket)
{
    // NOTE: ATM the socket is singlethread, have this in mind ...
    uint8 digest[20];
    uint32 clientSeed;
    uint32 ClientBuild;
    uint32 unk2;
    LocaleConstant locale;
    std::string account, os;
    BigNumber v, s, K;

    // Read the content of the packet
    recvPacket >> ClientBuild;
    recvPacket >> unk2;
    recvPacket >> account;
    recvPacket >> clientSeed;
    recvPacket.read(digest, 20);

    DEBUG_LOG("WorldSocket::HandleAuthSession: client build %u, account %s, clientseed %X",
              ClientBuild,
              account.c_str(),
              clientSeed);

    // Check the version of client trying to connect
    if (!IsAcceptableClientBuild(ClientBuild))
    {
        WorldPacket packet(SMSG_AUTH_RESPONSE, 1);
        packet << uint8(AUTH_VERSION_MISMATCH);

        SendPacket(packet);

        sLog.outError("WorldSocket::HandleAuthSession: Sent Auth Response (version mismatch).");
        return false;
    }

    // Get the account information from the realmd database
    std::string safe_account = account; // Duplicate, else will screw the SHA hash verification below
    LoginDatabase.escape_string(safe_account);
    // No SQL injection, username escaped.

    auto queryResult =
        LoginDatabase.PQuery("SELECT "
                             "a.id, "                    //0
                             "gmlevel, "                 //1
                             "sessionkey, "              //2
                             "lockedIp, "                //3
                             "locked, "                  //4
                             "v, "                       //5
                             "s, "                       //6
                             "mutetime, "                //7
                             "locale, "                  //8
                             "os, "                      //9
                             "flags, "                   //10
                             "platform "                 //11
                             "FROM account a "
                             "WHERE username = '%s'",
                             safe_account.c_str());

    // Stop if the account is not found
    if (!queryResult)
    {
        WorldPacket packet(SMSG_AUTH_RESPONSE, 1);
        packet << uint8(AUTH_UNKNOWN_ACCOUNT);

        SendPacket(packet);

        sLog.outError("WorldSocket::HandleAuthSession: Sent Auth Response (unknown account).");
        return false;
    }

    Field* fields = queryResult->Fetch();

    v.SetHexStr(fields[5].GetString());
    s.SetHexStr(fields[6].GetString());

    const char* sStr = s.AsHexStr();                        // Must be freed by OPENSSL_free()
    const char* vStr = v.AsHexStr();                        // Must be freed by OPENSSL_free()

    DEBUG_LOG("WorldSocket::HandleAuthSession: (s,v) check s: %s v: %s",
              sStr,
              vStr);

    OPENSSL_free((void*) sStr);
    OPENSSL_free((void*) vStr);

    ///- Re-check ip locking (same check as in realmd).
    if (fields[4].GetUInt8() == 1)  // if ip is locked
    {
        if (strcmp(fields[3].GetString(), GetRemoteAddress().c_str()))
        {
            WorldPacket packet(SMSG_AUTH_RESPONSE, 1);
            packet << uint8(AUTH_FAILED);
            SendPacket(packet);

            BASIC_LOG("WorldSocket::HandleAuthSession: Sent Auth Response (Account IP differs).");
            return false;
        }
    }

    uint32 id = fields[0].GetUInt32();
    uint32 security = fields[1].GetUInt16();
    if (security > SEC_ADMINISTRATOR)                       // prevent invalid security settings in DB
        security = SEC_ADMINISTRATOR;

    // sessionkey must be a full 40 byte (80 hex char) SRP6 session key; anything else
    // (in particular an empty string, which SetHexStr turns into 0) must not be accepted
    // as it would let the session proof be computed without knowing the real key.
    std::string sessionKeyStr = fields[2].GetString();
    if (sessionKeyStr.size() != 80)
    {
        WorldPacket packet(SMSG_AUTH_RESPONSE, 1);
        packet << uint8(AUTH_FAILED);
        SendPacket(packet);

        sLog.outError("WorldSocket::HandleAuthSession: Sent Auth Response (invalid session key for account %s).", safe_account.c_str());
        return false;
    }

    K.SetHexStr(sessionKeyStr.c_str());

    time_t mutetime = time_t (fields[7].GetUInt64());

    locale = GetLocaleByName(fields[8].GetString());

    os = fields[9].GetString();

    uint32 accountFlags = fields[10].GetUInt32();
    std::string platform = fields[11].GetString();

    // Re-check account ban (same check as in realmd)
    auto banresult =
        LoginDatabase.PQuery("SELECT 1 FROM account_banned WHERE account_id = %u AND active = 1 AND (expires_at > " _UNIXTIME_ " OR expires_at = banned_at)"
                             "UNION "
                             "SELECT 1 FROM ip_banned WHERE (expires_at = banned_at OR expires_at > " _UNIXTIME_ ") AND ip = '%s'",
                             id, GetRemoteAddress().c_str());

    if (banresult) // if account banned
    {
        WorldPacket packet(SMSG_AUTH_RESPONSE, 1);
        packet << uint8(AUTH_BANNED);
        SendPacket(packet);

        sLog.outError("WorldSocket::HandleAuthSession: Sent Auth Response (Account banned).");
        return false;
    }

    // Check locked state for server
    AccountTypes allowedAccountType = sWorld.GetPlayerSecurityLimit();

    if (allowedAccountType > SEC_PLAYER && AccountTypes(security) < allowedAccountType)
    {
        WorldPacket packet(SMSG_AUTH_RESPONSE, 1);
        packet << uint8(AUTH_UNAVAILABLE);

        SendPacket(packet);

        BASIC_LOG("WorldSocket::HandleAuthSession: User tries to login but his security level is not enough");
        return false;
    }

    // Check that Key and account name are the same on client and server
    Sha1Hash sha;

    uint32 t = 0;

    sha.UpdateData(account);
    sha.UpdateData((uint8*) & t, 4);
    sha.UpdateData((uint8*) & clientSeed, 4);
    sha.UpdateData((uint8*) & m_seed, 4);
    sha.UpdateData(K.AsByteArray(40));                  // the client hashes the 40 bytes of K
    sha.Finalize();

    if (memcmp(sha.GetDigest(), digest, 20))
    {
        WorldPacket packet(SMSG_AUTH_RESPONSE, 1);
        packet << uint8(AUTH_FAILED);

        SendPacket(packet);

        sLog.outError("WorldSocket::HandleAuthSession: Sent Auth Response (authentification failed), account ID: %u.", id);
        return false;
    }

    const std::string& address = GetRemoteAddress();

    DEBUG_LOG("WorldSocket::HandleAuthSession: Client '%s' authenticated successfully from %s.",
              account.c_str(),
              address.c_str());

    ClientOSType clientOS;
    if (os == "Win")
        clientOS = CLIENT_OS_WIN;
    else if (os == "OSX")
        clientOS = CLIENT_OS_MAC;
    else
    {
        sLog.outError("WorldSocket::HandleAuthSession: Unrecognized OS '%s' for account '%s' from %s", os.c_str(), account.c_str(), address.c_str());
        return false;
    }

    // Update the last_ip in the database
    // No SQL injection, username escaped.
    static SqlStatementID updAccount;

    SqlStatement stmt = LoginDatabase.CreateStatement(updAccount, "INSERT INTO account_logons(accountId,ip,loginTime,loginSource) VALUES(?,?," _NOW_ ",?)");
    stmt.PExecute(id, address.c_str(), std::to_string(LOGIN_TYPE_MANGOSD).c_str());

    m_sessionKey = K;             // kept for GetSessionKey()
    m_crypt.Init(&K);

    ClientPlatformType clientPlatform;
    if (platform == "x86")
        clientPlatform = CLIENT_PLATFORM_X86;
    else if (platform == "PPC" && clientOS == CLIENT_OS_MAC)
        clientPlatform = CLIENT_PLATFORM_PPC;
    else
    {
        sLog.outError("WorldSocket::HandleAuthSession: Unrecognized platform '%s' for account '%s' from %s", platform.c_str(), account.c_str(), address.c_str());
        return false;
    }

    // the world thread deletes sessions: keep this one until its reconnect message is queued
    std::unique_lock<std::mutex> sessionsGuard(sWorld.GetSessionsLock());
    m_session = sWorld.FindSession(id);

    if (m_session)
    {
        DEBUG_LOG("WorldSocket::HandleAuthSession reconnecting for account '%s' from %s", account.c_str(), address.c_str());

        // defer operation to session thread context to avoid any race conditions
        auto self = shared_from_this();

        // a socket the session does not take over, because it refuses it or is deleted before the message runs,
        // is never finalized by the session: end it with the message
        auto const taken = std::make_shared<bool>(false);
        std::shared_ptr<void> const endUnlessTaken(nullptr, [self, taken](void*)
        {
            if (*taken)
                return;

            self->Close();
            self->FinalizeSession();
        });

        m_session->GetMessager().AddMessage([self, taken, endUnlessTaken, ClientBuild, clientOS, clientPlatform, account, address = address, K, id, recvPacket = recvPacket](WorldSession* session)
        {
            // Session exist so player is reconnecting
            // check if we can request a new socket
            if (!session->RequestNewSocket(self.get()))
                return;

            *taken = true;

            DEBUG_LOG("WorldSocket::HandleAuthSession reconnect loading data for account '%s' from %s", account.c_str(), address.c_str());
            session->SetGameBuild(ClientBuild);
            session->SetOS(clientOS);
            session->SetPlatform(clientPlatform);

            std::unique_ptr<SessionAnticheatInterface> anticheat = sAnticheatLib->NewSession(session, K);

            // when false, the client sent invalid addon data.  kick!
            WorldPacket addonPacket; // yes its copypasted atm cos of reconnect
            bool addonInfoRead = false;
            try
            {
                addonInfoRead = anticheat->ReadAddonInfo(const_cast<WorldPacket*>(&recvPacket), addonPacket);
            }
            catch (ByteBufferException const&)
            {
                // an addon list that ends early: nothing above the session update catches this
            }

            if (!addonInfoRead)
            {
                sLog.outBasic("WorldSocket::HandleAuthSession: Account %s (id %u) IP %s sent bad addon info.  Kicking.",
                    account.c_str(), id, address.c_str());
                // the session owns the socket now and ends with it
                self->Close();
                return;
            }
            else
                self->SendPacket(addonPacket);

            DEBUG_LOG("WorldSocket::HandleAuthSession assigning anticheat for '%s' from %s", account.c_str(), address.c_str());
            session->AssignAnticheat(std::move(anticheat));
        });
    }
    else
    {
        sessionsGuard.unlock();

        // new session, deleted here unless the world takes it
        std::unique_ptr<WorldSession> session = std::make_unique<WorldSession>(id, this, AccountTypes(security), mutetime, locale, account, accountFlags);
        m_session = session.get();

        m_session->LoadGlobalAccountData();
        m_session->LoadTutorialsData();
        m_session->SetGameBuild(ClientBuild);
        m_session->SetOS(clientOS);
        m_session->SetPlatform(clientPlatform);
        m_session->InitializeAnticheat(K);

        // when false, the client sent invalid addon data.  kick!
        WorldPacket addonPacket;
        if (!m_session->GetAnticheat()->ReadAddonInfo(&recvPacket, addonPacket))
        {
            sLog.outBasic("WorldSocket::HandleAuthSession: Account %s (id %u) IP %s sent bad addon info.  Kicking.",
                account.c_str(), id, address.c_str());
            return false;
        }
        else
            SendPacket(addonPacket);

        sWorld.AddSession(session.release());
    }

    return true;
}

bool WorldSocket::HandlePing(WorldPacket& recvPacket)
{
    uint32 ping;
    uint32 latency;

    // Get the ping packet content
    recvPacket >> ping;
    recvPacket >> latency;

    if (m_lastPingTime == std::chrono::system_clock::time_point::min())
        m_lastPingTime = std::chrono::system_clock::now();              // for 1st ping
    else
    {
        auto now = std::chrono::system_clock::now();
        std::chrono::seconds seconds = std::chrono::duration_cast<std::chrono::seconds>(now - m_lastPingTime);
        m_lastPingTime = now;

        if (seconds.count() < 27)
        {
            ++m_overSpeedPings;

            const uint32 max_count = sWorld.getConfig(CONFIG_UINT32_MAX_OVERSPEED_PINGS);

            if (max_count && m_overSpeedPings > max_count)
            {
                std::lock_guard<std::mutex> guard(m_sessionMutex);
                if (m_session && m_session->GetSecurity() == SEC_PLAYER)
                {
                    sLog.outError("WorldSocket::HandlePing: Player kicked for "
                                  "overspeeded pings address = %s",
                                  GetRemoteAddress().c_str());
                    return false;
                }
            }
        }
        else
            m_overSpeedPings = 0;
    }

    // critical section
    {
        std::lock_guard<std::mutex> guard(m_sessionMutex);
        if (m_session)
        {
            m_session->SetLatency(latency);
            m_session->ResetClientTimeDelay();
        }
        else
        {
            sLog.outError("WorldSocket::HandlePing: peer sent CMSG_PING, "
                          "but is not authenticated or got recently kicked,"
                          " address = %s",
                          GetRemoteAddress().c_str());
            return false;
        }
    }

    WorldPacket packet(SMSG_PONG, 4);
    packet << ping;
    SendPacket(packet);

    return true;
}
