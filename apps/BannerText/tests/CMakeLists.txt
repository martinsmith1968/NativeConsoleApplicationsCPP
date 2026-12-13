include("${CMAKE_SOURCE_DIR}/cmake/common.cmake")
include("${CMAKE_SOURCE_DIR}/cmake/cpp_defaults.cmake")
include("${CMAKE_SOURCE_DIR}/cmake/googletest.cmake")
include("${CMAKE_SOURCE_DIR}/cmake/snapshot_tests.cmake")

BeginProjectCPP(BannerText_tests "BannerText unit tests")

SetTestOutputPath()
FetchGoogleTest()

# CONFIGURE_DEPENDS so adding a test file triggers a reconfigure rather than
# being silently left out of the build.
file(GLOB_RECURSE source_files CONFIGURE_DEPENDS
        ${PROJECT_SOURCE_DIR}/*.cpp
)
ShowFiles("Test" "${source_files}")

add_executable(${PROJECT_NAME} ${source_files})

# The app's own directory, for Banner.hpp. Only the rendering is tested here,
# which is header only and knows nothing about CLI11 or AppDetails.h - so the
# generated app header is deliberately not on this include path.
target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/..")

target_link_libraries(${PROJECT_NAME}
        PRIVATE
        GTest::gtest_main
        dnx_utilities
)

include(GoogleTest)
gtest_discover_tests(${PROJECT_NAME})

########################################################################################################################
## Snapshot tests - the app's actual console output
##
## The three cases named in .docs/BannerText.md come first, so a change that
## makes the documentation wrong fails here.
########################################################################################################################

AddSnapshotTest(BannerText documented-default      "Hello World")
AddSnapshotTest(BannerText documented-min-length   "Hello World" -minl 80)
AddSnapshotTest(BannerText documented-min-centred  "Hello World" -minl 80 -ta Center)

AddSnapshotTest(BannerText aligned-right           "Hello World" -minl 80 -ta Right)
AddSnapshotTest(BannerText max-length-truncates    "Hello World" -maxl 10)
AddSnapshotTest(BannerText max-length-below-decoration "Hello World" -maxl 2)
AddSnapshotTest(BannerText multiple-lines          "Line one" "Line two is longer" "Third")
AddSnapshotTest(BannerText multiple-lines-centred  "Hello" "World" -ta Centre -minl 30)
AddSnapshotTest(BannerText custom-characters       "Hi" -hln 2 -fln 3 -hlc = -flc - -tlc : -minl 20 -ta Center)
AddSnapshotTest(BannerText no-decoration           "Plain text" -hln 0 -fln 0 -tpc 0 -tsc 0 -tpgs 0 -tsgs 0)
AddSnapshotTest(BannerText gaps-without-prefix     "Indented" -tpc 0 -tsc 0 -tpgs 4 -tsgs 4)

# Unrecognised arguments are banner text, not an error and not dropped. This is
# the case that caught -ta being read as -t with the value "a".
AddSnapshotTest(BannerText unrecognised-becomes-text "bob" "dave" -ta Right)
AddSnapshotTest(BannerText unknown-option-becomes-text "bob" --bogus -zz)
