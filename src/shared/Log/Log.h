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

#ifndef MANGOSSERVER_LOG_H
#define MANGOSSERVER_LOG_H

#include "Common.h"
#include "Policies/Singleton.h"

#include <atomic>
#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

class Config;
class ByteBuffer;

enum LogLevel
{
    LOG_LVL_MINIMAL = 0,                                    // unconditional and errors
    LOG_LVL_BASIC   = 1,
    LOG_LVL_DETAIL  = 2,
    LOG_LVL_DEBUG   = 3
};

// bitmask, each with a line in logFilterData below
enum LogFilters
{
    LOG_FILTER_TRANSPORT_MOVES    = 0x000001,               //  0 any related to transport moves
    LOG_FILTER_CREATURE_MOVES     = 0x000002,               //  1 creature move by cells
    LOG_FILTER_VISIBILITY_CHANGES = 0x000004,               //  2 update visibility for diff objects and players
    // reserved for future version
    LOG_FILTER_WEATHER            = 0x000010,               //  4 weather changes
    LOG_FILTER_PLAYER_STATS       = 0x000020,               //  5 player save data
    LOG_FILTER_SQL_TEXT           = 0x000040,               //  6 raw SQL text send to DB engine
    LOG_FILTER_PLAYER_MOVES       = 0x000080,               //  7 player moves by grid/cell
    LOG_FILTER_PERIODIC_AFFECTS   = 0x000100,               //  8 DoT/HoT apply trace
    LOG_FILTER_AI_AND_MOVEGENSS   = 0x000200,               //  9 AI/movement generators debug output
    LOG_FILTER_DAMAGE             = 0x000400,               // 10 Direct/Area damage trace
    LOG_FILTER_COMBAT             = 0x000800,               // 11 attack states/roll attack results/etc
    LOG_FILTER_SPELL_CAST         = 0x001000,               // 12 spell cast/aura apply/spell proc events
    LOG_FILTER_DB_STRICTED_CHECK  = 0x002000,               // 13 stricted DB data checks output (with possible false reports) for DB devs
    // reserved for future version
    // reserved for future version
    LOG_FILTER_PATHFINDING        = 0x010000,               // 16 Pathfinding
    LOG_FILTER_MAP_LOADING        = 0x020000,               // 17 Map loading/unloading (MAP, VMAPS, MMAP)
    LOG_FILTER_EVENT_AI_DEV       = 0x040000,               // 18 Event AI actions
    // reserved for future version
    LOG_FILTER_DB_SCRIPT          = 0x100000,               // 20 Db scripts
    LOG_FILTER_CONDITIONS         = 0x200000,               // 21 Conditions
};

struct LogFilterData
{
    LogFilters filter;
    char const* name;
    char const* configName;
    bool defaultState;
};

// The filters of this core
inline constexpr LogFilterData logFilterData[] =
{
    { LOG_FILTER_TRANSPORT_MOVES,    "transport_moves",    "LogFilter_TransportMoves",    true  },
    { LOG_FILTER_CREATURE_MOVES,     "creature_moves",     "LogFilter_CreatureMoves",     true  },
    { LOG_FILTER_VISIBILITY_CHANGES, "visibility_changes", "LogFilter_VisibilityChanges", true  },
    { LOG_FILTER_WEATHER,            "weather",            "LogFilter_Weather",           true  },
    { LOG_FILTER_PLAYER_STATS,       "player_stats",       "LogFilter_PlayerStats",       false },
    { LOG_FILTER_SQL_TEXT,           "sql_text",           "LogFilter_SQLText",           true  },
    { LOG_FILTER_PLAYER_MOVES,       "player_moves",       "LogFilter_PlayerMoves",       true  },
    { LOG_FILTER_PERIODIC_AFFECTS,   "periodic_effects",   "LogFilter_PeriodicAffects",   false },
    { LOG_FILTER_AI_AND_MOVEGENSS,   "ai_and_movegens",    "LogFilter_AIAndMovegens",     false },
    { LOG_FILTER_DAMAGE,             "damage",             "LogFilter_Damage",            false },
    { LOG_FILTER_COMBAT,             "combat",             "LogFilter_Combat",            false },
    { LOG_FILTER_SPELL_CAST,         "spell_cast",         "LogFilter_SpellCast",         false },
    { LOG_FILTER_DB_STRICTED_CHECK,  "db_stricted_check",  "LogFilter_DbStrictedCheck",   true  },
    { LOG_FILTER_PATHFINDING,        "pathfinding",        "LogFilter_Pathfinding",       true  },
    { LOG_FILTER_MAP_LOADING,        "map_loading",        "LogFilter_MapLoading",        true  },
    { LOG_FILTER_EVENT_AI_DEV,       "event_ai_dev",       "LogFilter_EventAiDev",        true  },
    { LOG_FILTER_DB_SCRIPT,          "db_scripts_dev",     "LogFilter_DbScriptDev",       true  },
    { LOG_FILTER_CONDITIONS,         "conditions",         "LogFilter_Conditions",        true  },
};

constexpr bool HasLogFilterData(LogFilters filter)
{
    for (LogFilterData const& data : logFilterData)
        if (data.filter == filter)
            return true;
    return false;
}

constexpr bool AreLogFiltersDistinct()
{
    uint32 seen = 0;
    for (LogFilterData const& data : logFilterData)
    {
        if (!data.filter || (data.filter & (data.filter - 1)) || (seen & data.filter))
            return false;
        seen |= data.filter;
    }
    return true;
}

static_assert(AreLogFiltersDistinct(), "logFilterData: each filter has one bit, and one line");

#define CHECK_LOG_FILTER(F) static_assert(HasLogFilterData(F), "this log filter has no line in logFilterData")

class Log : public MaNGOS::Singleton<Log, MaNGOS::ClassLevelLockable<Log, std::mutex> >
{
        friend class MaNGOS::OperatorNew<Log>;
        Log();

        ~Log();
    public:
        void Initialize();

        void outCommand(uint32 account, const char* str, ...) ATTR_PRINTF(3, 4);
        void outString();                                   // any log level
        // any log level
        void outString(const char* str, ...)      ATTR_PRINTF(2, 3);
        // any log level
        void outError(const char* err, ...)       ATTR_PRINTF(2, 3);
        // log level >= 1
        void outBasic(const char* str, ...)       ATTR_PRINTF(2, 3);
        // log level >= 2
        void outDetail(const char* str, ...)      ATTR_PRINTF(2, 3);
        // log level >= 3
        void outDebug(const char* str, ...)       ATTR_PRINTF(2, 3);

        // log level >= level, unless the filter hides it; and in the file of the filter, if it has one (LogFilterFiles)
        void outFiltered(LogLevel level, LogFilters filter, const char* str, ...) ATTR_PRINTF(4, 5);

        void outErrorDb();                                  // any log level
        // any log level
        void outErrorDb(const char* err, ...)     ATTR_PRINTF(2, 3);
        // any log level
        void outChar(const char* str, ...)        ATTR_PRINTF(2, 3);

        void outErrorEventAI();                             // any log level
        // any log level
        void outErrorEventAI(const char* err, ...)      ATTR_PRINTF(2, 3);

        void outErrorScriptLib();                           // any log level
        // any log level
        void outErrorScriptLib(const char* err, ...)     ATTR_PRINTF(2, 3);

        void outWorldPacketDump(const char* socket, uint32 opcode, char const* opcodeName, ByteBuffer const& packet, bool incoming);
        // any log level
        void outCharDump(const char* str, uint32 account_id, uint32 guid, const char* name);
        void outRALog(const char* str, ...)       ATTR_PRINTF(2, 3);
        void outCustomLog(const char* str, ...)       ATTR_PRINTF(2, 3);
        uint32 GetLogLevel() const { return m_logLevel; }
        void SetLogLevel(char* level);
        static std::string GetTimestampStr();
        bool HasLogFilter(uint32 filter) const { return (m_logFilter & filter) != 0; }
        void SetLogFilter(LogFilters filter, bool on) { if (on) m_logFilter |= filter; else m_logFilter &= ~filter; }
        bool HasLogLevelOrHigher(LogLevel loglvl) const { return m_logLevel >= loglvl || (m_logFileLevel >= loglvl && m_hasLogFile); }
        // Whether outFiltered would write it somewhere
        bool IsLogged(LogLevel level, LogFilters filter) const
        {
            return (HasLogLevelOrHigher(level) && !HasLogFilter(filter)) || (m_filterFiles & filter) != 0;
        }
        bool IsOutCharDump() const { return m_charLog_Dump; }
        bool IsIncludeTime() const { return m_includeTime; }
        std::string GetTraceLog();

        static void WaitBeforeContinueIfNeed();

        // Set filename for scriptlibrary error output
        void setScriptLibraryErrorFile(char const* fname, char const* libName);

        void traceLog();

        // Waits until what was logged is on the screen: before writing there directly (progress bar, console)
        void Flush();

        // A line to type commands, always under the log. False when there is no terminal for it: nothing changes then
        bool OpenConsole(std::function<void(std::string const&)> command, std::function<std::vector<std::string>(std::string const&)> complete);
        // False: it was not open
        bool CloseConsole();
        // Only on the screen, as it is
        void outConsole(std::string const& text);

    private:
        struct Outputs;                                     // the screen and the files, see Log.cpp

        void openLogFile(char const* configFileName, char const* configTimeStampFlag, char const* channel);
        void openFilterFiles();
        FILE* openGmlogPerAccount(uint32 account);

        std::unique_ptr<Outputs> m_outputs;
        std::mutex m_traceLogMtx;

        // log/console control
        std::atomic<LogLevel> m_logLevel;
        std::atomic<LogLevel> m_logFileLevel;
        bool m_hasLogFile;
        bool m_hasConsole;
        bool m_includeTime;
        uint32 m_logFilter;
        uint32 m_filterFiles;                               // those that have a file of their own

        // cache values for after initilization use (like gm log per account case)
        std::string m_logsDir;
        std::string m_logsTimestamp;

        // char log control
        bool m_charLog_Dump;

        // gm log control
        bool m_gmlog_per_account;
        std::string m_gmlog_filename_format;
};

#define sLog MaNGOS::Singleton<Log>::Instance()

#define BASIC_LOG(...)                                  \
    do {                                                \
        if (sLog.HasLogLevelOrHigher(LOG_LVL_BASIC))    \
            sLog.outBasic(__VA_ARGS__);                 \
    } while(0)

#define BASIC_FILTER_LOG(F,...)                         \
    do {                                                \
        CHECK_LOG_FILTER(F);                            \
        if (sLog.IsLogged(LOG_LVL_BASIC, F))            \
            sLog.outFiltered(LOG_LVL_BASIC, F, __VA_ARGS__); \
    } while(0)

#define DETAIL_LOG(...)                                 \
    do {                                                \
        if (sLog.HasLogLevelOrHigher(LOG_LVL_DETAIL))   \
            sLog.outDetail(__VA_ARGS__);                \
    } while(0)

#define DETAIL_FILTER_LOG(F,...)                        \
    do {                                                \
        CHECK_LOG_FILTER(F);                            \
        if (sLog.IsLogged(LOG_LVL_DETAIL, F))           \
            sLog.outFiltered(LOG_LVL_DETAIL, F, __VA_ARGS__); \
    } while(0)

#define DEBUG_LOG(...)                                  \
    do {                                                \
        if (sLog.HasLogLevelOrHigher(LOG_LVL_DEBUG))    \
            sLog.outDebug(__VA_ARGS__);                 \
    } while(0)

#define DEBUG_FILTER_LOG(F,...)                         \
    do {                                                \
        CHECK_LOG_FILTER(F);                            \
        if (sLog.IsLogged(LOG_LVL_DEBUG, F))            \
            sLog.outFiltered(LOG_LVL_DEBUG, F, __VA_ARGS__); \
    } while(0)

#define ERROR_DB_FILTER_LOG(F,...)                      \
    do {                                                \
        CHECK_LOG_FILTER(F);                            \
        if (!sLog.HasLogFilter(F))                      \
            sLog.outErrorDb(__VA_ARGS__);               \
    } while(0)

#define ERROR_DB_STRICT_LOG(...) \
    ERROR_DB_FILTER_LOG(LOG_FILTER_DB_STRICTED_CHECK, __VA_ARGS__)

// primary for script library
void outstring_log();
void outstring_log(const char* str, ...) ATTR_PRINTF(1, 2);
void detail_log(const char* str, ...) ATTR_PRINTF(1, 2);
void debug_log(const char* str, ...) ATTR_PRINTF(1, 2);
void error_log(const char* str, ...) ATTR_PRINTF(1, 2);
void error_db_log(const char* str, ...) ATTR_PRINTF(1, 2);
void setScriptLibraryErrorFile(char const* fname, char const* libName);
void script_error_log(const char* str, ...) ATTR_PRINTF(1, 2);

#endif
