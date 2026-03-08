# Run this with CMake in "script mode" (-P flag) at build time

# find Git and if available set GIT_HASH variable
find_package(Git QUIET)
if(GIT_FOUND)
  execute_process(
    COMMAND git log -1 --pretty=format:%h
    OUTPUT_VARIABLE GIT_HASH
    OUTPUT_STRIP_TRAILING_WHITESPACE
    ERROR_QUIET)
endif()

if(GIT_HASH STREQUAL "")
  set(GIT_HASH "unknown")
  message(WARNING "Failed to determine git commit hash")
else()
  message(STATUS "Git hash is ${GIT_HASH}")
endif()

# generate file version.h based on version.h.in
configure_file( ${IN_FILE} ${OUT_FILE} @ONLY )