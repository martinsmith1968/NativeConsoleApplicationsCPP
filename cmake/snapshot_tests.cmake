# Snapshot tests: an application's own output, recorded and then held to.
#
# A unit test says what one class does; a snapshot test says what the user sees
# when they type the command. Both are needed here, because most of what these
# apps do is produce exactly this text.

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
                -P "${CMAKE_SOURCE_DIR}/cmake/run_snapshot_test.cmake"
    )
endfunction()
