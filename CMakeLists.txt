cmake_minimum_required(VERSION 3.20)

# Default to the bundled SDCC toolchain file
if(NOT CMAKE_TOOLCHAIN_FILE)
  set(CMAKE_TOOLCHAIN_FILE "${CMAKE_CURRENT_LIST_DIR}/cmake/sdcc-ch552.cmake" CACHE FILEPATH "")
endif()

project(4key_MiniKeyboard VERSION 1.1.0 LANGUAGES C)

if(NOT CMAKE_C_COMPILER_ID STREQUAL "SDCC")
  message(FATAL_ERROR "This firmware must be built with SDCC (found: ${CMAKE_C_COMPILER_ID})")
endif()

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# Board selection
set(PRJ_BOARD "minikeyboard.pba001.ali4key.v01" CACHE STRING "Board folder under platforms/CH552")
set(BOARD_DIR "${CMAKE_CURRENT_LIST_DIR}/platforms/CH552/${PRJ_BOARD}")
if(NOT EXISTS "${BOARD_DIR}/bsp.cmake")
  message(FATAL_ERROR "Unknown board '${PRJ_BOARD}': ${BOARD_DIR}/bsp.cmake not found")
endif()

# Firmware (SDCC needs the file with main() first)
add_executable(firmware
  app/main.c
  ${BOARD_DIR}/bsp/bsp.c
  src/system/system.c
  src/buttons/buttons.c
  src/led/led.c
  src/neo/neo.c
  src/usb/USBhandler.c
  src/usb/USBconstant.c
  src/usb/USBHIDKeyboard.c
  third_party/ws2812/ws2812_p34.c
)

set_target_properties(firmware PROPERTIES
  OUTPUT_NAME ${PROJECT_NAME}
  RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)

target_include_directories(firmware PRIVATE
  ${BOARD_DIR}/bsp
  src/system
  src/buttons
  src/led
  src/neo
  src/usb
  third_party/ch5xx
  third_party/ws2812
)

target_compile_options(firmware PRIVATE
  --std-sdcc11
  -Ddouble=float
)

# Board specifics: MCU model, clock, memory layout
include(${BOARD_DIR}/bsp.cmake)

# .hex / .bin outputs with size report, and the flash target
include(cmake/firmware_outputs.cmake)
include(cmake/flash.cmake)
