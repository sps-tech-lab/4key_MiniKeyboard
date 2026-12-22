#***********************************************************************************
# Flashing (put the keyboard into bootloader mode first, see README)
#   cmake --build build --target flash
#***********************************************************************************

set(FLASH_TOOL "ch55xtool" CACHE STRING "Flash tool: ch55xtool or wchisp")
set_property(CACHE FLASH_TOOL PROPERTY STRINGS ch55xtool wchisp)

if(FLASH_TOOL STREQUAL "ch55xtool")
  find_program(CH55XTOOL_EXECUTABLE ch55xtool)
  if(CH55XTOOL_EXECUTABLE)
    set(_flash_cmd "${CH55XTOOL_EXECUTABLE}" -f "${FW_BIN}" -r)
  else()
    find_package(Python3 COMPONENTS Interpreter)
    if(Python3_FOUND)
      set(_flash_cmd "${Python3_EXECUTABLE}" -m ch55xtool -f "${FW_BIN}" -r)
    endif()
  endif()
elseif(FLASH_TOOL STREQUAL "wchisp")
  find_program(WCHISP_EXECUTABLE wchisp)
  if(WCHISP_EXECUTABLE)
    set(_flash_cmd "${WCHISP_EXECUTABLE}" flash "${FW_HEX}")
  endif()
else()
  message(FATAL_ERROR "Unknown FLASH_TOOL '${FLASH_TOOL}'")
endif()

if(_flash_cmd)
  add_custom_target(flash
    COMMAND ${_flash_cmd}
    DEPENDS firmware
    COMMENT "Flashing ${PROJECT_NAME} with ${FLASH_TOOL}"
    USES_TERMINAL
    VERBATIM
  )
else()
  add_custom_target(flash
    COMMAND "${CMAKE_COMMAND}" -E echo "Flash tool '${FLASH_TOOL}' not found, see README"
    COMMAND "${CMAKE_COMMAND}" -E false
    VERBATIM
  )
endif()
