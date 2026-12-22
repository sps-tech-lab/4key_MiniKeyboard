#***********************************************************************************
# ihx -> .hex / .bin, size report
#***********************************************************************************

set(FW_IHX "$<TARGET_FILE:firmware>")
set(FW_DIR "${CMAKE_BINARY_DIR}")
set(FW_HEX "${FW_DIR}/${PROJECT_NAME}.hex")
set(FW_BIN "${FW_DIR}/${PROJECT_NAME}.bin")

add_custom_command(TARGET firmware POST_BUILD
  COMMAND "${CMAKE_COMMAND}"
          -DPACKIHX=${SDCC_PACKIHX} -DIN=${FW_IHX} -DOUT=${FW_HEX}
          -P "${CMAKE_CURRENT_LIST_DIR}/packihx.cmake"
  COMMAND "${SDCC_MAKEBIN}" -p "${FW_IHX}" "${FW_BIN}"
  COMMAND "${CMAKE_COMMAND}"
          -DMEM=${FW_DIR}/${PROJECT_NAME}.mem
          -DCODE_LIMIT=${CH55X_CODE_SIZE} -DXRAM_LIMIT=${CH55X_XRAM_SIZE}
          -P "${CMAKE_CURRENT_LIST_DIR}/size.cmake"
  BYPRODUCTS "${FW_HEX}" "${FW_BIN}"
  COMMENT "Generating ${PROJECT_NAME}.hex and ${PROJECT_NAME}.bin"
  VERBATIM
)
