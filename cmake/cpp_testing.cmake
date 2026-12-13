# DIRECTORY, not GLOBAL - see the note at the top of cmake/cpp_toolchain.cmake,
# which this file carries on from.
include_guard(DIRECTORY)

include("${CMAKE_SOURCE_DIR}/cmake/cpp_toolchain.cmake")

########################################################################################################################
## GoogleTest
##
## One source of it for every test target in the repository, pinned to a release
## tag with its hash verified, so a build is not at the mercy of a moving branch.
########################################################################################################################

# FetchContent_MakeAvailable adds googletest's own CMakeLists as a
# subdirectory, so calling it a second time would define gtest's targets twice
# and configuration would fail. Every test directory calls this macro instead
# of fetching for itself, and it does nothing once the targets exist - so test
# directories can be added in any order and any number.
macro(FetchGoogleTest)
    if(NOT TARGET GTest::gtest_main)
        include(FetchContent)

        FetchContent_Declare(
                googletest
                URL      https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
                URL_HASH SHA256=40d4ec942217dcc84a9ebe2a68584ada7d4a33a8ee958755763278ea1c5e18ff
                DOWNLOAD_EXTRACT_TIMESTAMP TRUE
        )

        # For Windows: prevent overriding the parent project's compiler/linker settings
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

        FetchContent_MakeAvailable(googletest)
    endif()
endmacro()

########################################################################################################################
## Snapshot tests: an application's own output, recorded and then held to.
##
## A unit test says what one class does; a snapshot test says what the user sees
## when they type the command. Both are needed here, because most of what these
## apps do is produce exactly this text.
########################################################################################################################

# Registers one case: runs <target> with the given arguments and compares its
# standard output against tests/snapshots/<name>.txt beside the caller.
#
# The arguments are joined with | into a single -D value, since a -D cannot
# carry a CMake list; a snapshot case must therefore not need an argument
# containing a |.
#
# The test runs the built executable, so the target has to be built first -
# `ctest` on its own does not build. Build, then test.
function(AddSnapshotTest target name)
    set(snapshotFile "${CMAKE_CURRENT_SOURCE_DIR}/snapshots/${name}.txt")

    string(REPLACE ";" "|" encodedArguments "${ARGN}")

    add_test(
            NAME "${target}.snapshot.${name}"
            COMMAND "${CMAKE_COMMAND}"
                "-DAPP=$<TARGET_FILE:${target}>"
                "-DARGS=${encodedArguments}"
                "-DSNAPSHOT=${snapshotFile}"
                -P "${CMAKE_SOURCE_DIR}/cmake/scripts/run_snapshot_test.cmake"
    )
endfunction()
