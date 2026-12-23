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

# Provides zlib, the target the rest of the project links

set(ZLIB_FETCH_VERSION 1.4)

dependency_origin(ZLIB ZLIB)

if(ZLIB_PROVIDED)
  unset(ZLIB_INCLUDE_DIR CACHE)
  unset(ZLIB_LIBRARY_RELEASE CACHE)
  unset(ZLIB_LIBRARY_DEBUG CACHE)
  find_package(ZLIB 1.2.11 MODULE REQUIRED)
  dependency_check_root(ZLIB "${ZLIB_INCLUDE_DIR}")
  add_library(zlib INTERFACE)
  target_link_libraries(zlib INTERFACE ZLIB::ZLIB)
  message(STATUS "zlib: using ${ZLIB_VERSION} (${ZLIB_LIBRARIES})")
else()
  FetchContent_Declare(
    zlib
    URL "https://github.com/madler/zlib/releases/download/v${ZLIB_FETCH_VERSION}/zlib-${ZLIB_FETCH_VERSION}.tar.xz"
    URL_HASH SHA256=4f11c512053d7bab8d9e9b89bde3575add3e4c50a383b42ef6cb837035fc5a7c
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
  )
  set(ZLIB_BUILD_SHARED  OFF)
  set(ZLIB_BUILD_STATIC  ON)
  set(ZLIB_BUILD_TESTING OFF)
  set(ZLIB_INSTALL       OFF)
  FetchContent_MakeAvailable(zlib)
  # zlib's static target is "zlibstatic"
  add_library(zlib ALIAS zlibstatic)
  message(STATUS "zlib: using ${ZLIB_FETCH_VERSION} downloaded")
endif()
