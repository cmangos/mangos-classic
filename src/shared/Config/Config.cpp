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

namespace
{
    struct Module
    {
        std::string name;                                   // that of its file: anticheat
        std::shared_ptr<cm::config::Settings> settings;
        std::string error;
    };
    struct MissingModule
    {
        std::string file;
        std::string begin;                                  // of the names of its settings: AiPlayerbot.
        std::string why;
    };

    std::vector<Module> modules;                            // both are filled when the server starts, then only read
    std::vector<MissingModule> missingModules;

    std::string Lower(std::string text)
    {
        std::transform(text.begin(), text.end(), text.begin(), ::tolower);
        return text;
    }

    Module const* FindModule(std::string const& name)
    {
        auto const found = std::find_if(modules.begin(), modules.end(), [&](Module const& module) { return Lower(module.name) == Lower(name); });
        return found == modules.end() ? nullptr : &*found;
    }

    // Set or not: one of those that the program knows, or of those that the user added
    bool HasSetting(cm::config::Settings const& settings, std::string const& name)
    {
        return !name.empty() && Lower(settings.list(name)).rfind(Lower(name) + " ", 0) == 0;
    }

    // The one that a setting, or a part of its name, belongs to
    MissingModule const* FindMissingModule(std::string const& name)
    {
        for (MissingModule const& missing : missingModules)
            if (Lower(name + ".").rfind(Lower(missing.begin), 0) == 0)
                return &missing;
        for (MissingModule const& missing : missingModules)
            if (Lower(std::filesystem::path(missing.file).stem().string()) == Lower(name))
                return &missing;
        return nullptr;
    }

    // The file of a module, or where it would be: a new one is made beside the settings of the server
    std::filesystem::path FindPlace(std::string const& file, bool asked)
    {
        std::filesystem::path const place = Config::FindFile(file);
        std::filesystem::path const database = Config::FindFile(std::filesystem::path(file).replace_extension(".db").string());
        std::error_code error;
        if (asked || std::filesystem::exists(place, error))
            return place;
        if (std::filesystem::exists(database, error))
            return std::filesystem::path(database).replace_extension(".conf");
        return sConfig.GetSettings().database().parent_path() / place.filename();
    }

    bool HasPart(cm::config::Settings const& settings, std::string const& part)
    {
        return settings.list(part).rfind("No setting has ", 0) != 0;
    }
}

bool Config::Done(cm::expected<void, std::string> const& result)
{
    m_error = result ? std::string() : result.error();
    m_filename = m_settings->file().string();
    return result.has_value();
}

bool Config::SetSource(const std::string& file, const std::string& envVarPrefix)
{
    if (Module const* module = FindModule(std::filesystem::path(file).stem().string()))
    {
        m_settings = module->settings;
        bool const isImported = std::filesystem::exists(m_settings->file());
        bool const isRead = Done(m_settings->reload());
        if (isRead && isImported)
            LogOrigin();
        return isRead;
    }

    cm::config::Options options;
    options.file = FindFile(file);
    options.environment = envVarPrefix;
    return Done(m_settings->open(std::move(options)));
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
    return Done(start ? m_settings->start(std::move(options), AskInTerminal) : m_settings->open(std::move(options)));
}

void Config::AddModule(const std::string& file, bool asked, const std::string& envVarPrefix, std::string_view documentation, bool start)
{
    std::filesystem::path const place = FindPlace(file, asked);
    cm::config::Options options;
    options.file = place;
    options.asked = asked;
    options.environment = envVarPrefix;
    options.documentation = documentation;
    options.version_name = "ConfVersion";

    Module module{ place.stem().string(), std::make_shared<cm::config::Settings>(), "" };
    auto const result = start ? module.settings->start(std::move(options), AskInTerminal) : module.settings->open(std::move(options));
    if (!result)
        module.error = result.error();
    modules.push_back(std::move(module));
}

void Config::AddMissingModule(const std::string& file, const std::string& begin, const std::string& why)
{
    missingModules.push_back({ file, begin, why });
}

void Config::LogModules()
{
    for (MissingModule const& missing : missingModules)
    {
        std::filesystem::path const place = FindPlace(missing.file, false);
        std::filesystem::path const database = std::filesystem::path(place).replace_extension(".db");
        std::error_code error;
        if (!FindModule(place.stem().string()) && (std::filesystem::exists(place, error) || std::filesystem::exists(database, error)))
            sLog.outString("%s is not used. %s", (std::filesystem::exists(place, error) ? place : database).string().c_str(), missing.why.c_str());
    }

    for (Module const& module : modules)
    {
        Config config;
        config.m_settings = module.settings;
        if (module.error.empty())
            config.LogOrigin();
        else
            sLog.outError("%s is off. %s", module.name.c_str(), module.error.c_str());
    }
}

bool Config::Reload()
{
    return Done(m_settings->reload());
}

std::string Config::Show() const
{
    std::string text = m_settings->show();
    for (Module const& module : modules)
        text += "\n" + module.name + ":\n" + (module.error.empty() ? module.settings->show() : module.error + "\n");
    return text;
}

std::string Config::List(std::string const& part) const
{
    if (Module const* module = FindModule(part))
        return module->settings->list("");

    if (part.empty())
    {
        std::string text = m_settings->list("");
        for (Module const& module : modules)
            text += "\nThere are others for " + module.name + ": ask for " + module.name + ".";
        return text + (modules.empty() ? "" : "\n");
    }

    std::string text;
    if (HasPart(*m_settings, part))
        text = m_settings->list(part);
    for (Module const& module : modules)
        if (HasPart(*module.settings, part))
            text += (text.empty() ? "" : "\n") + module.name + ":\n" + module.settings->list(part);
    if (!text.empty())
        return text;

    MissingModule const* missing = FindMissingModule(part);
    return missing ? missing->why + "\n" : m_settings->list(part);
}

cm::expected<std::string, std::string> Config::Change(std::string const& name, std::string const& value, cm::config::Settings** changed) const
{
    cm::config::Settings* settings = m_settings.get();
    std::string wanted = name;
    if (!HasSetting(*settings, name))
    {
        for (Module const& module : modules)
            if (HasSetting(*module.settings, name))
                settings = module.settings.get();

        size_t const dot = name.find('.');
        if (settings == m_settings.get() && dot != std::string::npos)
        {
            Module const* named = FindModule(name.substr(0, dot));
            if (named && HasSetting(*named->settings, name.substr(dot + 1)))
            {
                settings = named->settings.get();
                wanted = name.substr(dot + 1);
            }
            else if (MissingModule const* missing = FindMissingModule(name))
                return cm::unexpected(missing->why);
            else if (!HasPart(*settings, name.substr(0, dot + 1)))
            {
                // Some names are made by the user, AiPlayerbot.WorldBuff.2: with those that begin like it
                for (Module const& module : modules)
                    if (HasPart(*module.settings, name.substr(0, dot + 1)))
                        settings = module.settings.get();
            }
        }
    }

    if (changed)
        *changed = settings;

    // A file that is there is imported first, and that is said
    std::string imported;
    std::error_code error;
    if (std::filesystem::exists(settings->file(), error) && settings->reload())
        imported = settings->describe_origin() + "\n";

    auto result = settings->change(wanted, value);
    if (result)
        *result = imported + *result;
    return result;
}

bool Config::RunCommands(std::vector<std::string> const& changes, std::string const* listed, bool show) const
{
    bool done = true;
    for (std::string const& change : changes)
    {
        size_t const equals = change.find('=');
        size_t const end = change.find_last_not_of(" \t", equals == 0 || equals == std::string::npos ? std::string::npos : equals - 1);
        cm::config::Settings* changed = nullptr;
        auto const result = equals == std::string::npos ? cm::expected<std::string, std::string>(cm::unexpected(std::string("Write it name=value.")))
                            : Change(change.substr(0, end + 1), change.substr(equals + 1), &changed);
        std::cout << (result ? *result : result.error()) << std::endl;
        done = result && changed && changed->reload() && done;
    }

    if (listed)
        std::cout << List(*listed);
    if (show)
        std::cout << Show();
    return done;
}

bool Config::RunReset() const
{
    std::vector<cm::config::Settings*> all = { m_settings.get() };
    std::vector<std::string> choices = { "Set the default values in " + m_settings->database().string() + ", the addresses of the databases too" };
    for (Module const& module : modules)
    {
        all.push_back(module.settings.get());
        choices.push_back("Set the default values in " + module.settings->database().string());
    }
    choices.push_back("Cancel");

    auto const choice = AskInTerminal("All the settings of one of these files are about to take their default values. The present settings are kept in a copy.\n\nWhat do you want to do?",
                                      choices, choices.size() - 1);
    if (!choice || *choice >= all.size())
    {
        std::cout << "Nothing is changed." << std::endl;
        return false;
    }

    auto const done = all[*choice]->reset();
    std::cout << (done ? *done : done.error()) << std::endl;
    return done.has_value();
}

void Config::LogOrigin() const
{
    std::istringstream lines(m_settings->describe_origin());
    for (std::string line; std::getline(lines, line);)
    {
        if (m_settings->copy_error().empty())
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
    return m_settings->is_set(name);
}

const std::string Config::GetStringDefault(const std::string& name, const std::string& def) const
{
    return m_settings->find(name).value_or(def);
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
