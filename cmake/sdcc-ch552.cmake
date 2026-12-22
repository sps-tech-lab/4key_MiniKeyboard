#***********************************************************************************
# CMake toolchain file: SDCC for WCH CH552 (MCS-51 core)
#
# Usage:  cmake -B build -G Ninja --toolchain cmake/sdcc-ch552.cmake
# (CMakeLists.txt selects this file automatically when no toolchain is given.)
# Set SDCC_ROOT if sdcc is not on PATH, e.g. -DSDCC_ROOT="C:/Program Files/SDCC".
#***********************************************************************************
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR mcs51)

set(SDCC_ROOT "" CACHE PATH "SDCC installation directory (optional if sdcc is on PATH)")
set(_sdcc_hints "")
if(SDCC_ROOT)
  list(APPEND _sdcc_hints "${SDCC_ROOT}/bin" "${SDCC_ROOT}")
endif()
if(CMAKE_HOST_WIN32)
  list(APPEND _sdcc_hints "C:/Program Files/SDCC/bin" "C:/Program Files (x86)/SDCC/bin")
endif()

find_program(SDCC_EXECUTABLE     sdcc     HINTS ${_sdcc_hints} REQUIRED)
find_program(SDCC_PACKIHX        packihx  HINTS ${_sdcc_hints} REQUIRED)
find_program(SDCC_MAKEBIN        makebin  HINTS ${_sdcc_hints} REQUIRED)
find_program(SDCC_SDAR NAMES sdar sdcclib HINTS ${_sdcc_hints})

set(CMAKE_C_COMPILER "${SDCC_EXECUTABLE}")
if(SDCC_SDAR)
  set(CMAKE_AR "${SDCC_SDAR}" CACHE FILEPATH "SDCC archiver" FORCE)
endif()

# Core flags shared by compile and link steps
set(CMAKE_C_FLAGS_INIT "-mmcs51 --model-large")
set(CMAKE_EXE_LINKER_FLAGS_INIT "-mmcs51 --model-large")

# SDCC optimizes by default; keep the build types from adding foreign flags
set(CMAKE_C_FLAGS_DEBUG_INIT "--debug")
set(CMAKE_C_FLAGS_RELEASE_INIT "")
set(CMAKE_C_FLAGS_MINSIZEREL_INIT "--opt-code-size")
set(CMAKE_C_FLAGS_RELWITHDEBINFO_INIT "--debug")

set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
