execute_process(
    COMMAND "${PROGRAM}"
    INPUT_FILE "${INPUT_FILE}"
    OUTPUT_VARIABLE output
    ERROR_VARIABLE error
    RESULT_VARIABLE result
)
if(NOT result EQUAL 0)
    message(FATAL_ERROR "CLI exited with ${result}: ${error}")
endif()

foreach(expected
    "Service repair added successfully."
    "The sub service engine added to service repair"
    "Agency central added successfully."
    "Service repair added to agency central successfully."
    "list of agencies :"
    "central services :"
    "engine0"
    "customer name : alice"
)
    string(FIND "${output}" "${expected}" position)
    if(position EQUAL -1)
        message(FATAL_ERROR "Missing output '${expected}'. Actual output:\n${output}")
    endif()
endforeach()
