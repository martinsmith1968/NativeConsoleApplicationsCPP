# One source of GoogleTest for every test target in the repository.
#
# FetchContent_MakeAvailable adds googletest's own CMakeLists as a
# subdirectory, so calling it a second time would define gtest's targets twice
# and configuration would fail. Every test directory calls this macro instead
# of fetching for itself, and it does nothing once the targets exist - so test
# directories can be added in any order and any number.
macro(FetchGoogleTest)
    if(NOT TARGET GTest::gtest_main)
        include(FetchContent)

        # Pinned to a release tag with its hash verified, so a build is not at
        # the mercy of a moving branch.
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

# Where a test executable goes.
#
# Test binaries are not shipped, so they go to Output.Tests rather than Output.
# CI verifies that everything in Output is a self-contained application, and a
# test runner is not one of those.
macro(SetTestOutputPath)
    set(EXECUTABLE_OUTPUT_PATH "${CMAKE_SOURCE_DIR}/Output.Tests/${CMAKE_BUILD_TYPE}")
endmacro()
