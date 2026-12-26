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

#include <chrono>
#include <filesystem>
#include <iostream>
#include <map>

namespace
{
    char const* const WorldKind = "world";
    char const* const WorldName = "classic-world";
    // Not the value of the setting, which stays in the database of a server: this one changes with the server
    char const* const PublishedAddress = "https://github.com/cmangos/classic-db/releases/download/sqlite";

    // Empty: it is not SQLite
    std::filesystem::path WorldFile(std::string const& databaseInfo)
    {
#ifdef DO_POSTGRESQL
        return {};
#else
        if (databaseInfo.find(';') != std::string::npos)
            return {};

        return std::filesystem::path(std::u8string(databaseInfo.begin(), databaseInfo.end()));
#endif
    }

    std::filesystem::path CustomDatabase()
    {
        std::filesystem::path const world = WorldFile(sConfig.GetStringDefault("WorldDatabaseInfo"));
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

    cm::content::Options WorldOptions()
    {
        cm::content::Options options;
        options.database = WorldFile(sConfig.GetStringDefault("WorldDatabaseInfo"));
        options.published_name = WorldName;
        options.schema = std::string(REVISION_DB_MANGOS).substr(std::string("required_").size());
        options.address = sConfig.GetStringDefault("SQLite.DownloadAddress");
        if (options.address.empty())
            options.address = PublishedAddress;
        else if (options.address == "off")
            options.address.clear();
        options.kind = WorldKind;
        options.command = "mangosd --world";
        return options;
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
    options.say = [useLog](cm::content::Level level, std::string const& text)
    {
        if (!useLog)
            std::cout << text << std::endl;
        else if (level == cm::content::Level::problem)
            sLog.outError("%s", text.c_str());
        else
            sLog.outString("%s", text.c_str());
    };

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
    // The log is written by another thread: the question comes after what was said before it
    options.ask = [useLog](std::string const& question, std::vector<std::string> const& choices, std::size_t otherwise)
    {
        if (useLog)
            sLog.Flush();
        return cm::config::ask_in_terminal(std::chrono::seconds(30))(question, choices, otherwise);
    };
    options.progress = [say = options.say, tenth = uint64(0)](uint64 done, uint64 total) mutable
    {
        if (done * 10 / total > tenth && done < total)
        {
            tenth = done * 10 / total;
            say(cm::content::Level::info, "  " + std::to_string(tenth * 10) + "%");
        }
    };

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
