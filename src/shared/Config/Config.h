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

#ifndef CONFIG_H
#define CONFIG_H

#include "Common.h"
#include "Policies/Singleton.h"
#include "Platform/Define.h"
#include <cm/config/Settings.h>

#include <string>
#include <string_view>
#include <vector>

/// A configuration, for the code of the servers: everything is done by cm::config::Settings, in cm_base
class Config
{
    public:
        // A file and nothing else
        bool SetSource(const std::string& file, const std::string& envVarPrefix);
        // The settings of a server: the database that has the name of this file, or the one that is given instead. When it starts, the
        // file is imported and renamed if it is there, and something may be asked in the terminal. documentation is the text of the
        // .conf.dist file. asked: the user gave the name of the file. Does not use the log, which a daemon starts later
        bool SetServerSource(const std::string& file, bool asked, const std::string& database, const std::string& envVarPrefix, std::string_view documentation, bool start);
        bool Reload();
        // Why one of these failed
        std::string const& GetError() const { return m_error; }

        // The options --set, --settings and --show, then --reset: the answers go to the standard output
        bool RunCommands(std::vector<std::string> const& changes, std::string const* listed, bool show) const;
        bool RunReset() const;
        void LogOrigin() const;

        bool IsSet(const std::string& name) const;

        const std::string GetStringDefault(const std::string& name, const std::string& def = "") const;
        bool GetBoolDefault(const std::string& name, bool def) const;
        int32 GetIntDefault(const std::string& name, int32 def) const;
        float GetFloatDefault(const std::string& name, float def) const;

        const std::string& GetFilename() const { return m_filename; }
        // To see and to change them
        cm::config::Settings& GetSettings() const { return m_settings; }

        // A file or a folder that comes with the server: in the current folder, else beside the main configuration file,
        // else beside the program. A whole path: a daemon changes its current folder. As it is given when it is nowhere
        static std::string FindFile(std::string const& name);

    private:
        bool Done(cm::expected<void, std::string> const& result);

        mutable cm::config::Settings m_settings;
        std::string m_filename;
        std::string m_error;
};

#define sConfig MaNGOS::Singleton<Config>::Instance()

#endif
