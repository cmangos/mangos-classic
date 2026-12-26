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

# Provides cm::config, cm::content, cm::log, cm::net and cm::paths: https://github.com/cmangos/cm_base, with what it needs (spdlog).
#
# A folder cm_base beside the one of the core is used by itself: clone it there to change it, it is then in the same solution
# or project as the servers. USE_LOCAL_CM_BASE=OFF ignores it. FETCHCONTENT_SOURCE_DIR_CM_BASE gives a folder elsewhere.
# Without either, it is downloaded in the build folder.

# The version of this core: a commit of cm_base, and the checksum of its archive
set(CM_BASE_VERSION 9ec33b826681a698ec429532b3029a30cb64ebca)
set(CM_BASE_SHA256 c9e4868e7475e4e8bb118e6318b48ce5a857e5e1dbb097c68f278509018f3dde)

option(USE_LOCAL_CM_BASE "Use the folder cm_base beside this one, when there is one" ON)

cmake_path(GET CMAKE_SOURCE_DIR PARENT_PATH CM_BASE_FOLDER)
cmake_path(APPEND CM_BASE_FOLDER "cm_base")

if(FETCHCONTENT_SOURCE_DIR_CM_BASE)
  set(CM_BASE_USED "${FETCHCONTENT_SOURCE_DIR_CM_BASE}")
  set(CM_BASE_REASON "FETCHCONTENT_SOURCE_DIR_CM_BASE")
elseif(USE_LOCAL_CM_BASE AND EXISTS "${CM_BASE_FOLDER}/lib/log/CMakeLists.txt")
  set(CM_BASE_USED "${CM_BASE_FOLDER}")
  set(CM_BASE_REASON "found beside the core; USE_LOCAL_CM_BASE=OFF to ignore it")
else()
  set(CM_BASE_USED "")
endif()

set(CM_TESTS OFF CACHE BOOL "Build the tests of cm_base" FORCE)
set(CM_BASE_PARTS config content log net paths CACHE STRING "Parts of cm_base to build" FORCE)
set(CM_BOOST_TARGET cmangos-boost CACHE STRING "The Boost of the core" FORCE)
set(CM_SQLITE_TARGET cmangos-sqlite CACHE STRING "The SQLite of the core" FORCE)
set(CM_ZLIB_TARGET zlib CACHE STRING "The zlib of the core" FORCE)

if(CM_BASE_USED)
  FetchContent_Declare(cm_base SOURCE_DIR "${CM_BASE_USED}")
else()
  FetchContent_Declare(cm_base
    URL "https://github.com/cmangos/cm_base/archive/${CM_BASE_VERSION}.tar.gz"
    URL_HASH SHA256=${CM_BASE_SHA256}
    DOWNLOAD_EXTRACT_TIMESTAMP FALSE)
endif()
FetchContent_MakeAvailable(cm_base)

if(NOT CM_BASE_USED)
  string(SUBSTRING ${CM_BASE_VERSION} 0 7 CM_BASE_SHORT)
  message(STATUS "cm_base: using ${CM_BASE_SHORT} downloaded")
  return()
endif()

# For who works on cm_base: said at the very end of the configuration, where it is seen
set(CM_BASE_COMMIT "not a git folder")
find_package(Git QUIET)
if(GIT_FOUND)
  execute_process(COMMAND "${GIT_EXECUTABLE}" -C "${CM_BASE_USED}" describe --always --dirty=\ with\ local\ changes
    OUTPUT_VARIABLE CM_BASE_DESCRIBED OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)
  if(CM_BASE_DESCRIBED)
    set(CM_BASE_COMMIT "${CM_BASE_DESCRIBED}")
  endif()
endif()
set(CM_BASE_MESSAGE "
  ==================================================================
   cm_base: LOCAL FOLDER, not the version of this core
     folder : ${CM_BASE_USED}
     commit : ${CM_BASE_COMMIT}
     why    : ${CM_BASE_REASON}
  ==================================================================
")
cmake_language(EVAL CODE "cmake_language(DEFER DIRECTORY [[${CMAKE_SOURCE_DIR}]] CALL message [[${CM_BASE_MESSAGE}]])")
