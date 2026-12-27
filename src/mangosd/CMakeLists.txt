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

set(EXECUTABLE_NAME ${CMANGOS_BINARY_SERVER_NAME})

set(EXECUTABLE_SRCS
    CliRunnable.cpp
    CliRunnable.h
    MaNGOSsoap.cpp
    MaNGOSsoap.h
    Main.cpp
    Master.cpp
    Master.h
    RASocket.cpp
    RASocket.h
    WorldRunnable.cpp
    WorldRunnable.h
    soapC.cpp
    soapH.h
    soapServer.cpp
    soapStub.h
   )

if(WIN32)
  # add resource file to windows build
  set(EXECUTABLE_SRCS ${EXECUTABLE_SRCS} mangosd.rc)
  if(MSVC)
    set(EXECUTABLE_SRCS
      ${EXECUTABLE_SRCS}
      ${CMAKE_SOURCE_DIR}/src/shared/Platform/WheatyExceptionReport.cpp
      ${CMAKE_SOURCE_DIR}/src/shared/Platform/WheatyExceptionReport.h
     )
  endif()
endif()

add_executable(${EXECUTABLE_NAME}
  ${EXECUTABLE_SRCS}
)

target_link_libraries(${EXECUTABLE_NAME}
  shared
  game
  gsoap
  cmangos-compile-option-interface
)

if(WIN32)
  target_link_libraries(${EXECUTABLE_NAME}
    winmm
  )
  if(MSVC)
    target_link_libraries(${EXECUTABLE_NAME}
      dbghelp
    )
  endif()
  if(MINGW)
    target_link_libraries(${EXECUTABLE_NAME}
      wsock32
      ws2_32
    )
  endif()

  # Define OutDir to source/bin/(platform)_(configuaration) folder.
  set_target_properties(${EXECUTABLE_NAME} PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${DEV_BIN_DIR}")
  set_target_properties(${EXECUTABLE_NAME} PROPERTIES VS_DEBUGGER_WORKING_DIRECTORY "${DEV_BIN_DIR}")
  set_target_properties(${EXECUTABLE_NAME} PROPERTIES PROJECT_LABEL "WorldServer")

  add_custom_command(TARGET ${EXECUTABLE_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/src/game/Anticheat/module/warden_modules/ $<TARGET_FILE_DIR:${EXECUTABLE_NAME}>/warden_modules)
endif()

set(EXECUTABLE_LINK_FLAGS "")

if(UNIX)
  if (APPLE)
    set(EXECUTABLE_LINK_FLAGS "-pthread -framework Carbon")
  else()
    set(EXECUTABLE_LINK_FLAGS "-pthread -rdynamic")
  endif()
endif()

set_target_properties(${EXECUTABLE_NAME} PROPERTIES LINK_FLAGS
  "${EXECUTABLE_LINK_FLAGS}"
)

if (NOT WIN32)
  install(FILES run-mangosd DESTINATION ${BIN_DIR})
endif()
install(TARGETS ${EXECUTABLE_NAME} DESTINATION ${BIN_DIR})
# The settings of a new server, and their explanations: inside the program
configure_file(${CMAKE_CURRENT_SOURCE_DIR}/mangosd.conf.dist.in ${CMAKE_CURRENT_BINARY_DIR}/mangosd.conf.dist)
cm_embed_text(${EXECUTABLE_NAME} ConfigDocumentation "${CMAKE_CURRENT_BINARY_DIR}/mangosd.conf.dist")
install_conf_dist(${EXECUTABLE_NAME} mangosd "${CMAKE_CURRENT_BINARY_DIR}/mangosd.conf.dist")

# Those of the modules: the same
cm_embed_text(${EXECUTABLE_NAME} AnticheatDocumentation "${CMAKE_SOURCE_DIR}/src/game/Anticheat/module/anticheat.conf.dist.in")
install_conf_dist(${EXECUTABLE_NAME} anticheat "${CMAKE_SOURCE_DIR}/src/game/Anticheat/module/anticheat.conf.dist.in")
if (BUILD_AHBOT)
  add_definitions(-DBUILD_AHBOT)
  cm_embed_text(${EXECUTABLE_NAME} AhBotDocumentation "${CMAKE_SOURCE_DIR}/src/game/AuctionHouseBot/ahbot.conf.dist.in")
  install_conf_dist(${EXECUTABLE_NAME} ahbot "${CMAKE_SOURCE_DIR}/src/game/AuctionHouseBot/ahbot.conf.dist.in")
elseif (BUILD_PLAYERBOTS)
  # Without BUILD_AHBOT, the playerbots module provides its own AhBot
  cm_embed_text(${EXECUTABLE_NAME} AhBotDocumentation "${playerbots_SOURCE_DIR}/ahbot/ahbot.conf.dist.in")
  install_conf_dist(${EXECUTABLE_NAME} ahbot "${playerbots_SOURCE_DIR}/ahbot/ahbot.conf.dist.in")
endif()
if (BUILD_PLAYERBOTS)
  add_definitions(-DENABLE_PLAYERBOTS)
  cm_embed_text(${EXECUTABLE_NAME} PlayerbotDocumentation "${playerbots_SOURCE_DIR}/playerbot/aiplayerbot.conf.dist.in")
  install_conf_dist(${EXECUTABLE_NAME} aiplayerbot "${playerbots_SOURCE_DIR}/playerbot/aiplayerbot.conf.dist.in")
endif()

if(MSVC)
  install(FILES $<TARGET_PDB_FILE:${EXECUTABLE_NAME}> DESTINATION ${BIN_DIR} CONFIGURATIONS Debug)
endif()

install(DIRECTORY ${CMAKE_SOURCE_DIR}/src/game/Anticheat/module/warden_modules DESTINATION ${BIN_DIR})
