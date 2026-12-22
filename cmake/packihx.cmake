#***********************************************************************************
# Runs "packihx < IN > OUT" portably (packihx only works on stdin/stdout)
#***********************************************************************************
execute_process(
  COMMAND "${PACKIHX}"
  INPUT_FILE  "${IN}"
  OUTPUT_FILE "${OUT}"
  ERROR_VARIABLE _err
  RESULT_VARIABLE _rc
)
if(NOT _rc EQUAL 0)
  message(FATAL_ERROR "packihx failed: ${_err}")
endif()
