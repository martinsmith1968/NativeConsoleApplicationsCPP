include("${CMAKE_SOURCE_DIR}/cmake/cpp_testing.cmake")

AddTestProject(PauseN_tests "PauseN unit tests"
    # The app's own directory, for PauseSettings.hpp. It is header only and
    # knows nothing of CLI11 or AppDetails.h - so the generated app header is
    # deliberately not on this include path.
    INCLUDE ".."
    LINK    dnx_utilities
)

########################################################################################################################
## Snapshot tests - the app's actual console output
##
## Every case passes -t 1, because a snapshot test cannot press a key: with the
## default timeout each one would sit there for thirty seconds. -s 10 keeps the
## polling interval off the critical path as well, so a case ends as soon as
## the clock ticks over rather than at the end of a 200ms sleep.
##
## What the keyboard does makes no difference to what is recorded. The prompt
## is written before the wait and the newline after it, whether the wait ended
## on a keypress or on the timeout - so these hold the prompt to its text and
## nothing here depends on there being no console.
##
## PauseN writes no application header, so there is no --no-header to pass and
## nothing version-dependent in the output.
########################################################################################################################

AddSnapshotTest(PauseN documented-default -t 1 -s 10)

AddSnapshotTest(PauseN custom-message
        -t 1 -s 50 -m "Waiting {timeout}s, checking every {sleep}ms")

# The placeholders are matched without regard to case, so a message is free to
# write them however it likes.
AddSnapshotTest(PauseN placeholders-are-case-insensitive
        -t 1 -s 10 -m "{TIMEOUT} and {Sleep}")

AddSnapshotTest(PauseN repeated-placeholder
        -t 1 -s 10 -m "{timeout}, {timeout}, {timeout}")

AddSnapshotTest(PauseN message-without-placeholders
        -t 1 -s 10 -m "Carry on")

# Anything that is not one of the two placeholders is text, with no warning.
AddSnapshotTest(PauseN unknown-placeholder-is-text
        -t 1 -s 10 -m "{timout} seconds")
