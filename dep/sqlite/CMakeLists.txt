#
# This file is part of the CMaNGOS Project. See AUTHORS file for Copyright information
#
# This program is free software; you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation; either version 2 of the License, or
# (at your option) any later version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with this program; if not, write to the Free Software
# Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
#

# Provides cmangos-sqlite

set(SQLITE_MIN_VERSION 3.38.0)                              # unixepoch()
set(SQLITE_FETCH_VERSION 3.55.0)

dependency_origin(SQLITE SQLite3)

if(SQLITE_PROVIDED)
  unset(SQLite3_INCLUDE_DIR CACHE)
  unset(SQLite3_LIBRARY CACHE)
  find_package(SQLite3 ${SQLITE_MIN_VERSION} MODULE REQUIRED)
  dependency_check_root(SQLite3 "${SQLite3_INCLUDE_DIR}")
  add_library(cmangos-sqlite INTERFACE)
  target_include_directories(cmangos-sqlite SYSTEM INTERFACE ${SQLite3_INCLUDE_DIRS})
  target_link_libraries(cmangos-sqlite INTERFACE ${SQLite3_LIBRARIES})
  message(STATUS "SQLite: using ${SQLite3_VERSION} (${SQLite3_LIBRARIES})")
else()
  find_package(Threads REQUIRED)
  FetchContent_Declare(
    sqlite
    URL "https://sqlite.org/2026/sqlite-amalgamation-3550000.zip"
    URL_HASH SHA3_256=d1ae05ff834bde94ce8d795034d3727ea12fae09711b96703539ba580b824214
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
  )
  FetchContent_MakeAvailable(sqlite)                        # it has no CMake files: only downloaded
  add_library(cmangos-sqlite STATIC ${sqlite_SOURCE_DIR}/sqlite3.c)
  target_compile_definitions(cmangos-sqlite PRIVATE SQLITE_OMIT_LOAD_EXTENSION)
  target_include_directories(cmangos-sqlite SYSTEM INTERFACE ${sqlite_SOURCE_DIR})
  target_link_libraries(cmangos-sqlite PRIVATE Threads::Threads $<$<PLATFORM_ID:Linux,FreeBSD>:m>)
  message(STATUS "SQLite: using ${SQLITE_FETCH_VERSION} downloaded")
endif()
