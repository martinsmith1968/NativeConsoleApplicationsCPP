include("${CMAKE_SOURCE_DIR}/cmake/cpp_toolchain.cmake")

AddStaticLibrary(dnx_utilities "DNX Utilities"
    START_YEAR 2011
)

AddProjectTests()
