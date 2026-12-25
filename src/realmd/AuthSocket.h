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

/// \addtogroup realmd
/// @{
/// \file

#ifndef _AUTHSOCKET_H
#define _AUTHSOCKET_H

#define BOOST_BIND_NO_PLACEHOLDERS 1

#include "Common.h"
#include "Auth/BigNumber.h"
#include "Auth/CryptoHash.h"
#include "Auth/SRP6.h"
#include "Util/ByteBuffer.h"

#include <cm/net/Connection.h>

#include <boost/asio.hpp>

#include <functional>

#define HMAC_RES_SIZE 20

struct sAuthLogonProof_C;
struct sAuthLogonPinData_C;

class AuthSocket
{
    public:
        const static int s_BYTE_SIZE = 32;

        explicit AuthSocket(std::shared_ptr<cm::net::Connection> connection);

        /// The whole life of the connection, to its end
        boost::asio::awaitable<void> Run();

        void SendProof(Sha1Hash sha);
        void LoadRealmlist(ByteBuffer& pkt, uint32 acctid, uint8 accountSecurityLevel = 0);
        bool VerifyPinData(uint32 pin, const sAuthLogonPinData_C& clientData);
        void RegisterFailedLogin();           // counts a wrong password, PIN or authenticator code towards WrongPass.MaxCount
        void BuildLogonChallengeSuccess(ByteBuffer& pkt, const char* v_hex, const char* s_hex, uint8 secLevel, const std::string& token);
        int32 generateToken(char const* b32key);

        uint8 getEligibleRealmCount(uint8 accountSecurityLevel);

        bool VerifyVersion(uint8 const* a, int32 aLength, uint8 const* versionProof, bool isReconnect);
        // The commands of the client; false: the connection ends, once what was written has left
        boost::asio::awaitable<bool> _HandleLogonChallenge();
        boost::asio::awaitable<bool> _HandleLogonProof();
        boost::asio::awaitable<bool> _HandleReconnectChallenge();
        boost::asio::awaitable<bool> _HandleReconnectProof();
        boost::asio::awaitable<bool> _HandleRealmList();
        // data transfer handle for patch

        boost::asio::awaitable<bool> _HandleXferResume();
        boost::asio::awaitable<bool> _HandleXferCancel();
        boost::asio::awaitable<bool> _HandleXferAccept();

    private:
        boost::asio::awaitable<bool> Read(void* buffer, std::size_t size);
        void Write(void const* buffer, std::size_t size);
        void Close() { m_connection->close(); }
        std::string const& GetRemoteAddress() const { return m_connection->address(); }

        bool verifyVersionAndFinalizeAuthentication(sAuthLogonProof_C const& lp);

        std::shared_ptr<cm::net::Connection> const m_connection;

        enum eStatus
        {
            STATUS_CHALLENGE,
            STATUS_LOGON_PROOF,
            STATUS_RECON_PROOF,
            STATUS_PATCH,      // unused in CMaNGOS
            STATUS_AUTHED,
            STATUS_CLOSED
        };

        SRP6 srp;
        BigNumber _reconnectProof;

        eStatus _status;

        std::string _login;
        std::string _safelogin;
        std::string _token;
        std::string m_os;
        std::string m_platform;
        std::string m_locale;
        std::string _safelocale;
        uint16 _build;
        AccountTypes _accountSecurityLevel;

        BigNumber m_serverSecuritySalt;
        uint32 m_gridSeed = 0;
        bool m_promptPin = false;
};
#endif
/// @}
