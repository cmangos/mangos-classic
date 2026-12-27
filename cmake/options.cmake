option(DEBUG                                "Include additional debug-code in core"     OFF)
option(WARNINGS                             "Show all warnings during compile"          OFF)
# Asked for until SQLite was in every server
if(SQLITE)
  message(STATUS "-DSQLITE=ON is not needed: the servers have MySQL and SQLite, the DatabaseInfo settings tell which one to use")
endif()
option(POSTGRESQL                           "Use PostgreSQL"                            OFF)
option(PCH                                  "Use precompiled headers"                   ON)
option(BUILD_GAME_SERVER                    "Build game server"                         ON)
option(BUILD_LOGIN_SERVER                   "Build login server"                        ON)
option(BUILD_EXTRACTORS                     "Build map/dbc/vmap/mmap extractors"        OFF)
option(BUILD_SCRIPTDEV                      "Build ScriptDev. (OFF Speedup build)"      ON)
option(BUILD_PLAYERBOTS                     "Build Playerbots mod"                      OFF)
option(BUILD_AHBOT                          "Build Auction House Bot mod"               OFF)
option(BUILD_METRICS                        "Build Metrics, generate data for Grafana"  OFF)
option(BUILD_RECASTDEMOMOD                  "Build map/vmap/mmap viewer"                OFF)
option(BUILD_GIT_ID                         "Build git_id"                              OFF)
option(BUILD_DOCS                           "Build documentation with doxygen"          OFF)
option(CMAKE_INTERPROCEDURAL_OPTIMIZATION   "Enable link-time optimizations"            OFF)
option(Boost_USE_STATIC_LIBS                "Link your own Boost statically"            ON)
option(SYSTEM_BOOST                         "Use the Boost installed on the system"     OFF)
option(SYSTEM_ZLIB                          "Use the zlib installed on the system"      OFF)
option(SYSTEM_BZIP2                         "Use the bzip2 installed on the system"     OFF)
option(SYSTEM_SQLITE                        "Use the SQLite installed on the system"    OFF)
set(DEV_BINARY_DIR ${CMAKE_BINARY_DIR} CACHE STRING "Executable directory on Windows")

# TODO: options that should be checked/created:
#option(CLI                  "With CLI"                              ON)
#option(RA                   "With Remote Access"                    OFF)
#option(SQL                  "Copy SQL files"                        OFF)
#option(TOOLS                "Build tools"                           OFF)

message("")
message(STATUS
  "This script builds the MaNGOS server.
  Options that can be used in order to configure the process:
    CMAKE_INSTALL_PREFIX    Path where the server should be installed to
    PCH                     Use precompiled headers
    DEBUG                   Include additional debug-code in core
    WARNINGS                Show all warnings during compile
    POSTGRESQL              Use PostgreSQL instead of MySQL and SQLite, which are both in the servers
    BUILD_GAME_SERVER       Build game server (core server)
    BUILD_LOGIN_SERVER      Build login server (auth server)
    BUILD_EXTRACTORS        Build map/dbc/vmap/mmap extractor
    BUILD_PLAYERBOTS        Build Playerbots mod
    BUILD_AHBOT             Build Auction House Bot mod
    BUILD_METRICS           Build Metrics, generate data for Grafana
    BUILD_RECASTDEMOMOD     Build map/vmap/mmap viewer
    BUILD_GIT_ID            Build git_id
    BUILD_DOCS              Build documentation with doxygen
    CMAKE_INTERPROCEDURAL_OPTIMIZATION Enable link-time optimizations
    Boost_USE_STATIC_LIBS   Link your own Boost statically (set it to OFF on systems
                                that provide only shared Boost libraries). The
                                downloaded Boost is always static
    BOOST_ROOT              Folder of the Boost to use. Boost is downloaded when neither
                                BOOST_ROOT nor SYSTEM_BOOST is set
    SYSTEM_BOOST            Use the Boost installed on the system
    ZLIB_ROOT, BZip2_ROOT, SQLite3_ROOT
                            Folder of the zlib, bzip2 or SQLite to use. They are downloaded
                                when neither this nor SYSTEM_<name> is set
    SYSTEM_ZLIB, SYSTEM_BZIP2, SYSTEM_SQLITE
                            Use the one installed on the system
    USE_LOCAL_CM_BASE       Use the folder cm_base beside this one, when there is one, to
                                change it with the servers (default: ON)
    BUILD_SCRIPTDEV         Build scriptdev. (Disable it to speedup build
                                in dev mode by not including scripts)

    DEV_BINARY_DIR          Target directory for executables on Windows only


  To set an option simply type -D<OPTION>=<VALUE> after 'cmake <srcs>'.
  Also, you can specify the generator with -G. see 'cmake --help' for more details
  For example:
    Build server
    cmake -DCMAKE_INSTALL_PREFIX=../opt/cmangos ..

    Build full server with extractor
    cmake -DCMAKE_INSTALL_PREFIX=../opt/cmangos -DBUILD_EXTRACTORS=ON ..

    Build only server without scripts and extractors and in debug mode
    cmake -DCMAKE_INSTALL_PREFIX=../opt/cmangos -DDEBUG=ON -DBUILD_ALL_SCRIPTS=OFF ..

    Build only login server
    cmake -DCMAKE_INSTALL_PREFIX=../opt/cmangos -DBUILD_GAME_SERVER=OFF .."
)
message("")
