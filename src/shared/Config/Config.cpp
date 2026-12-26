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

#include "Config.h"
#include "Policies/Singleton.h"
#include "Util/Util.h"

#include <cm/paths/Paths.h>

#include <algorithm>
#include <filesystem>
#include <iostream>
#include <sstream>

INSTANTIATE_SINGLETON_1(Config);

bool Config::Done(cm::expected<void, std::string> const& result)
{
    m_error = result ? std::string() : result.error();
    m_filename = m_settings.file().string();
    return result.has_value();
}

bool Config::SetSource(const std::string& file, const std::string& envVarPrefix)
{
    cm::config::Options options;
    options.file = FindFile(file);
    options.environment = envVarPrefix;
    return Done(m_settings.open(std::move(options)));
}

namespace
{
    // Long enough for somebody who is there, and a server that starts by itself does not wait for ever
    cm::config::Ask const AskInTerminal = cm::config::ask_in_terminal(std::chrono::seconds(30));

    // "hostname;port;username;password;database" without the password
    std::string HidePassword(std::string const& /*name*/, std::string const& value)
    {
        if (std::count(value.begin(), value.end(), ';') != 4)
            return value;

        size_t begin = 0;
        for (int i = 0; i < 3; ++i)
            begin = value.find(';', begin) + 1;
        return value.substr(0, begin) + "***" + value.substr(value.find(';', begin));
    }
}

bool Config::SetServerSource(const std::string& file, bool asked, const std::string& database, const std::string& envVarPrefix, std::string_view documentation, bool start)
{
    cm::config::Options options;
    options.file = file;
    options.asked = asked;
    options.database = database;
    options.environment = envVarPrefix;
    options.documentation = documentation;
    options.version_name = "ConfVersion";
    options.shown = HidePassword;
    return Done(start ? m_settings.start(std::move(options), AskInTerminal) : m_settings.open(std::move(options)));
}

bool Config::Reload()
{
    return Done(m_settings.reload());
}

bool Config::RunCommands(std::vector<std::string> const& changes, std::string const* listed, bool show) const
{
    bool const done = m_settings.run(changes, listed, std::cout);
    if (show)
    {
        std::cout << m_settings.show();
    }
    return done;
}

bool Config::RunReset() const
{
    if (AskInTerminal("All the settings of this file are about to take their default values:\n\n  " + m_settings.database().string()
                      + "\n\nThe addresses of the databases too. The present settings are kept in a copy.\n\nWhat do you want to do?", { "Set the default values", "Cancel" }, 1) != 0u)
    {
        std::cout << "Nothing is changed." << std::endl;
        return false;
    }

    auto const done = m_settings.reset();
    std::cout << (done ? *done : done.error()) << std::endl;
    return done.has_value();
}

void Config::LogOrigin() const
{
    std::istringstream lines(m_settings.describe_origin());
    for (std::string line; std::getline(lines, line);)
    {
        if (m_settings.copy_error().empty())
            sLog.outString("%s", line.c_str());
        else
            sLog.outError("%s", line.c_str());
    }
}

std::string Config::FindFile(std::string const& name)
{
    try
    {
        std::filesystem::path const found = cm::paths::find(name, std::filesystem::path(sConfig.GetFilename()).parent_path());
        return std::filesystem::exists(found) ? std::filesystem::absolute(found).lexically_normal().string() : name;
    }
    catch (std::exception const&)                           // a path this system cannot write
    {
        return name;
    }
}

bool Config::IsSet(const std::string& name) const
{
    return m_settings.is_set(name);
}

const std::string Config::GetStringDefault(const std::string& name, const std::string& def) const
{
    return m_settings.find(name).value_or(def);
}

bool Config::GetBoolDefault(const std::string& name, bool def) const
{
    auto const value = GetStringDefault(name, def ? "true" : "false");

    std::string valueLower;
    std::transform(value.cbegin(), value.cend(), std::back_inserter(valueLower), ::tolower);

    return valueLower == "true" || valueLower == "1" || valueLower == "yes";
}

int32 Config::GetIntDefault(const std::string& name, int32 def) const
{
    auto const value = GetStringDefault(name, std::to_string(def));

    return std::stoi(value);
}

float Config::GetFloatDefault(const std::string& name, float def) const
{
    auto const value = GetStringDefault(name, std::to_string(def));

    return std::stof(value);
}
