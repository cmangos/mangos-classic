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

#include "Common.h"
#include "Log/Log.h"
#include "Policies/Singleton.h"
#include "Config/Config.h"
#include "Util/Util.h"
#include "Util/ByteBuffer.h"
#include "Util/ProgressBar.h"

#include <fstream>
#include <iostream>
#include <thread>
#include <algorithm>
#include <cstdarg>
#include <cstring>
#include <ctime>
#include <map>
#include <sstream>

#include <boost/stacktrace.hpp>

#include <cm/log/Log.h>

INSTANTIATE_SINGLETON_1(Log);

using cm::log::Channel;
using cm::log::Color;
using cm::log::Level;

namespace
{
    char const* const FILE_PATTERN = "%Y-%m-%d %H:%M:%S %K%v";

    // LogLevel, as cm::log has it: what is logged at any level is Level::info
    Level ToLevel(LogLevel level)
    {
        return Level(uint8(Level::info) + level);
    }

    LogLevel ToLogLevel(int32 level)
    {
        return LogLevel(std::clamp<int32>(level, LOG_LVL_MINIMAL, LOG_LVL_DEBUG));
    }

    // LogMaxSize, in bytes
    size_t MaxFileSize()
    {
        int32 const megabytes = sConfig.GetIntDefault("LogMaxSize", 50);
        return megabytes > 0 ? size_t(std::min(megabytes, 2000)) << 20 : 0;
    }

    // LogColors: "normal details debug error", numbers from 0 to 14
    bool ReadColors(std::string const& str, cm::log::Colors& colors)
    {
        static Color const numbers[] =
        {
            Color::black, Color::red, Color::green, Color::yellow, Color::blue, Color::magenta, Color::cyan, Color::white,
            Color::bright_yellow, Color::bright_red, Color::bright_green, Color::bright_blue, Color::bright_magenta,
            Color::bright_cyan, Color::bright_white
        };

        Color read[4];
        std::istringstream ss(str);
        for (Color& color : read)
        {
            size_t number;
            if (!(ss >> number) || number >= std::size(numbers))
                return false;
            color = numbers[number];
        }

        colors.info = read[0];
        colors.basic = colors.detail = read[1];
        colors.debug = read[2];
        colors.error = read[3];
        return true;
    }

    std::string Format(char const* str, va_list ap)
    {
        char buf[1024];
        va_list again;
        va_copy(again, ap);
        int const length = vsnprintf(buf, sizeof(buf), str, ap);
        std::string out;
        if (length > 0 && size_t(length) < sizeof(buf))
            out.assign(buf, length);
        else if (length > 0)
        {
            out.resize(length);
            vsnprintf(&out[0], out.size() + 1, str, again);
        }
        va_end(again);
        return out;
    }
}

// Each output (the screen, each file) is written by a thread of its own: who logs never waits for a terminal or a disk
struct Log::Outputs
{
    cm::log::Log log;
    cm::log::Output screen;
    cm::log::Output scriptFile;

    // on the screen, in LogFile, and in a file of their own
    Channel error     = log.channel("error", "ERROR:");
    Channel db        = log.channel("db", "ERROR:");
    Channel eventAI   = log.channel("eventai", "ERROR CreatureEventAI: ");
    Channel script    = log.channel("script", "<Scripting Library ERROR>: ");
    // in a file of their own only
    Channel gm        = log.channel("gm", "", true);
    Channel character = log.channel("char", "", true);
    Channel ra        = log.channel("ra", "", true);
    Channel packets   = log.channel("packets", "", true);
    Channel custom    = log.channel("custom", "", true);

    // for each filter with a file: what is shown everywhere, and what the filter leaves to the file only
    struct FilterChannels
    {
        Channel shown;
        Channel hidden;
    };
    std::map<LogFilters, FilterChannels> filters;
};

// The text of a function that takes a format and its arguments
#define LOG_TEXT(NAME, STR)       \
    va_list ap;                   \
    va_start(ap, STR);            \
    std::string const NAME = Format(STR, ap); \
    va_end(ap)

Log::Log() :
    m_logLevel(LOG_LVL_MINIMAL), m_logFileLevel(LOG_LVL_MINIMAL), m_hasLogFile(false), m_hasConsole(false), m_includeTime(false), m_logFilter(0), m_filterFiles(0),
    m_charLog_Dump(false), m_gmlog_per_account(false)
{
    Initialize();
}

Log::~Log() = default;

void Log::SetLogLevel(char* level)
{
    m_logLevel = ToLogLevel(atoi(level));
    m_outputs->screen.set_level(ToLevel(m_logLevel));

    outString("LogLevel is %u", uint32(m_logLevel.load()));
}

void Log::Initialize()
{
    m_outputs.reset();                                      // the files are closed before they are opened again
    m_outputs = std::make_unique<Outputs>();
    m_hasLogFile = false;

    /// Common log files data
    m_logsDir = sConfig.GetStringDefault("LogsDir");
    if (!m_logsDir.empty())
    {
        if ((m_logsDir.at(m_logsDir.length() - 1) != '/') && (m_logsDir.at(m_logsDir.length() - 1) != '\\'))
            m_logsDir.append("/");
    }

    m_logsTimestamp = "_" + GetTimestampStr();

    // The screen
    m_includeTime  = sConfig.GetBoolDefault("LogTime", false);
    m_logLevel     = ToLogLevel(sConfig.GetIntDefault("LogLevel", 0));
    m_logFileLevel = ToLogLevel(sConfig.GetIntDefault("LogFileLevel", 0));

    cm::log::ScreenOptions screen;
    screen.level = ToLevel(m_logLevel);
    screen.pattern = m_includeTime ? "%^%H:%M:%S %v%$" : "%^%v%$";
    screen.errors_to_stderr = true;
    if (!ReadColors(sConfig.GetStringDefault("LogColors"), screen.colors))
        screen.use_color = cm::log::UseColor::never;
    m_outputs->screen = m_outputs->log.add_screen(screen);

    /// Open specific log files
    openLogFile("LogFile", "LogTimestamp", nullptr);

    m_gmlog_per_account = sConfig.GetBoolDefault("GmLogPerAccount", false);
    if (!m_gmlog_per_account)
        openLogFile("GMLogFile", "GmLogTimestamp", "gm");
    else
    {
        // GM log settings for per account case
        m_gmlog_filename_format = sConfig.GetStringDefault("GMLogFile");
        if (!m_gmlog_filename_format.empty())
        {
            bool m_gmlog_timestamp = sConfig.GetBoolDefault("GmLogTimestamp", false);

            size_t dot_pos = m_gmlog_filename_format.find_last_of('.');
            if (dot_pos != std::string::npos)
            {
                if (m_gmlog_timestamp)
                    m_gmlog_filename_format.insert(dot_pos, m_logsTimestamp);

                m_gmlog_filename_format.insert(dot_pos, "_#%u");
            }
            else
            {
                m_gmlog_filename_format += "_#%u";

                if (m_gmlog_timestamp)
                    m_gmlog_filename_format += m_logsTimestamp;
            }

            m_gmlog_filename_format = m_logsDir + m_gmlog_filename_format;
        }
    }

    openLogFile("CharLogFile", "CharLogTimestamp", "char");
    openLogFile("DBErrorLogFile", nullptr, "db");
    openLogFile("EventAIErrorLogFile", nullptr, "eventai");
    openLogFile("SD2ErrorLogFile", nullptr, "script");
    openLogFile("RaLogFile", nullptr, "ra");
    openLogFile("WorldLogFile", "WorldLogTimestamp", "packets");
    openLogFile("CustomLogFile", nullptr, "custom");

    openFilterFiles();

    // The lines before a crash are the ones that matter
    m_outputs->log.save_on_crash();

    m_logFilter = 0;
    for (LogFilterData const& data : logFilterData)
        if (sConfig.GetBoolDefault(data.configName, data.defaultState))
            m_logFilter |= data.filter;

    // Char log settings
    m_charLog_Dump = sConfig.GetBoolDefault("CharLogDump", false);
}

// Opens the file of a channel, or the main one (LogFile) without a channel
void Log::openLogFile(char const* configFileName, char const* configTimeStampFlag, char const* channel)
{
    std::string logfn = sConfig.GetStringDefault(configFileName);
    if (logfn.empty())
        return;

    if (configTimeStampFlag && sConfig.GetBoolDefault(configTimeStampFlag, false))
    {
        size_t dot_pos = logfn.find_last_of('.');
        if (dot_pos != std::string::npos)
            logfn.insert(dot_pos, m_logsTimestamp);
        else
            logfn += m_logsTimestamp;
    }

    cm::log::FileOptions file;
    file.path = m_logsDir + logfn;
    if (channel)
    {
        file.pattern = "%Y-%m-%d %H:%M:%S %v";
        file.channels = { channel };
    }
    else
    {
        file.pattern = FILE_PATTERN;
        file.level = ToLevel(m_logFileLevel);
        file.append = sConfig.GetBoolDefault("LogAppend", false);
    }

    // The journals (what characters, game masters and remote consoles did) are never deleted
    int32 const days = sConfig.GetIntDefault("LogKeepDays", 7);
    bool const journal = channel && (strcmp(channel, "char") == 0 || strcmp(channel, "gm") == 0 || strcmp(channel, "ra") == 0);
    if (!journal)
        file.max_bytes = MaxFileSize();
    if (days > 0 && !journal)
    {
        file.rotation = cm::log::Daily{ uint16(std::min(days, 3650)) };
        file.append = true;
    }

    std::string why;
    auto const output = m_outputs->log.add_file(file, &why);
    if (!output)
    {
        outError("%s: cannot open the log file: %s", configFileName, why.c_str());
        return;
    }
    if (!channel)
        m_hasLogFile = true;
    else if (strcmp(channel, "script") == 0)
        m_outputs->scriptFile = *output;
}

FILE* Log::openGmlogPerAccount(uint32 account)
{
    if (m_gmlog_filename_format.empty())
        return nullptr;

    char namebuf[MANGOS_PATH_MAX];
    snprintf(namebuf, MANGOS_PATH_MAX, m_gmlog_filename_format.c_str(), account);
    return fopen(namebuf, "a");
}

std::string Log::GetTimestampStr()
{
    time_t t = time(nullptr);
    tm* aTm = localtime(&t);
    //       YYYY   year
    //       MM     month (2 digits 01-12)
    //       DD     day (2 digits 01-31)
    //       HH     hour (2 digits 00-23)
    //       MM     minutes (2 digits 00-59)
    //       SS     seconds (2 digits 00-59)
    char buf[20];
    int snRes = snprintf(buf, 20, "%04d-%02d-%02d_%02d-%02d-%02d", aTm->tm_year + 1900, aTm->tm_mon + 1, aTm->tm_mday, aTm->tm_hour, aTm->tm_min, aTm->tm_sec);
    if (snRes < 0 || snRes >= sizeof(buf))
        return "";
    return std::string(buf);
}

// LogFilterFiles: the names of the filters that have a file of their own, "spell_cast combat" for spell_cast.log and combat.log
void Log::openFilterFiles()
{
    m_filterFiles = 0;
    std::istringstream names(sConfig.GetStringDefault("LogFilterFiles"));
    std::string name;
    while (names >> name)
    {
        auto const data = std::find_if(std::begin(logFilterData), std::end(logFilterData), [&](LogFilterData const& one) { return name == one.name; });
        // What db_stricted_check is about are database errors, in DBErrorLogFile
        if (data == std::end(logFilterData) || data->filter == LOG_FILTER_DB_STRICTED_CHECK)
        {
            outError("LogFilterFiles: \"%s\" is not a log filter that can have a file", name.c_str());
            continue;
        }

        cm::log::FileOptions file;
        file.path = m_logsDir + name + ".log";
        file.level = Level::debug;
        file.pattern = "%Y-%m-%d %H:%M:%S %v";
        file.channels = { name, name + " hidden" };
        file.max_bytes = MaxFileSize();
        if (int32 const days = sConfig.GetIntDefault("LogKeepDays", 7); days > 0)
            file.rotation = cm::log::Daily{ uint16(std::min(days, 3650)) };

        std::string why;
        if (!m_outputs->log.add_file(file, &why))
        {
            outError("LogFilterFiles: cannot open the log file: %s", why.c_str());
            continue;
        }
        m_outputs->filters[data->filter] = { m_outputs->log.channel(name), m_outputs->log.channel(name + " hidden", "", true) };
        m_filterFiles |= data->filter;
    }
}

void Log::Flush()
{
    m_outputs->log.flush(std::chrono::seconds(1));
}

bool Log::OpenConsole(std::function<void(std::string const&)> command, std::function<std::vector<std::string>(std::string const&)> complete)
{
    cm::log::ConsoleOptions options;
    options.prompt = "mangos>";
    options.command = std::move(command);
    options.complete = std::move(complete);
    m_hasConsole = m_outputs->log.open_console(m_outputs->screen, std::move(options));
    return m_hasConsole;
}

bool Log::CloseConsole()
{
    if (!m_hasConsole)
        return false;

    m_outputs->log.close_console();
    m_hasConsole = false;
    return true;
}

void Log::outConsole(std::string const& text)
{
    m_outputs->log.print(m_outputs->screen, text);
}

void Log::outString()
{
    m_outputs->log.write(Level::info, "");
}

void Log::outString(const char* str, ...)
{
    if (!str)
        return;

    LOG_TEXT(text, str);
    m_outputs->log.write(Level::info, text);
}

void Log::outError(const char* err, ...)
{
    if (!err)
        return;

    LOG_TEXT(text, err);
    m_outputs->log.write(m_outputs->error, Level::error, text);
}

void Log::outErrorDb()
{
    m_outputs->log.write(m_outputs->db, Level::error, "");
}

void Log::outErrorDb(const char* err, ...)
{
    if (!err)
        return;

    LOG_TEXT(text, err);
    m_outputs->log.write(m_outputs->db, Level::error, text);
}

void Log::outErrorEventAI()
{
    m_outputs->log.write(m_outputs->eventAI, Level::error, "");
}

void Log::outErrorEventAI(const char* err, ...)
{
    if (!err)
        return;

    LOG_TEXT(text, err);
    m_outputs->log.write(m_outputs->eventAI, Level::error, text);
}

void Log::outErrorScriptLib()
{
    m_outputs->log.write(m_outputs->script, Level::error, "");
}

void Log::outErrorScriptLib(const char* err, ...)
{
    if (!err)
        return;

    LOG_TEXT(text, err);
    m_outputs->log.write(m_outputs->script, Level::error, text);
}

void Log::outBasic(const char* str, ...)
{
    if (!str || !HasLogLevelOrHigher(LOG_LVL_BASIC))
        return;

    LOG_TEXT(text, str);
    m_outputs->log.write(Level::basic, text);
}

void Log::outDetail(const char* str, ...)
{
    if (!str || !HasLogLevelOrHigher(LOG_LVL_DETAIL))
        return;

    LOG_TEXT(text, str);
    m_outputs->log.write(Level::detail, text);
}

void Log::outDebug(const char* str, ...)
{
    if (!str || !HasLogLevelOrHigher(LOG_LVL_DEBUG))
        return;

    LOG_TEXT(text, str);
    m_outputs->log.write(Level::debug, text);
}

void Log::outFiltered(LogLevel level, LogFilters filter, const char* str, ...)
{
    if (!str || !IsLogged(level, filter))
        return;

    LOG_TEXT(text, str);
    auto const file = m_outputs->filters.find(filter);
    bool const hasFile = file != m_outputs->filters.end();
    if (!HasLogFilter(filter))
        m_outputs->log.write(hasFile ? file->second.shown : Channel(), ToLevel(level), text);
    else if (hasFile)
        m_outputs->log.write(file->second.hidden, ToLevel(level), text);
}

void Log::outCommand(uint32 account, const char* str, ...)
{
    if (!str)
        return;

    LOG_TEXT(text, str);
    m_outputs->log.write(Level::detail, text);

    if (!m_gmlog_per_account)
        m_outputs->log.write(m_outputs->gm, Level::info, text);
    else if (FILE* per_file = openGmlogPerAccount(account))
    {
        time_t const now = time(nullptr);
        char timestamp[32];
        strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));
        fprintf(per_file, "%s %s\n", timestamp, text.c_str());
        fclose(per_file);
    }
}

void Log::outChar(const char* str, ...)
{
    if (!str)
        return;

    LOG_TEXT(text, str);
    m_outputs->log.write(m_outputs->character, Level::info, text);
}

void Log::outWorldPacketDump(const char* socket, uint32 opcode, char const* opcodeName, ByteBuffer const& packet, bool incoming)
{
    if (!m_outputs->log.enabled(m_outputs->packets, Level::info))
        return;

    char line[256];
    snprintf(line, sizeof(line), "\n%s:\nSOCKET: %s\nLENGTH: %u\nOPCODE: %s (0x%.4X)\nDATA:\n",
             incoming ? "CLIENT" : "SERVER", socket, static_cast<uint32>(packet.size()), opcodeName, opcode);

    std::string text = line;
    text.reserve(text.size() + packet.size() * 3 + packet.size() / 16 + 4);
    size_t p = 0;
    while (p < packet.size())
    {
        for (size_t j = 0; j < 16 && p < packet.size(); ++j)
        {
            snprintf(line, sizeof(line), "%.2X ", packet[p++]);
            text += line;
        }

        text += "\n";
    }

    text += "\n";
    m_outputs->log.write(m_outputs->packets, Level::info, text);
}

void Log::outCharDump(const char* str, uint32 account_id, uint32 guid, const char* name)
{
    std::ostringstream ss;
    ss << "\n== START DUMP == (account: " << account_id << " guid: " << guid << " name: " << name << " )\n" << str
       << "\n== END DUMP ==";
    m_outputs->log.write(m_outputs->character, Level::info, ss.str());
}

void Log::outRALog(const char* str, ...)
{
    if (!str)
        return;

    LOG_TEXT(text, str);
    m_outputs->log.write(m_outputs->ra, Level::info, text);
}

void Log::outCustomLog(const char* str, ...)
{
    if (!str)
        return;

    LOG_TEXT(text, str);
    m_outputs->log.write(m_outputs->custom, Level::info, text);
}

void Log::WaitBeforeContinueIfNeed()
{
    int mode = sConfig.GetIntDefault("WaitAtStartupError", 0);

    sLog.Flush();
    if (mode < 0)
    {
        printf("\nPress <Enter> for continue\n");

        std::string line;
        std::getline(std::cin, line);
    }
    else if (mode > 0)
    {
        printf("\nWait %u secs for continue.\n", static_cast<uint8>(mode));
        BarGoLink bar(mode);
        for (int i = 0; i < mode; ++i)
        {
            bar.step();
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
    }
}

void Log::setScriptLibraryErrorFile(char const* fname, char const* libName)
{
    m_outputs->log.remove(m_outputs->scriptFile);
    m_outputs->script = m_outputs->log.channel(libName ? std::string("script ") + libName : "script",
        libName ? std::string("<") + libName + " ERROR>: " : "");

    if (!fname)
        return;

    cm::log::FileOptions file;
    file.path = m_logsDir + fname;
    file.pattern = "%Y-%m-%d %H:%M:%S %v";
    file.channels = { libName ? std::string("script ") + libName : "script" };
    if (auto const output = m_outputs->log.add_file(file))
        m_outputs->scriptFile = *output;
}

void outstring_log()
{
    sLog.outString();
}

void outstring_log(const char* str, ...)
{
    if (!str)
        return;

    char buf[256];
    va_list ap;
    va_start(ap, str);
    vsnprintf(buf, 256, str, ap);
    va_end(ap);

    sLog.outString("%s", buf);
}

void detail_log(const char* str, ...)
{
    if (!str)
        return;

    char buf[256];
    va_list ap;
    va_start(ap, str);
    vsnprintf(buf, 256, str, ap);
    va_end(ap);

    sLog.outDetail("%s", buf);
}

void debug_log(const char* str, ...)
{
    if (!str)
        return;

    char buf[256];
    va_list ap;
    va_start(ap, str);
    vsnprintf(buf, 256, str, ap);
    va_end(ap);

    DEBUG_LOG("%s", buf);
}

void error_log(const char* str, ...)
{
    if (!str)
        return;

    char buf[256];
    va_list ap;
    va_start(ap, str);
    vsnprintf(buf, 256, str, ap);
    va_end(ap);

    sLog.outError("%s", buf);
}

void error_db_log(const char* str, ...)
{
    if (!str)
        return;

    char buf[256];
    va_list ap;
    va_start(ap, str);
    vsnprintf(buf, 256, str, ap);
    va_end(ap);

    sLog.outErrorDb("%s", buf);
}

void setScriptLibraryErrorFile(char const* fname, char const* libName)
{
    sLog.setScriptLibraryErrorFile(fname, libName);
}

void script_error_log(const char* str, ...)
{
    if (!str)
        return;

    char buf[256];
    va_list ap;
    va_start(ap, str);
    vsnprintf(buf, 256, str, ap);
    va_end(ap);

    sLog.outErrorScriptLib("%s", buf);
}

void Log::traceLog()
{
    outCustomLog("%s", GetTraceLog().c_str());
}

// has to be in a locked enviroment on linux
std::string Log::GetTraceLog()
{
    std::lock_guard<std::mutex> guard(m_traceLogMtx);
    std::stringstream ss;
    ss << boost::stacktrace::stacktrace(); // warning - not async-safe - hence the locking
    return ss.str();
}
