# https://github.com/google/googletest/blob/v1.17.0/docs/quickstart-cmake.md

include("${CMAKE_SOURCE_DIR}/cmake/common.cmake")
include("${CMAKE_SOURCE_DIR}/cmake/cpp_defaults.cmake")

BeginProjectCPP(dnx_utilities_tests 1.0 "DNX Utilities unit tests")

# Test binaries are not shipped, so they go to Output.Tests rather than Output.
# CI verifies that everything in Output is a self-contained application, and the
# test runner is not one of those.
set(EXECUTABLE_OUTPUT_PATH "${CMAKE_SOURCE_DIR}/Output.Tests/${CMAKE_BUILD_TYPE}")

# One source of GoogleTest, pinned to a release tag and hash verified. extern/
# gtest used to download 1.17.0 separately without ever adding it to the build,
# so the GTest::gtest_main target it was meant to provide never existed, while
# this file fetched an unrelated 2019 commit.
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

# CONFIGURE_DEPENDS so adding a test file triggers a reconfigure rather than
# being silently left out of the build.
file(GLOB_RECURSE source_files CONFIGURE_DEPENDS
        ${PROJECT_SOURCE_DIR}/*.cpp
)
ShowFiles("Test" "${source_files}")

add_executable(${PROJECT_NAME} ${source_files})

target_link_libraries(${PROJECT_NAME}
        PRIVATE
        GTest::gtest_main
        dnx_utilities
)

# Registers each TEST() with CTest, so `ctest` reports them individually.
# Deliberately no custom ALL target running the executable: that would make a
# failing test a build failure and would duplicate what ctest already does.
include(GoogleTest)
gtest_discover_tests(${PROJECT_NAME})
