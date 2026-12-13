# https://github.com/google/googletest/blob/v1.17.0/docs/quickstart-cmake.md

include("${CMAKE_SOURCE_DIR}/cmake/common.cmake")
include("${CMAKE_SOURCE_DIR}/cmake/cpp_defaults.cmake")
include("${CMAKE_SOURCE_DIR}/cmake/googletest.cmake")

BeginProjectCPP(dnx_utilities_tests "DNX Utilities unit tests")

SetTestOutputPath()
FetchGoogleTest()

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
