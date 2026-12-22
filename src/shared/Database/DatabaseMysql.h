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

#ifndef DO_POSTGRESQL
#ifndef DO_SQLITE

#ifndef _DATABASEMYSQL_H
#define _DATABASEMYSQL_H

#include "Database.h"
#include "Policies/Singleton.h"

#include <memory>

// The connection to the server. Boost.MySQL and Boost.Asio are only included by DatabaseMysql.cpp.
class MySQLClient;

// MySQL prepared statement class
class MySqlPreparedStatement : public SqlPreparedStatement
{
    public:
        MySqlPreparedStatement(const std::string& fmt, SqlConnection& conn, MySQLClient& client);
        ~MySqlPreparedStatement();

        // prepare statement
        bool prepare() override;

        // bind input parameters
        void bind(const SqlStmtParameters& holder) override;

        // execute DML statement
        bool execute() override;

    private:
        struct Data;

        MySQLClient& m_client;
        std::unique_ptr<Data> m_data;
};

class MySQLConnection : public SqlConnection
{
    public:
        MySQLConnection(Database& db);
        ~MySQLConnection();

        //! Connects to a server.
        /*! infoString should be formated like hostname;port;username;password;database, or .;socket;username;password;database
            for a UNIX socket. */
        bool Initialize(const char* infoString) override;

        std::unique_ptr<QueryResult> Query(const char* sql) override;
        QueryNamedResult* QueryNamed(const char* sql) override;
        bool Execute(const char* sql) override;

        unsigned long escape_string(char* to, const char* from, unsigned long length) override;

        bool BeginTransaction() override;
        bool CommitTransaction() override;
        bool RollbackTransaction() override;

    protected:
        SqlPreparedStatement* CreateStatement(const std::string& fmt) override;

    private:
        bool _TransactionCmd(const char* sql);
        bool SetupSession();

        std::unique_ptr<MySQLClient> m_client;
};

class DatabaseMysql : public Database
{
        friend class MaNGOS::OperatorNew<DatabaseMysql>;

    public:
        DatabaseMysql() {}
        ~DatabaseMysql();

    protected:
        SqlConnection* CreateConnection() override;
};

#endif
#endif
#endif
