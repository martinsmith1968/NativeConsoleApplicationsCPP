include("${CMAKE_SOURCE_DIR}/cmake/cpp_testing.cmake")

AddTestProject(PathList_tests "PathList unit tests"
    # The app's own directory, for DirectoriesSummary.hpp and DirectoryKey.hpp.
    # Both are header only and know nothing of CLI11 or AppDetails.h - so the
    # generated app header is deliberately not on this include path.
    INCLUDE ".."
    LINK    dnx_utilities
)

########################################################################################################################
## Snapshot tests - the app's actual console output
##
## PathList reads an environment variable, so every case names one of its own
## and ENV supplies it: the real PATH differs on every machine and could never
## be recorded. The name appears nowhere in the output - only the values do.
##
## --no-existance-check in all but one case for the same reason: whether a
## directory exists is a fact about the machine, not about the application. The
## one case that leaves the check on uses C:\Windows, which the Windows runner
## CI builds and tests on has as surely as this machine does.
##
## The header is deliberately off in each case: it carries the version number,
## which every release changes.
##
## EXIT says what the run reports. PathList ends on 1 when it found a fault
## worth reporting and 2 when the variable it was asked for does not exist, so
## the exit code is as much a part of its output as the text.
########################################################################################################################

AddSnapshotTest(PathList documented-default
        ENV  "PATHLIST_TEST_PATH=C:\\Dir1|C:\\Dir2|C:\\Dir1"
        EXIT 1
        PATHLIST_TEST_PATH --no-header --no-existance-check)

# The variable named by -n rather than positionally, and a path with nothing
# wrong with it: no summary at all, and an exit code of 0.
AddSnapshotTest(PathList no-summary-when-clean
        ENV "PATHLIST_TEST_PATH=C:\\Dir1|C:\\Dir2"
        --no-header --no-existance-check -n PATHLIST_TEST_PATH)

# One directory written three ways. A trailing separator of either kind is not
# significant and, on Windows, neither is case - so all three are duplicates of
# each other and the summary counts the directory once, not the entries.
AddSnapshotTest(PathList trailing-separator-and-case
        ENV  "PATHLIST_TEST_PATH=C:\\Dir1|C:\\Dir1\\|c:\\DIR1/"
        EXIT 1
        PATHLIST_TEST_PATH --no-header --no-existance-check)

# An empty entry is flagged where it sits but is not an alert, so this still
# ends on 0. -y Always is what shows the two counts that are zero.
AddSnapshotTest(PathList empty-entries-flagged
        ENV "PATHLIST_TEST_PATH=C:\\Dir1||C:\\Dir2"
        PATHLIST_TEST_PATH --no-header --no-existance-check -y Always)

# -y None drops the summary and leaves the listing, while the exit code still
# reports that something was found.
AddSnapshotTest(PathList summary-suppressed
        ENV  "PATHLIST_TEST_PATH=C:\\Dir1|C:\\Dir1"
        EXIT 1
        PATHLIST_TEST_PATH --no-header --no-existance-check -y None)

AddSnapshotTest(PathList custom-indicators
        ENV  "PATHLIST_TEST_PATH=C:\\Dir1||C:\\Dir1"
        EXIT 1
        PATHLIST_TEST_PATH --no-header --no-existance-check -d "#" -e "?")

AddSnapshotTest(PathList custom-separator
        ENV  "PATHLIST_TEST_PATH=C:\\Dir1,C:\\Dir2,C:\\Dir1"
        EXIT 1
        PATHLIST_TEST_PATH --no-header --no-existance-check -s ",")

# The one case that asks the filesystem. It also fixes the order the indicators
# are decided in: C:\Windows is a duplicate and exists, the missing directory is
# a duplicate of nothing and is marked as missing.
AddSnapshotTest(PathList existence-check
        ENV  "PATHLIST_TEST_PATH=C:\\Windows|C:\\PathList\\Does\\Not\\Exist|C:\\Windows"
        EXIT 1
        PATHLIST_TEST_PATH --no-header)

# Ten entries, so the index column is two wide and every row still lines up.
AddSnapshotTest(PathList index-is-padded
        ENV "PATHLIST_TEST_PATH=C:\\Dir01|C:\\Dir02|C:\\Dir03|C:\\Dir04|C:\\Dir05|C:\\Dir06|C:\\Dir07|C:\\Dir08|C:\\Dir09|C:\\Dir10"
        PATHLIST_TEST_PATH --no-header --no-existance-check)

# A variable that does not exist: nothing on standard output, the reason on
# standard error, and an exit code of its own. The snapshot is empty, which is
# the assertion - the error must not be written to the output a script reads.
AddSnapshotTest(PathList missing-variable
        EXIT 2
        PATHLIST_NO_SUCH_VARIABLE --no-header)
