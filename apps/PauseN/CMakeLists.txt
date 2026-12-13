include("${CMAKE_SOURCE_DIR}/cmake/cpp_toolchain.cmake")

AddConsoleApp(PauseN "Pause console output for a keypress, or a timeout"
    START_YEAR 2011
    ICON       assets/pause-icon-29583-Windows.ico
    LINK       dnx_utilities
)

AddProjectTests()
