cmake_minimum_required(VERSION 4.0.2)
project(NativeConsoleApps)

# Style Guides:
# - https://cmake.org/cmake/help/book/mastering-cmake/chapter/Writing%20CMakeLists%20Files.html
# - https://docs.zephyrproject.org/latest/contribute/style/cmake.html
# - https://community.kde.org/Policies/CMake_Coding_Style

include("${CMAKE_SOURCE_DIR}/cmake/cpp_project.cmake")

ShowEnvironmentBanner()

# The company every project here belongs to, stated once rather than in each of
# them. A project can still override it with COMPANY.
SetDefaultCompanyName("Martin Smith")

# version.properties is the single place a version number is written here, for both
# this build and the CI pipeline. Read before any add_subdirectory, so every
# project below inherits what it needs to resolve its own version.
ReadVersionEnv()

# Provides enable_testing() and the BUILD_TESTING option. Without this, ctest
# has nothing registered against it no matter what the test subdirectory does.
include(CTest)

add_subdirectory("extern")
add_subdirectory("libs")
add_subdirectory("apps")

Banner("Finished!")
