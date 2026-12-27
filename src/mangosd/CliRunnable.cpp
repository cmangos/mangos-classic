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

/// \addtogroup mangosd
/// @{
/// \file

#include "Common.h"
#include "Tools/Language.h"
#include "Log/Log.h"
#include "World/World.h"
#include "Globals/ObjectMgr.h"
#include "Server/WorldSession.h"
#include "Config/Config.h"
#include "Util/Util.h"
#include "Accounts/AccountMgr.h"
#include "CliRunnable.h"
#include "Maps/MapManager.h"
#include "Entities/Player.h"
#include "Chat/Chat.h"
#include "Util/ProgressBar.h"

#include <memory>

#ifndef _WIN32
#include <sys/stat.h>
#include <unistd.h>
#endif

void utf8print(const char* str)
{
#if PLATFORM == PLATFORM_WINDOWS
    std::wstring wtemp_buf;
    std::string temp_buf(str);

    if (!Utf8toWStr(temp_buf, wtemp_buf, 6000))
        return;

    // Guarantee null termination
    if (!temp_buf.empty())
    {
        wtemp_buf.push_back('\0');
        temp_buf.resize(wtemp_buf.size());
        CharToOemBuffW(&wtemp_buf[0], &temp_buf[0], wtemp_buf.size());
    }

    printf("%s", temp_buf.c_str());
#else
    printf("%s", str);
#endif
}

void commandFinished(bool /*sucess*/)
{
    sLog.Flush();                                           // what the command logged is above the prompt
    printf("mangos>");
    fflush(stdout);
}

/// @}

#ifdef __unix__
// Non-blocking keypress detector, when return pressed, return 1, else always return 0
int kb_hit_return()
{
    struct timeval tv;
    fd_set fds;
    tv.tv_sec = 0;
    tv.tv_usec = 0;
    FD_ZERO(&fds);
    FD_SET(STDIN_FILENO, &fds);
    select(STDIN_FILENO + 1, &fds, nullptr, nullptr, &tv);
    return FD_ISSET(STDIN_FILENO, &fds);
}
#endif

/// The line to type commands that stays under the log, where the terminal allows it
bool CliRunnable::OpenConsole()
{
    auto const run = [](std::string const& line)
    {
        if (line.find_first_not_of(' ') == std::string::npos)
            return;

        // The answer comes in pieces: shown line by line
        auto const answer = std::make_shared<std::string>();
        auto const print = [answer](char const* str)
        {
            for (; *str; ++str)
            {
                if (*str == '\n')
                {
                    sLog.outConsole(*answer);
                    answer->clear();
                }
                else if (*str != '\r')
                    *answer += *str;
            }
        };
        sWorld.QueueCliCommand(new CliCommandHolder(0, SEC_CONSOLE, line.c_str(), print, nullptr));
    };

    // The next word only: "server i" -> "server info"
    auto const complete = [commands = m_commands](std::string const& line)
    {
        std::vector<std::string> found;
        for (std::string const& name : commands)
            if (name.size() > line.size() && name.compare(0, line.size(), line) == 0)
                found.push_back(name.substr(0, name.find(' ', line.size() + (line.empty() ? 0 : 1))));
        return found;
    };

    if (!sLog.OpenConsole(run, complete))
        return false;

    // It would be drawn over the line
    BarGoLink::SetOutputState(false);
    return true;
}

static char const Welcome[] = "Type help for the commands, help config to change a setting.";

/// %Thread start
void CliRunnable::run()
{
    ///- Display the list of available CLI functions then beep
    sLog.outString();

    if (sConfig.GetBoolDefault("BeepAtStart", true))
        printf("\a");                                       // \a = Alert
    fflush(stdout);

    // Master closes it. Otherwise (not a terminal, an old Windows), lines are read as they come, below
    if (OpenConsole())
    {
        sLog.outConsole(Welcome);
        return;
    }

#ifndef _WIN32
    // Nobody can type in /dev/null (a daemon, systemd, docker), nor in a closed input: their end is not that of the server,
    // as it is for a pipe
    struct stat input;
    if (!isatty(STDIN_FILENO) && (fstat(STDIN_FILENO, &input) != 0 || S_ISCHR(input.st_mode)))
        return;
#endif

    ///- Init new SQL thread for the world database (one connection call enough)
    WorldDatabase.ThreadStart();                            // let thread do safe mySQL requests

    char commandbuf[256];

    printf("%s\n", Welcome);

    // print this here the first time
    // later it will be printed after command queue updates
    printf("mangos>");

#ifdef __unix__
    //Set stdin IO to nonblocking - prevent Server from hanging in shutdown process till enter is pressed
    int fd = fileno(stdin);
    int flags = fcntl(fd, F_GETFL, 0);
    flags |= O_NONBLOCK;
    fcntl(fd, F_SETFL, flags);
#endif

    ///- As long as the World is running (no World::m_stopEvent), get the command line and handle it
    while (!World::IsStopped())
    {
        fflush(stdout);
#ifdef __unix__
        while (!kb_hit_return() && !World::IsStopped())
        {
            // With this, we limit CLI to 10commands/second
            std::this_thread::sleep_for(std::chrono::nanoseconds(100000));
            // Check for world stoppage after each sleep interval
            if (World::IsStopped())
                break;
        }
#endif
        char* command_str = fgets(commandbuf, sizeof(commandbuf), stdin);
        if (command_str != nullptr)
        {
            for (int x = 0; command_str[x]; ++x)
                if (command_str[x] == '\r' || command_str[x] == '\n')
                {
                    command_str[x] = 0;
                    break;
                }


            if (!*command_str)
            {
                printf("mangos>");
                continue;
            }

            std::string command;
            if (!consoleToUtf8(command_str, command))       // convert from console encoding to utf8
            {
                printf("mangos>");
                continue;
            }

            sWorld.QueueCliCommand(new CliCommandHolder(0, SEC_CONSOLE, command.c_str(), &utf8print, &commandFinished));
        }
        else if (feof(stdin))
        {
            World::StopNow(SHUTDOWN_EXIT_CODE);
        }
    }

    ///- End the database thread
    WorldDatabase.ThreadEnd();                              // free mySQL thread resources
}
