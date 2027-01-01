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

#include "WorldContent.h"
#include "DatabaseEnv.h"
#include "DatabaseSqlite.h"
#include "Config/Config.h"
#include "Log/Log.h"
#include "revision_sql.h"

#include <cm/config/Settings.h>
#include <cm/content/Content.h>
#include <cm/content/Custom.h>

#include <algorithm>
#include <chrono>
#include <filesystem>
#include <iostream>
#include <map>

namespace
{
    char const* const WorldKind = "world";
    // "classic-world", "classic-characters"...
    std::string const PublishedName = "classic-";
    // Not the value of the setting, which stays in the database of a server: this one changes with the server
    char const* const PublishedAddress = "https://github.com/cmangos/classic-db/releases/download/sqlite";

    // Empty: it is not SQLite
    std::filesystem::path SqliteFile(std::string const& databaseInfo)
    {
#ifdef DO_POSTGRESQL
        return {};
#else
        if (databaseInfo.find(';') != std::string::npos)
            return {};

        std::string const file = DatabaseMysqlOrSqlite::FindFile(databaseInfo);
        return std::filesystem::path(std::u8string(file.begin(), file.end()));
#endif
    }

    std::filesystem::path CustomDatabase()
    {
        std::filesystem::path const world = SqliteFile(sConfig.GetStringDefault("WorldDatabaseInfo"));
        return world.empty() ? world : cm::content::custom_database(world);
    }

    char const* const NotForMySQL = "Only a world in SQLite has such changes.";
}

namespace
{
    std::map<std::string, cm::content::Action> const Actions =
    {
        { "",        cm::content::Action::none    },
        { "update",  cm::content::Action::update  },
        { "repair",  cm::content::Action::repair  },
        { "restore", cm::content::Action::restore },
    };

    cm::content::Options BaseOptions(char const* setting, char const* kind, char const* revision)
    {
        cm::content::Options options;
        options.database = SqliteFile(sConfig.GetStringDefault(setting));
        options.published_name = PublishedName + kind;
        options.schema = std::string(revision).substr(std::string("required_").size());
        options.kind = kind;
        options.address = sConfig.GetStringDefault("SQLite.DownloadAddress");
        if (options.address.empty())
            options.address = PublishedAddress;
        else if (options.address == "off")
            options.address.clear();
        return options;
    }

    cm::content::Options WorldOptions()
    {
        cm::content::Options options = BaseOptions("WorldDatabaseInfo", WorldKind, REVISION_DB_MANGOS);
        options.command = "mangosd --world";
        return options;
    }

    // What the user sees and answers
    void AddSpeech(cm::content::Options& options, bool useLog)
    {
        options.say = [useLog](cm::content::Level level, std::string const& text)
        {
            if (!useLog)
                std::cout << text << std::endl;
            else if (level == cm::content::Level::problem)
                sLog.outError("%s", text.c_str());
            else
                sLog.outString("%s", text.c_str());
        };
        // The log is written by another thread: the question comes after what was said before it
        options.ask = [useLog](std::string const& question, std::vector<std::string> const& choices, std::size_t otherwise)
        {
            if (useLog)
                sLog.Flush();
            return cm::config::ask_in_terminal(std::chrono::seconds(30))(question, choices, otherwise);
        };
        options.progress = [say = options.say, tenth = uint64(0)](uint64 done, uint64 total) mutable
        {
            if (total > 10000000 && done * 10 / total > tenth && done < total)
            {
                tenth = done * 10 / total;
                say(cm::content::Level::info, "  " + std::to_string(tenth * 10) + "%");
            }
        };
    }

    // Before the first database is made, for who wanted something else
    void SayForMySQL(cm::content::Options const& options, char const* program)
    {
        std::error_code error;
        if (!std::filesystem::exists(options.database, error))
            options.say(cm::content::Level::info, std::string("The databases are files of SQLite. To use MySQL or MariaDB instead: ") + program + " --settings LoginDatabaseInfo");
    }

    bool PrepareRows(cm::content::Options options, char const* versionTable, char const* program, bool useLog)
    {
        if (options.database.empty())
            return true;

        AddSpeech(options, useLog);
        if (program)
            SayForMySQL(options, program);
        options.version_table = versionTable;
        options.keep_rows = true;
        auto const result = cm::content::prepare(options);
        if (!result)
            options.say(cm::content::Level::problem, result.error());
        return result.has_value();
    }
}

bool WorldContent::IsAction(std::string const& action)
{
    return action == "status" || (!action.empty() && Actions.count(action));
}

bool WorldContent::Prepare(std::string const& action, bool useLog)
{
    static bool prepared = false;
    if (prepared)
        return true;

    cm::content::Options options = WorldOptions();
    AddSpeech(options, useLog);

    if (options.database.empty())
    {
        if (!action.empty())
            options.say(cm::content::Level::problem, "The option --world is only for a world in SQLite: nothing is done.");
        return true;
    }

    options.action = Actions.at(action);
#ifndef DO_POSTGRESQL
    options.add_functions = SQLiteConnection::AddMySQLFunctions;
#endif

    auto const result = cm::content::prepare(options);
    if (!result)
        options.say(cm::content::Level::problem, result.error());
    prepared = result.has_value();
    return prepared;
}

std::string WorldContent::Status()
{
    cm::content::Options const options = WorldOptions();
    return options.database.empty() ? "The world is not in SQLite: this server does not install it.\n" : cm::content::describe(options);
}

std::string WorldContent::ListChanges()
{
    std::filesystem::path const custom = CustomDatabase();
    if (custom.empty())
        return NotForMySQL;

    auto const changes = cm::content::list_changes(custom, WorldKind);
    if (!changes)
        return changes.error();
    if (changes->empty())
        return "There is no change. Put them in custom/world, beside the database of the world: a file .sql for each.";

    std::string text;
    for (cm::content::Change const& change : *changes)
    {
        text += (change.active ? "[on]  " : "[off] ") + change.name;
        if (change.title != change.name)
            text += ": " + change.title;
        text += " (" + change.origin + ", " + change.changed + ")\n";
        if (!change.error.empty())
            text += "      not made, " + change.error + "\n";
    }
    text.pop_back();
    return text;
}

std::string WorldContent::SetChangeActive(std::string const& name, bool active)
{
    std::filesystem::path const custom = CustomDatabase();
    if (custom.empty())
        return NotForMySQL;

    if (auto const done = cm::content::set_active(custom, WorldKind, name, active); !done)
        return done.error();
    return active ? "It is made when the server starts again."
                  : "It is taken out when the server starts again: a clean world is installed, with your other changes.";
}

std::string DatabaseContent::Describe(std::string const& databaseInfo)
{
#ifdef DO_POSTGRESQL
    char const* const server = " (PostgreSQL)";
#else
    if (databaseInfo.find(';') == std::string::npos)
        return DatabaseMysqlOrSqlite::FindFile(databaseInfo) + " (SQLite)";
    char const* const server = " (MySQL)";
#endif

    // hostname;port;username;password;database, or .;socket;username;password;database
    std::string const host = databaseInfo.substr(0, databaseInfo.find(';'));
    if (std::count(databaseInfo.begin(), databaseInfo.end(), ';') != 4)
        return host + server;                               // not written well: any other part can be the password

    size_t const second = host.size() + 1;
    std::string const port = databaseInfo.substr(second, databaseInfo.find(';', second) - second);
    std::string const name = databaseInfo.substr(databaseInfo.rfind(';') + 1);
    return name + " at " + (host == "." ? port : host + ":" + port) + server;
}

bool DatabaseContent::PrepareAccounts(bool useLog)
{
    cm::content::Options options = BaseOptions("LoginDatabaseInfo", "realmd", REVISION_DB_REALMD);
    options.kind = "accounts";                              // for people
    AddSpeech(options, useLog);
    std::error_code error;
    bool const isNew = !options.database.empty() && !std::filesystem::exists(options.database, error);
    if (!PrepareRows(options, "realmd_db_version", "realmd", useLog))
        return false;

    if (isNew)
        options.say(cm::content::Level::info, "Now start mangosd, and create your account in its window: account create <name> <password>");
    return true;
}

bool DatabaseContent::PrepareCharacters(bool useLog)
{
    return PrepareRows(BaseOptions("CharacterDatabaseInfo", "characters", REVISION_DB_CHARACTERS), "character_db_version", "mangosd", useLog);
}

bool DatabaseContent::PrepareLogs(bool useLog)
{
    return PrepareRows(BaseOptions("LogsDatabaseInfo", "logs", REVISION_DB_LOGS), "logs_db_version", nullptr, useLog);
}

bool DatabaseContent::AreAccountsReady(bool useLog)
{
    cm::content::Options options = BaseOptions("LoginDatabaseInfo", "realmd", REVISION_DB_REALMD);
    if (options.database.empty())
        return true;

    AddSpeech(options, useLog);
    std::string const version = cm::content::schema_of(options.database, "realmd_db_version");
    if (version == options.schema)
        return true;

    std::string const file = options.database.string();
    options.say(cm::content::Level::problem, version.empty() ? "The database of the accounts is not there yet, or cannot be read: " + file + "."
        : "The database of the accounts, " + file + ", has the version " + version + ", and this server needs " + options.schema + ".");
    options.say(cm::content::Level::problem, "realmd makes it and updates it: start the realmd that comes with this server first, then start this one again.");
    return false;
}
