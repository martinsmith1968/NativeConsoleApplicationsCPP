# https://github.com/google/googletest/blob/v1.17.0/docs/quickstart-cmake.md
include("${CMAKE_SOURCE_DIR}/cmake/cpp_testing.cmake")

AddTestProject(dnx_utilities_tests "DNX Utilities unit tests"
    LINK dnx_utilities
)
