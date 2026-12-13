include("${CMAKE_SOURCE_DIR}/cmake/cpp_toolchain.cmake")

AddConsoleApp(BannerText "Display a Text Banner in the console"
    START_YEAR 2018
    LINK       dnx_utilities
)

AddProjectTests()
