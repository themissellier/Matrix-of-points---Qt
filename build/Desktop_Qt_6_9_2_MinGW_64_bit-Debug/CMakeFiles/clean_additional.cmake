# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\MatrixOfPoints_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\MatrixOfPoints_autogen.dir\\ParseCache.txt"
  "MatrixOfPoints_autogen"
  )
endif()
