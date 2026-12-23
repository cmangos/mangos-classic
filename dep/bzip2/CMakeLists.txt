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

# Provides cmangos-bzip2, used by the extractors to read the archives of the client

set(BZIP2_FETCH_VERSION 1.0.8)

dependency_origin(BZIP2 BZip2)

if(BZIP2_PROVIDED)
  unset(BZIP2_INCLUDE_DIR CACHE)
  unset(BZIP2_LIBRARY_RELEASE CACHE)
  unset(BZIP2_LIBRARY_DEBUG CACHE)
  find_package(BZip2 MODULE REQUIRED)
  dependency_check_root(BZip2 "${BZIP2_INCLUDE_DIR}")
  add_library(cmangos-bzip2 INTERFACE)
  target_link_libraries(cmangos-bzip2 INTERFACE BZip2::BZip2)
  message(STATUS "bzip2: using ${BZIP2_VERSION_STRING} (${BZIP2_LIBRARIES})")
else()
  FetchContent_Declare(
    bzip2
    URL "https://sourceware.org/pub/bzip2/bzip2-${BZIP2_FETCH_VERSION}.tar.gz"
    URL_HASH SHA256=ab5a03176ee106d3f0fa90e381da478ddae405918153cca248e682cd0c4a2269
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
  )
  FetchContent_MakeAvailable(bzip2)                         # it has no CMake files: only downloaded
  add_library(cmangos-bzip2 STATIC
    ${bzip2_SOURCE_DIR}/blocksort.c
    ${bzip2_SOURCE_DIR}/bzlib.c
    ${bzip2_SOURCE_DIR}/compress.c
    ${bzip2_SOURCE_DIR}/crctable.c
    ${bzip2_SOURCE_DIR}/decompress.c
    ${bzip2_SOURCE_DIR}/huffman.c
    ${bzip2_SOURCE_DIR}/randtable.c
  )
  target_include_directories(cmangos-bzip2 SYSTEM INTERFACE ${bzip2_SOURCE_DIR})
  message(STATUS "bzip2: using ${BZIP2_FETCH_VERSION} downloaded")
endif()
