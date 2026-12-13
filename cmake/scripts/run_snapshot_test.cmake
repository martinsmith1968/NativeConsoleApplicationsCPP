# Driver for one snapshot test. Run with cmake -P by the test AddSnapshotTest
# registers - never included by a CMakeLists, which is why it lives under
# cmake/scripts rather than beside the modules.
#
# Runs APP with ARGS and compares its standard output against the file named by
# SNAPSHOT. ARGS arrives as a single value with | between arguments, because a
# -D value cannot carry a CMake list through to a script.
#
# Both sides are compared with line endings normalised, so a snapshot recorded
# on Windows still matches the same output produced anywhere else, and the file
# can sit in the repository as CRLF like everything else.
#
# To record a new snapshot, or re-record them all after a deliberate change:
#
#     cmake -E env UPDATE_SNAPSHOTS=1 ctest --test-dir build/debug -R snapshot
#
# Review the diff that produces before committing it: a snapshot is only worth
# anything if someone read it once.

if(NOT DEFINED APP OR NOT DEFINED SNAPSHOT)
    message(FATAL_ERROR "APP and SNAPSHOT are both required")
endif()

if(NOT DEFINED EXPECTED_RESULT)
    set(EXPECTED_RESULT 0)
endif()

string(REPLACE "|" ";" arguments "${ARGS}")

execute_process(
        COMMAND "${APP}" ${arguments}
        OUTPUT_VARIABLE actualOutput
        ERROR_VARIABLE  errorOutput
        RESULT_VARIABLE result
)

if(NOT result STREQUAL EXPECTED_RESULT)
    message(FATAL_ERROR
            "${APP} exited with ${result}, expected ${EXPECTED_RESULT}\n"
            "Arguments: ${arguments}\n"
            "Standard error:\n${errorOutput}")
endif()

if(DEFINED ENV{UPDATE_SNAPSHOTS})
    get_filename_component(snapshotDirectory "${SNAPSHOT}" DIRECTORY)
    file(MAKE_DIRECTORY "${snapshotDirectory}")
    file(WRITE "${SNAPSHOT}" "${actualOutput}")
    message(STATUS "Recorded ${SNAPSHOT}")
    return()
endif()

if(NOT EXISTS "${SNAPSHOT}")
    message(FATAL_ERROR
            "No snapshot recorded at ${SNAPSHOT}\n"
            "Record it with: cmake -E env UPDATE_SNAPSHOTS=1 ctest -R snapshot")
endif()

file(READ "${SNAPSHOT}" expectedOutput)

string(REPLACE "\r\n" "\n" actual   "${actualOutput}")
string(REPLACE "\r\n" "\n" expected "${expectedOutput}")

if(NOT actual STREQUAL expected)
    message(FATAL_ERROR
            "Output does not match ${SNAPSHOT}\n"
            "Arguments: ${arguments}\n"
            "--- expected ---\n${expected}--- actual ---\n${actual}--- end ---")
endif()
