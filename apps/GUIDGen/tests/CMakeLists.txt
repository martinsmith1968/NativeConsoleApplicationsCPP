include("${CMAKE_SOURCE_DIR}/cmake/cpp_testing.cmake")

AddTestProject(GUIDGen_tests "GUIDGen unit tests"
    # The app's own directory, for GuidFormat.hpp and Generators/. Both are
    # header only and know nothing about CLI11 or AppDetails.h - so the
    # generated app header is deliberately not on this include path.
    INCLUDE ".."
    LINK    dnx_utilities
)

########################################################################################################################
## Snapshot tests - the app's actual console output
##
## A generated GUID is different every run, so what can be recorded here is the
## formatting around it: the {INDEX} placeholder, the delimiter between one
## value and the next, and the absence of one after the last. The shape of the
## value itself is held to by Generators_Test.cpp instead.
##
## The header is deliberately off in each case: it carries the version number,
## which every release changes.
########################################################################################################################

AddSnapshotTest(GUIDGen documented-index-format --no-header -n 3 -f "{INDEX}")
AddSnapshotTest(GUIDGen custom-delimiter        --no-header -n 3 -f "{INDEX}" -d ", ")
AddSnapshotTest(GUIDGen single-value            --no-header -n 1 -f "{INDEX}")
AddSnapshotTest(GUIDGen format-without-a-value  --no-header -n 2 -f "nothing to substitute")
