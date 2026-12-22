#***********************************************************************************
# Prints flash/XRAM usage from the SDCC .mem report and fails if a limit is exceeded
#***********************************************************************************
if(NOT EXISTS "${MEM}")
  message(STATUS "No memory report found at ${MEM}")
  return()
endif()
file(READ "${MEM}" _mem)

string(REGEX MATCH "ROM/EPROM/FLASH[ \t]+0x[0-9A-Fa-f]+[ \t]+0x[0-9A-Fa-f]+[ \t]+([0-9]+)" _m "${_mem}")
set(_code "${CMAKE_MATCH_1}")
string(REGEX MATCH "EXTERNAL RAM[ \t]+0x[0-9A-Fa-f]+[ \t]+0x[0-9A-Fa-f]+[ \t]+([0-9]+)" _m "${_mem}")
set(_xram "${CMAKE_MATCH_1}")
if(_xram STREQUAL "")
  set(_xram 0)
endif()

message(STATUS "Flash: ${_code} / ${CODE_LIMIT} bytes, XRAM: ${_xram} / ${XRAM_LIMIT} bytes (plus USB buffers)")
if(_code GREATER CODE_LIMIT)
  message(FATAL_ERROR "Firmware does not fit into flash (bootloader starts at ${CODE_LIMIT})")
endif()
if(_xram GREATER XRAM_LIMIT)
  message(FATAL_ERROR "XRAM overflow")
endif()
