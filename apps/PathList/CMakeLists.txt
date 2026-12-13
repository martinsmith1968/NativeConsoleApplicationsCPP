include("${CMAKE_SOURCE_DIR}/cmake/cpp_toolchain.cmake")

AddConsoleApp(PathList "Display the defined directories of PATH"
    START_YEAR 2001
    ICON       assets/folder.ico
    LINK       dnx_utilities
)

AddProjectTests()
