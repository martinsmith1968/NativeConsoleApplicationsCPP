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
#   AddSnapshotTest(PathList documented-default
#       ENV  "PATHLIST_TEST_PATH=C:\\Dir1|C:\\Dir2|C:\\Dir1"
#       EXIT 1
#       PATHLIST_TEST_PATH --no-header --no-existance-check
#   )
#
# ENV sets one environment variable, NAME=VALUE, for that run alone - the only
# way to hold an app that reads one to a fixed output. EXIT is the exit code the
# run is expected to end on, for an app that reports what it found that way;
# anything else fails the test, so a case cannot pass by crashing.
#
# A semicolon travels as | on both ARGS and ENV, since a -D cannot carry a
# CMake list: the runner turns each one back before it is used. So no snapshot
# case can need an argument or an environment value containing a |.
#
# Both are also wrapped in [ ] for the trip. A -D value that ends in a space
# does not arrive with it - GUIDGen's -d ", " reached the runner as "," and
# that case had been failing ever since it was recorded - and a bracket on each
# end means no value ever ends in one.
#
# The test runs the built executable, so the target has to be built first -
# `ctest` on its own does not build. Build, then test.
function(AddSnapshotTest target name)
    set(snapshotFile "${CMAKE_CURRENT_SOURCE_DIR}/snapshots/${name}.txt")

    set(environment "")
    set(expectedResult 0)
    set(arguments "")

    # ENV and EXIT are picked out by hand rather than with
    # cmake_parse_arguments, which strips a trailing space from the arguments it
    # hands back: GUIDGen's -d ", " is a delimiter whose space is the whole
    # point of the case, and that case started failing the moment it went
    # through there.
    set(pendingKeyword "")
    foreach(argument IN LISTS ARGN)
        if(pendingKeyword STREQUAL "ENV")
            set(environment "${argument}")
            set(pendingKeyword "")
        elseif(pendingKeyword STREQUAL "EXIT")
            set(expectedResult "${argument}")
            set(pendingKeyword "")
        elseif(argument STREQUAL "ENV" OR argument STREQUAL "EXIT")
            set(pendingKeyword "${argument}")
        else()
            list(APPEND arguments "${argument}")
        endif()
    endforeach()

    if(NOT pendingKeyword STREQUAL "")
        message(FATAL_ERROR "${target} snapshot ${name}: ${pendingKeyword} with no value after it")
    endif()

    string(REPLACE ";" "|" encodedArguments "${arguments}")

    add_test(
            NAME "${target}.snapshot.${name}"
            COMMAND "${CMAKE_COMMAND}"
                "-DAPP=$<TARGET_FILE:${target}>"
                "-DARGS=[${encodedArguments}]"
                "-DENVIRONMENT=[${environment}]"
                "-DEXPECTED_RESULT=${expectedResult}"
                "-DSNAPSHOT=${snapshotFile}"
                -P "${CMAKE_SOURCE_DIR}/cmake/scripts/run_snapshot_test.cmake"
    )
endfunction()

########################################################################################################################
## Test projects
########################################################################################################################

# A GoogleTest executable, built to Output.Tests and registered with CTest test
# by test.
#
#   AddTestProject(BannerText_tests "BannerText unit tests"
#       INCLUDE ".."
#       LINK    dnx_utilities
#   )
#
# INCLUDE is relative to the tests directory, which is how a test reaches the
# headers of the app it is testing. No generated AppDetails.h here: a test
# runner carries no version resource and is not shipped.
macro(AddTestProject projectName description)
    cmake_parse_arguments(test "" "" "INCLUDE;LINK" ${ARGN})

    BeginProject(${projectName} "${description}")

    SetTestOutputPath()
    FetchGoogleTest()

    # CONFIGURE_DEPENDS so adding a test file triggers a reconfigure rather than
    # being silently left out of the build.
    file(GLOB_RECURSE source_files CONFIGURE_DEPENDS
            ${PROJECT_SOURCE_DIR}/*.cpp
    )
    ShowFiles("Test" "${source_files}")

    add_executable(${PROJECT_NAME} ${source_files})

    foreach(includeDirectory IN LISTS test_INCLUDE)
        target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/${includeDirectory}")
    endforeach()

    target_link_libraries(${PROJECT_NAME}
            PRIVATE
            GTest::gtest_main
            ${test_LINK}
    )

    # Registers each TEST() with CTest, so `ctest` reports them individually.
    # Deliberately no custom ALL target running the executable: that would make
    # a failing test a build failure and would duplicate what ctest already does.
    include(GoogleTest)
    gtest_discover_tests(${PROJECT_NAME})
endmacro()
