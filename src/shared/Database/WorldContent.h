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

#ifndef _WORLDCONTENT_H
#define _WORLDCONTENT_H

#include <string>

/// The world of a server that uses SQLite, installed by the server itself: everything is done by cm::content, in cm_base.
/// Nothing is done for MySQL, MariaDB and PostgreSQL
namespace WorldContent
{
    // The option --world: update, repair, restore, or status, which only prints
    bool IsAction(std::string const& action);

    // Before WorldDatabase is opened. False: the server cannot start, and why was said. Does nothing the second time.
    // useLog: false writes in the terminal, before a daemon starts the log
    bool Prepare(std::string const& action, bool useLog);

    // What --world status prints
    std::string Status();

    // For the console: the changes of the user, made when the server starts
    std::string ListChanges();
    std::string SetChangeActive(std::string const& name, bool active);
}

/// The other databases of a server that uses SQLite: made when they are not there, and updated, with everything that is in them.
/// Each has one owner: realmd for the accounts, mangosd for the characters and the logs.
/// These functions work as WorldContent::Prepare
namespace DatabaseContent
{
    bool PrepareAccounts(bool useLog);
    bool PrepareCharacters(bool useLog);
    bool PrepareLogs(bool useLog);

    // For the log: which database a setting leads to, without its user and its password
    std::string Describe(std::string const& databaseInfo);

    // For mangosd, which only uses the accounts. False: realmd has not prepared them, and what to do was said
    bool AreAccountsReady(bool useLog);
}

#endif
