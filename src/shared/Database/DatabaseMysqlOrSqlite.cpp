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

#include "DatabaseMysqlOrSqlite.h"
#include "DatabaseMysql.h"
#include "DatabaseSqlite.h"
#include "Config/Config.h"

#include <cm/paths/Paths.h>
#include <cstring>
#include <filesystem>

DatabaseMysqlOrSqlite::~DatabaseMysqlOrSqlite()
{
    StopServer();
}

bool DatabaseMysqlOrSqlite::Initialize(const char* infoString, int nConns)
{
    m_sqlite = !strchr(infoString, ';');
    return Database::Initialize(FindFile(infoString).c_str(), nConns);
}

std::string DatabaseMysqlOrSqlite::FindFile(std::string const& infoString)
{
    if (infoString.empty() || infoString.find(';') != std::string::npos)
        return infoString;

    // as Config::FindFile, with the text of the setting, which is UTF-8 on Windows too
    std::filesystem::path const settings = std::filesystem::path(sConfig.GetFilename()).parent_path();
    std::filesystem::path whole = cm::paths::find(std::filesystem::path(std::u8string(infoString.begin(), infoString.end())), settings);
    std::error_code error;
    if (!std::filesystem::exists(whole, error))             // to be made: beside the settings
        whole = settings / whole;
    whole = std::filesystem::absolute(whole, error).lexically_normal();
    std::u8string const text = whole.u8string();
    return error ? infoString : std::string(text.begin(), text.end());
}

SqlConnection* DatabaseMysqlOrSqlite::CreateConnection()
{
    if (m_sqlite)
        return new SQLiteConnection(*this);

    return new MySQLConnection(*this);
}

#endif
