# dependency_origin(<NAME> <package>)
#
# The sources of a known version of the library are downloaded and built by default. To use another one instead:
#   -DSYSTEM_<NAME>=ON      the library installed on the system
#   -D<package>_ROOT=<path> (or the environment variable) the library installed in <path>
# Sets <NAME>_PROVIDED to ON when one of them is used.
function(dependency_origin NAME PACKAGE)
  if(SYSTEM_${NAME} OR ${PACKAGE}_ROOT OR NOT "$ENV{${PACKAGE}_ROOT}" STREQUAL "")
    set(${NAME}_PROVIDED ON PARENT_SCOPE)
  else()
    set(${NAME}_PROVIDED OFF PARENT_SCOPE)
    message(STATUS "${PACKAGE}: downloaded, only at the first configuration. "
      "Set ${PACKAGE}_ROOT or SYSTEM_${NAME}=ON to use yours.")
  endif()
endfunction()

# dependency_check_root(<package> <include folder found>)
# find_package goes on with the system when <package>_ROOT has nothing usable: this must not pass unseen
function(dependency_check_root PACKAGE INCLUDE_DIR)
  if(${PACKAGE}_ROOT)
    set(ROOT "${${PACKAGE}_ROOT}")
  elseif(NOT "$ENV{${PACKAGE}_ROOT}" STREQUAL "")
    set(ROOT "$ENV{${PACKAGE}_ROOT}")
  else()
    return()
  endif()
  file(REAL_PATH "${ROOT}" ROOT)
  file(REAL_PATH "${INCLUDE_DIR}" FOUND)
  cmake_path(IS_PREFIX ROOT "${FOUND}" NORMALIZE INSIDE)
  if(NOT INSIDE)
    message(FATAL_ERROR "${PACKAGE}: ${PACKAGE}_ROOT is ${ROOT}, but no usable ${PACKAGE} was found there.\n"
      "Unset ${PACKAGE}_ROOT to let the build download it.")
  endif()
endfunction()
