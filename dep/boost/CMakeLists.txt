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

# Provides cmangos-boost, the only target the rest of the project links for Boost.
#
# By default the sources of a known Boost release are downloaded and only the libraries used by the project are built.
# To use another Boost instead:
#   -DBOOST_ROOT=<path>  (or the environment variable) a Boost installed or built in <path>
#   -DBoost_DIR=<path>   the folder of its BoostConfig.cmake
#   -DSYSTEM_BOOST=ON    the Boost installed on the system
# When it is older than BOOST_MIN_VERSION a warning tells it and the download is used. Any other problem with it is an error.

set(BOOST_MIN_VERSION 1.83.0)                               # Boost.MySQL, as Debian 13 and Ubuntu 24.04 ship it
set(BOOST_FETCH_VERSION 1.93.0)
set(BOOST_FETCH_SHA256 1baff5ff15cf3a36b09711761b2487bab4ad8a32b752419e60ea0c99ee04320f)

# The libraries with something to compile, everything else used by the project is only headers
set(BOOST_COMPILED_LIBRARIES filesystem program_options thread)

if(POSTGRESQL)
  set(BOOST_WITH_MYSQL OFF)
else()
  set(BOOST_WITH_MYSQL ON)
endif()

add_library(cmangos-boost INTERFACE)
target_compile_definitions(cmangos-boost INTERFACE BOOST_ALL_NO_LIB) # no MSVC auto-linking, the targets are linked

# A build folder made before Boost was downloaded has the Boost_DIR that find_package found by itself in its cache: this is
# not a choice of the user, contrary to the one given with -DBoost_DIR
if(Boost_DIR AND NOT BOOST_DIR_CHOSEN)
  get_property(BOOST_DIR_HELP CACHE Boost_DIR PROPERTY HELPSTRING)
  if(BOOST_DIR_HELP MATCHES "directory containing a CMake configuration file")
    unset(Boost_DIR CACHE)
  endif()
endif()

# Where Boost comes from
set(BOOST_USER_ROOT "")
set(BOOST_USER_ORIGIN "")
if(Boost_DIR)
  set(BOOST_USER_ROOT "${Boost_DIR}")
  set(BOOST_USER_ORIGIN "Boost_DIR")
  set(BOOST_DIR_CHOSEN ON CACHE INTERNAL "Boost_DIR was given by the user")
elseif(BOOST_ROOT)
  set(BOOST_USER_ROOT "${BOOST_ROOT}")
  set(BOOST_USER_ORIGIN "BOOST_ROOT")
elseif(Boost_ROOT)
  set(BOOST_USER_ROOT "${Boost_ROOT}")
  set(BOOST_USER_ORIGIN "Boost_ROOT")
elseif(SYSTEM_BOOST)
  set(BOOST_USER_ORIGIN "SYSTEM_BOOST")
elseif(NOT "$ENV{BOOST_ROOT}" STREQUAL "")
  set(BOOST_USER_ROOT "$ENV{BOOST_ROOT}")
  set(BOOST_USER_ORIGIN "environment variable BOOST_ROOT")
endif()

if(BOOST_USER_ORIGIN)
  file(TO_CMAKE_PATH "${BOOST_USER_ROOT}" BOOST_USER_ROOT)

  set(BOOST_SEARCH "")
  if(BOOST_USER_ROOT)
    # the root itself, a "b2 stage" tree, and the lib64-msvc-14.3 folders of the Windows installers. NO_DEFAULT_PATH:
    # the Boost of the system must not be taken silently when the one asked for is not usable
    file(GLOB BOOST_MSVC_FOLDERS LIST_DIRECTORIES TRUE "${BOOST_USER_ROOT}/lib*-msvc-*")
    set(BOOST_SEARCH PATHS "${BOOST_USER_ROOT}" "${BOOST_USER_ROOT}/stage" ${BOOST_MSVC_FOLDERS} NO_DEFAULT_PATH)
  endif()

  find_package(Boost ${BOOST_MIN_VERSION} CONFIG QUIET COMPONENTS ${BOOST_COMPILED_LIBRARIES} ${BOOST_SEARCH})

  # Boost.MySQL needs the Boost.Charconv library from 1.85 on
  if(Boost_FOUND AND BOOST_WITH_MYSQL AND Boost_VERSION VERSION_GREATER_EQUAL 1.85)
    list(APPEND BOOST_COMPILED_LIBRARIES charconv)
    find_package(Boost ${BOOST_MIN_VERSION} CONFIG QUIET COMPONENTS ${BOOST_COMPILED_LIBRARIES} ${BOOST_SEARCH})
  endif()

  if(NOT Boost_FOUND)
    # the version found, from its headers when it has no CMake files
    set(BOOST_OLD_VERSION "")
    if(Boost_CONSIDERED_VERSIONS)
      list(GET Boost_CONSIDERED_VERSIONS 0 BOOST_OLD_VERSION)
    else()
      foreach(folder "${BOOST_USER_ROOT}" "${BOOST_USER_ROOT}/include")
        if(EXISTS "${folder}/boost/version.hpp")
          file(STRINGS "${folder}/boost/version.hpp" BOOST_OLD_VERSION REGEX "#define BOOST_LIB_VERSION ")
          string(REGEX REPLACE ".*\"([0-9_]+)\".*" "\\1" BOOST_OLD_VERSION "${BOOST_OLD_VERSION}")
          string(REPLACE "_" "." BOOST_OLD_VERSION "${BOOST_OLD_VERSION}")
          break()
        endif()
      endforeach()
    endif()

    if(BOOST_OLD_VERSION MATCHES "^[0-9]" AND BOOST_OLD_VERSION VERSION_LESS BOOST_MIN_VERSION)
      unset(Boost_DIR CACHE)
      message(WARNING "Boost: ${BOOST_USER_ORIGIN} gives Boost ${BOOST_OLD_VERSION}, which is too old: "
        "${BOOST_MIN_VERSION} or later is needed. Boost ${BOOST_FETCH_VERSION} is downloaded and used instead.")
      set(BOOST_USER_ORIGIN "")
    endif()
  endif()

  if(NOT Boost_FOUND AND BOOST_USER_ORIGIN)
    if(Boost_CONSIDERED_CONFIGS)
      set(BOOST_REASON "${Boost_CONSIDERED_CONFIGS} (${Boost_CONSIDERED_VERSIONS}) is not usable. ${Boost_NOT_FOUND_MESSAGE}")
    else()
      set(BOOST_REASON "no BoostConfig.cmake there")
    endif()
    unset(Boost_DIR CACHE)                                  # nothing is kept from a failed search
    message(FATAL_ERROR
      "Boost: ${BOOST_USER_ORIGIN} is set, but no usable Boost was found.\n"
      "  Asked for : ${BOOST_USER_ORIGIN} = ${BOOST_USER_ROOT}\n"
      "  Reason    : ${BOOST_REASON}\n"
      "  Needed    : Boost ${BOOST_MIN_VERSION} or later with its CMake files (BoostConfig.cmake) and the libraries "
      "${BOOST_COMPILED_LIBRARIES}. Boost_USE_STATIC_LIBS is ${Boost_USE_STATIC_LIBS}: set it to OFF for a Boost that has "
      "only shared libraries.\n"
      "Unset ${BOOST_USER_ORIGIN} to let the build download Boost ${BOOST_FETCH_VERSION}.")
  endif()

  if(Boost_FOUND)
    target_link_libraries(cmangos-boost INTERFACE Boost::headers)
    if(BOOST_USER_ROOT)
      set(BOOST_SUMMARY "${Boost_VERSION} from ${BOOST_USER_ORIGIN} (${Boost_DIR})")
    else()
      set(BOOST_SUMMARY "${Boost_VERSION} from the system (${Boost_DIR})")
    endif()

    # find_package keeps the folder it found in the cache, where it would pass for the choice of the user at the next run
    # Windows looks for the DLLs beside the program and in PATH only
    get_target_property(BOOST_LIBRARY_TYPE Boost::program_options TYPE)
    if(WIN32 AND BOOST_LIBRARY_TYPE STREQUAL "SHARED_LIBRARY")
      message(WARNING "Boost: ${BOOST_USER_ORIGIN} gives a Boost made of DLLs. The servers will not start without them: "
        "copy the Boost DLLs beside the programs, or unset ${BOOST_USER_ORIGIN} to let the build download "
        "Boost ${BOOST_FETCH_VERSION}, which needs no DLL.")
    endif()

    if(NOT BOOST_USER_ORIGIN STREQUAL "Boost_DIR")
      unset(Boost_DIR CACHE)
    endif()
  endif()
endif()

if(NOT BOOST_USER_ORIGIN)
  message(STATUS "Boost: downloading ${BOOST_FETCH_VERSION}, only at the first configuration. "
    "Set BOOST_ROOT or SYSTEM_BOOST=ON to use yours.")

  # This archive has all the headers in one folder. The one made for CMake has a folder per library: more than 70 to search
  # for each #include, and libraries that nothing uses are built because the headers of another one depend on them.
  FetchContent_Declare(
    Boost
    URL "https://github.com/boostorg/boost/releases/download/boost-${BOOST_FETCH_VERSION}/boost-${BOOST_FETCH_VERSION}-b2-nodocs.tar.xz"
    URL_HASH SHA256=${BOOST_FETCH_SHA256}
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
  )
  FetchContent_MakeAvailable(Boost)
  FetchContent_GetProperties(Boost SOURCE_DIR BOOST_FETCHED_DIR)

  add_library(boost_headers INTERFACE)
  add_library(Boost::headers ALIAS boost_headers)
  target_include_directories(boost_headers SYSTEM INTERFACE "${BOOST_FETCHED_DIR}")

  # atomic and chrono are used by filesystem and thread, charconv by Boost.MySQL
  list(APPEND BOOST_COMPILED_LIBRARIES atomic chrono)
  if(BOOST_WITH_MYSQL)
    list(APPEND BOOST_COMPILED_LIBRARIES charconv)
  endif()

  # Always static: nothing has to be found beside the programs. Boost_USE_STATIC_LIBS is for the Boost of the user.
  set(BUILD_TESTING OFF)
  set(BUILD_SHARED_LIBS OFF)
  set(Boost_USE_STATIC_LIBS ON)

  # Each library is built by its own CMakeLists.txt. The other libraries it names there are only headers: they all stand
  # for the common folder.
  foreach(library ${BOOST_COMPILED_LIBRARIES})
    file(READ "${BOOST_FETCHED_DIR}/libs/${library}/CMakeLists.txt" BOOST_LIBRARY_FILE)
    string(REGEX MATCHALL "Boost::[a-z0-9_]+" BOOST_DEPENDENCIES "${BOOST_LIBRARY_FILE}")
    list(REMOVE_DUPLICATES BOOST_DEPENDENCIES)
    foreach(dependency ${BOOST_DEPENDENCIES})
      string(REPLACE "Boost::" "" dependency "${dependency}")
      if(NOT dependency IN_LIST BOOST_COMPILED_LIBRARIES AND NOT TARGET Boost::${dependency})
        add_library(Boost::${dependency} ALIAS boost_headers)
      endif()
    endforeach()
    add_subdirectory("${BOOST_FETCHED_DIR}/libs/${library}" "${boost_BINARY_DIR}/${library}" SYSTEM)
    set_target_properties(boost_${library} PROPERTIES INTERFACE_INCLUDE_DIRECTORIES "") # not in this archive
  endforeach()

  target_link_libraries(cmangos-boost INTERFACE Boost::headers)
  set(BOOST_SUMMARY "${BOOST_FETCH_VERSION} downloaded (${BOOST_FETCHED_DIR})")
endif()

foreach(library ${BOOST_COMPILED_LIBRARIES})
  target_link_libraries(cmangos-boost INTERFACE Boost::${library})
endforeach()

if(BOOST_WITH_MYSQL)
  target_link_libraries(cmangos-boost INTERFACE OpenSSL::SSL OpenSSL::Crypto)
endif()

if(Boost_USE_STATIC_LIBS)
  set(BOOST_LINK_KIND "static")
else()
  set(BOOST_LINK_KIND "shared")
endif()
message(STATUS "Boost: using ${BOOST_SUMMARY}, ${BOOST_LINK_KIND} libraries: ${BOOST_COMPILED_LIBRARIES}")
