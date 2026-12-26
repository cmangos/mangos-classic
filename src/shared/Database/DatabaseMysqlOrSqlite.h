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

#ifndef _DATABASEMYSQLORSQLITE_H
#define _DATABASEMYSQLORSQLITE_H

#include "Database.h"

/// A database of MySQL or MariaDB, or a file of SQLite: its address tells which
class DatabaseMysqlOrSqlite : public Database
{
    public:
        ~DatabaseMysqlOrSqlite();

        /*! hostname;port;username;password;database, or .;socket;username;password;database for a UNIX socket: MySQL or MariaDB.
            Without any ';', the path of a file: SQLite. */
        bool Initialize(const char* infoString, int nConns = 1) override;

        /*! The same setting, with the whole path of the file when it is SQLite: where Config::FindFile finds it, else beside the settings.
            realmd and mangosd have the same one, wherever they are started. */
        static std::string FindFile(std::string const& infoString);

    protected:
        SqlConnection* CreateConnection() override;

    private:
        bool m_sqlite = false;
};

#endif
#endif
