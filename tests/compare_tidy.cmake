# compare_tidy.cmake - Run both tidy and qtidy with the same args, compare output.
#
# Expected variables (passed via -D):
#   TIDY_EXE  - Path to system tidy
#   QTIDY_EXE - Path to built qtidy
#   ARGS      - Semicolon-separated list of arguments
#   INPUT     - Path to input HTML file

if(NOT EXISTS "${INPUT}")
    message(FATAL_ERROR "Input file not found: ${INPUT}")
endif()

# Normalize settings that differ between system tidy and qtidy defaults:
# - tidy-mark: suppress the meta generator tag (embeds version info)
# - char-encoding: system tidy defaults to ascii, QTidyLibClassic to utf8
# - wrap: system tidy defaults to 68, qtidy to TidyLib default (also 68,
#   but QTidyLibClassic leaves it at -1 which is "not set"). Set 0 to
#   disable wrapping so line-length differences don't cause false failures.
list(APPEND ARGS "--tidy-mark" "no" "--char-encoding" "utf8" "--wrap" "0")

# Run system tidy
execute_process(
    COMMAND ${TIDY_EXE} ${ARGS} "${INPUT}"
    OUTPUT_VARIABLE TIDY_OUTPUT
    ERROR_VARIABLE TIDY_STDERR
    RESULT_VARIABLE TIDY_RC
)

# Run qtidy
execute_process(
    COMMAND ${QTIDY_EXE} ${ARGS} "${INPUT}"
    OUTPUT_VARIABLE QTIDY_OUTPUT
    ERROR_VARIABLE QTIDY_STDERR
    RESULT_VARIABLE QTIDY_RC
)

# Compare exit codes
if(NOT TIDY_RC EQUAL QTIDY_RC)
    message(WARNING "Exit code mismatch: tidy=${TIDY_RC} qtidy=${QTIDY_RC}")
    # Don't fail on exit code differences alone - warnings vs errors
    # can differ slightly between versions. Only fail if output differs.
endif()

# Compare outputs
if(NOT TIDY_OUTPUT STREQUAL QTIDY_OUTPUT)
    # Write both outputs to temp files for diff
    string(RANDOM LENGTH 8 TMPID)
    set(TIDY_TMP "${CMAKE_CURRENT_BINARY_DIR}/tidy_${TMPID}.out")
    set(QTIDY_TMP "${CMAKE_CURRENT_BINARY_DIR}/qtidy_${TMPID}.out")
    file(WRITE "${TIDY_TMP}" "${TIDY_OUTPUT}")
    file(WRITE "${QTIDY_TMP}" "${QTIDY_OUTPUT}")

    # Try to show a diff
    find_program(DIFF_EXE diff)
    if(DIFF_EXE)
        execute_process(
            COMMAND ${DIFF_EXE} -u "${TIDY_TMP}" "${QTIDY_TMP}"
            OUTPUT_VARIABLE DIFF_OUTPUT
        )
        message("Diff (tidy vs qtidy):\n${DIFF_OUTPUT}")
    else()
        message("tidy output:\n${TIDY_OUTPUT}")
        message("qtidy output:\n${QTIDY_OUTPUT}")
    endif()

    file(REMOVE "${TIDY_TMP}" "${QTIDY_TMP}")
    message(FATAL_ERROR "Output mismatch between tidy and qtidy")
endif()

message("OK: outputs match (exit codes: tidy=${TIDY_RC} qtidy=${QTIDY_RC})")
