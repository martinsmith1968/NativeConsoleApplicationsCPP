#include <gtest/gtest.h>

#include "PauseSettings.hpp"

#include <ctime>
#include <string>

using namespace std;

//------------------------------------------------------------------------------
// PromptText
//
// What the user reads before the wait starts. The defaults are part of it: the
// message shipped with the application is the one almost every caller sees.
//------------------------------------------------------------------------------

TEST(PauseSettings_PromptText, FillsInTheDefaultMessage)
{
    const PauseSettings settings;

    EXPECT_EQ("Press any key to continue (or wait 30 seconds) . . . ", settings.PromptText());
}

TEST(PauseSettings_PromptText, FillsInTheTimeoutThatWasAskedFor)
{
    PauseSettings settings;
    settings.TimeoutSeconds = 5;

    EXPECT_EQ("Press any key to continue (or wait 5 seconds) . . . ", settings.PromptText());
}

TEST(PauseSettings_PromptText, FillsInBothPlaceholders)
{
    PauseSettings settings;
    settings.MessageText       = "Waiting {timeout}s, checking every {sleep}ms";
    settings.TimeoutSeconds    = 5;
    settings.SleepMilliseconds = 50;

    EXPECT_EQ("Waiting 5s, checking every 50ms", settings.PromptText());
}

// The constants are written in lower case and the help text names them that
// way, but the substitution does not care - so a message that shouts them
// still works.
TEST(PauseSettings_PromptText, MatchesAPlaceholderWhateverItsCase)
{
    PauseSettings settings;
    settings.MessageText       = "{TIMEOUT} {Sleep} {TiMeOuT}";
    settings.TimeoutSeconds    = 5;
    settings.SleepMilliseconds = 50;

    EXPECT_EQ("5 50 5", settings.PromptText());
}

TEST(PauseSettings_PromptText, ReplacesEveryOccurrence)
{
    PauseSettings settings;
    settings.MessageText    = "{timeout}, {timeout}, {timeout}";
    settings.TimeoutSeconds = 5;

    EXPECT_EQ("5, 5, 5", settings.PromptText());
}

TEST(PauseSettings_PromptText, LeavesAMessageWithNoPlaceholdersAlone)
{
    PauseSettings settings;
    settings.MessageText = "Carry on";

    EXPECT_EQ("Carry on", settings.PromptText());
}

TEST(PauseSettings_PromptText, LeavesTextAroundAPlaceholderExactlyAsItWasTyped)
{
    PauseSettings settings;
    settings.MessageText    = "  {timeout}  ";
    settings.TimeoutSeconds = 5;

    EXPECT_EQ("  5  ", settings.PromptText());
}

TEST(PauseSettings_PromptText, DescribesAnEmptyMessage)
{
    PauseSettings settings;
    settings.MessageText = "";

    EXPECT_EQ("", settings.PromptText());
}

// A placeholder that is not one of the two is text like any other. Nothing
// warns about it, which is worth knowing: a mistyped {timout} prints itself.
TEST(PauseSettings_PromptText, LeavesAnUnknownPlaceholderInPlace)
{
    PauseSettings settings;
    settings.MessageText = "{timout} {elapsed}";

    EXPECT_EQ("{timout} {elapsed}", settings.PromptText());
}

//------------------------------------------------------------------------------
// KeepWaiting
//
// The clock half of the wait. A keypress is main's business; everything below
// is what happens when nobody touches the keyboard.
//------------------------------------------------------------------------------

namespace
{
    // An arbitrary fixed point to measure from, so these say nothing about when
    // the test itself ran.
    constexpr time_t Started = 1000;
}

TEST(PauseSettings_KeepWaiting, WaitsWhileThereIsTimeLeft)
{
    PauseSettings settings;
    settings.TimeoutSeconds = 30;

    EXPECT_TRUE(settings.KeepWaiting(Started, Started));
    EXPECT_TRUE(settings.KeepWaiting(Started, Started + 1));
    EXPECT_TRUE(settings.KeepWaiting(Started, Started + 29));
}

TEST(PauseSettings_KeepWaiting, StopsOnceTheTimeoutHasPassed)
{
    PauseSettings settings;
    settings.TimeoutSeconds = 30;

    EXPECT_FALSE(settings.KeepWaiting(Started, Started + 30));
    EXPECT_FALSE(settings.KeepWaiting(Started, Started + 31));
}

// The one surprising rule in the application: 0 is not "do not wait", it is
// "wait with no timeout at all", and only a keypress ends it.
TEST(PauseSettings_KeepWaiting, WaitsForeverOnATimeoutOfZero)
{
    PauseSettings settings;
    settings.TimeoutSeconds = 0;

    EXPECT_TRUE(settings.KeepWaiting(Started, Started));
    EXPECT_TRUE(settings.KeepWaiting(Started, Started + 3600));
    EXPECT_TRUE(settings.KeepWaiting(Started, Started + 1000000));
}

// A timeout of 1 is the shortest wait that is a wait: the clock has to move
// before it is over.
TEST(PauseSettings_KeepWaiting, WaitsASingleSecondForATimeoutOfOne)
{
    PauseSettings settings;
    settings.TimeoutSeconds = 1;

    EXPECT_TRUE(settings.KeepWaiting(Started, Started));
    EXPECT_FALSE(settings.KeepWaiting(Started, Started + 1));
}

// Negative is not refused anywhere, and it means the wait is over before it
// began - main still reads the keyboard once, because the loop is a do/while.
TEST(PauseSettings_KeepWaiting, IsAlreadyOverForANegativeTimeout)
{
    PauseSettings settings;
    settings.TimeoutSeconds = -1;

    EXPECT_FALSE(settings.KeepWaiting(Started, Started));
}

TEST(PauseSettings_KeepWaiting, WaitsTheDefaultThirtySeconds)
{
    const PauseSettings settings;

    EXPECT_TRUE(settings.KeepWaiting(Started, Started + 29));
    EXPECT_FALSE(settings.KeepWaiting(Started, Started + 30));
}
