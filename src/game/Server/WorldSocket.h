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

/** \addtogroup u2w User to World Communication
 * @{
 * \file WorldSocket.h
 * \author Derex <derex101@gmail.com>
 */

#ifndef _WORLDSOCKET_H
#define _WORLDSOCKET_H

#include "Common.h"
#include "AuthCrypt.h"
#include "Auth/BigNumber.h"

#include <cm/net/Connection.h>

#include <atomic>
#include <chrono>
#include <deque>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

class WorldPacket;
class WorldSession;

/**
 * The connection of a client of the game: its packets, whose headers are encrypted.
 *
 * The network itself is cm::net (cm_base): a coroutine reads the packets one by one, on the network threads. SendPacket()
 * comes from any thread and never waits; what is sent together leaves together, in order. A client that does not take what it
 * is sent is disconnected.
 *
 * The WorldSession owns the socket, and the socket keeps a pointer to its session until FinalizeSession().
 */
class WorldSocket : public std::enable_shared_from_this<WorldSocket>
{
    public:
        explicit WorldSocket(std::shared_ptr<cm::net::Connection> connection);

        /// The whole life of the connection, to its end
        boost::asio::awaitable<void> Run();

        // send a packet \o/
        void SendPacket(const WorldPacket& pct);

        /// What was sent before still leaves
        void Close();
        bool IsClosed() const { return m_closed || !m_connection->is_open(); }

        std::string const& GetRemoteAddress() const { return m_connection->address(); }
        std::string const& GetRemoteEndpoint() const { return m_remoteEndpoint; }

        void FinalizeSession();

        /// Return the session key (K, 40 bytes once authenticated)
        BigNumber& GetSessionKey() { return m_sessionKey; }

        std::deque<uint32> GetOutOpcodeHistory();
        std::deque<uint32> GetIncOpcodeHistory();

        /// Reads Network.PacketCooldowns into m_packetCooldowns; must run before any socket is accepted
        static void LoadPacketCooldowns();
        static std::vector<uint32> m_packetCooldowns;

        bool IsLoggingPackets() const { return m_loggingPackets; }
        void SetPacketLogging(bool state) { m_loggingPackets = state; }

    private:
        /// One incoming packet; false: the client has to go
        bool ProcessPacket(std::unique_ptr<WorldPacket> pct);

        /// Called by ProcessPacket() on CMSG_AUTH_SESSION.
        bool HandleAuthSession(WorldPacket& recvPacket);

        /// Called by ProcessPacket() on CMSG_PING.
        bool HandlePing(WorldPacket& recvPacket);

        std::shared_ptr<cm::net::Connection> const m_connection;
        std::string m_remoteEndpoint;
        std::atomic<bool> m_closed;

        /// Time in which the last ping was received
        std::chrono::system_clock::time_point m_lastPingTime;

        /// Keep track of over-speed pings ,to prevent ping flood.
        uint32 m_overSpeedPings;

        /// Class used for managing encryption of the headers
        AuthCrypt m_crypt;

        /// Session to which received packets are routed
        WorldSession* m_session;
        std::mutex m_sessionMutex;                          // held while m_session is used, so that it is not deleted meanwhile

        const uint32 m_seed;

        BigNumber m_sessionKey;                             // the SRP6 session key K (see GetSessionKey)

        std::map<uint32, TimePoint> m_lastPacket;

        std::mutex m_historyMutex;
        std::deque<uint32> m_opcodeHistoryOut;
        std::deque<uint32> m_opcodeHistoryInc;

        std::atomic<bool> m_loggingPackets;
};

#endif  /* _WORLDSOCKET_H */

/// @}
