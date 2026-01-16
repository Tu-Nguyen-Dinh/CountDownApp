# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\Countdown_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\Countdown_autogen.dir\\ParseCache.txt"
  "Countdown_autogen"
  )
endif()
