#include <gtest/gtest.h>

#include "DirectoriesSummary.hpp"

#include <list>
#include <string>
#include <vector>

using namespace std;

namespace
{
    // The summary hands back a list, which has no operator[]. Every expectation
    // below is about which lines there are and in what order, so each one is
    // read through a vector rather than an iterator walked by hand.
    vector<string> MessagesOf(const DirectoriesSummary& summary, const bool showAll)
    {
        const auto messages = summary.SummaryMessages(showAll);

        return { messages.begin(), messages.end() };
    }
}

//------------------------------------------------------------------------------
// Nothing found
//
// The summary of a PATH with nothing wrong with it. -y Auto shows it only when
// there is something to show, which is this: no lines, and no alert.

TEST(DirectoriesSummaryTest, AFreshSummaryHasNothingToSay)
{
    const DirectoriesSummary summary;

    EXPECT_TRUE(MessagesOf(summary, false).empty());
    EXPECT_FALSE(summary.HasAlerts());
}

// -y Always, which is what showAll is: every count, including the ones that
// are zero, so the display says what was checked rather than only what failed.
TEST(DirectoriesSummaryTest, ShowAllStatesEveryCountEvenAtZero)
{
    const DirectoriesSummary summary;

    const auto messages = MessagesOf(summary, true);

    ASSERT_EQ(messages.size(), 3u);
    EXPECT_EQ(messages[0], "0 directories that do not exist");
    EXPECT_EQ(messages[1], "0 duplicate directories");
    EXPECT_EQ(messages[2], "0 empty directories");
}

//------------------------------------------------------------------------------
// Each count is of directories, not of entries
//
// A PATH of "A;B;A;B" holds four faulty entries but names two directories, and
// two is what the summary reports. list::unique() only collapses adjacent equal
// elements, so calling it after each push_back left the non-adjacent repeats in
// place and this reported four.

TEST(DirectoriesSummaryTest, NonAdjacentRepeatsCountOnce)
{
    DirectoriesSummary summary;

    summary.AddNonExistentDirectory("C:\\Dir1");
    summary.AddNonExistentDirectory("C:\\Dir2");
    summary.AddNonExistentDirectory("C:\\Dir1");
    summary.AddNonExistentDirectory("C:\\Dir2");

    const auto messages = MessagesOf(summary, false);

    ASSERT_EQ(messages.size(), 1u);
    EXPECT_EQ(messages[0], "2 directories that do not exist");
}

TEST(DirectoriesSummaryTest, DuplicateDirectoriesAreThemselvesDeduplicated)
{
    DirectoriesSummary summary;

    summary.AddDuplicateDirectory("C:\\Dir1");
    summary.AddDuplicateDirectory("C:\\Dir2");
    summary.AddDuplicateDirectory("C:\\Dir1");

    const auto messages = MessagesOf(summary, false);

    ASSERT_EQ(messages.size(), 1u);
    EXPECT_EQ(messages[0], "2 duplicate directories");
}

// Counted rather than collected, and so not deduplicated: every empty entry
// has the same value - that is what makes it empty - while each one is a
// separate fault at a separate position in the variable.
TEST(DirectoriesSummaryTest, EmptyEntriesAreCountedOneByOne)
{
    DirectoriesSummary summary;

    summary.AddEmptyDirectory();
    summary.AddEmptyDirectory();
    summary.AddEmptyDirectory();

    const auto messages = MessagesOf(summary, false);

    ASSERT_EQ(messages.size(), 1u);
    EXPECT_EQ(messages[0], "3 empty directories");
}

//------------------------------------------------------------------------------
// Which lines appear, and in what order

TEST(DirectoriesSummaryTest, OnlyWhatWasFoundIsReported)
{
    DirectoriesSummary summary;

    summary.AddDuplicateDirectory("C:\\Dir1");

    const auto messages = MessagesOf(summary, false);

    ASSERT_EQ(messages.size(), 1u);
    EXPECT_EQ(messages[0], "1 duplicate directories");
}

TEST(DirectoriesSummaryTest, LinesKeepTheOrderTheChecksAreMadeIn)
{
    DirectoriesSummary summary;

    summary.AddEmptyDirectory();
    summary.AddDuplicateDirectory("C:\\Dir1");
    summary.AddNonExistentDirectory("C:\\Dir2");

    const auto messages = MessagesOf(summary, false);

    ASSERT_EQ(messages.size(), 3u);
    EXPECT_EQ(messages[0], "1 directories that do not exist");
    EXPECT_EQ(messages[1], "1 duplicate directories");
    EXPECT_EQ(messages[2], "1 empty directories");
}

//------------------------------------------------------------------------------
// Alerts
//
// An alert is what makes -y Auto show the summary, and what makes the app exit
// non-zero. A missing or duplicated directory is one; an empty entry is worth
// pointing at in the listing but is not worth failing a script over.

TEST(DirectoriesSummaryTest, ANonExistentDirectoryIsAnAlert)
{
    DirectoriesSummary summary;

    summary.AddNonExistentDirectory("C:\\Dir1");

    EXPECT_TRUE(summary.HasAlerts());
}

TEST(DirectoriesSummaryTest, ADuplicateDirectoryIsAnAlert)
{
    DirectoriesSummary summary;

    summary.AddDuplicateDirectory("C:\\Dir1");

    EXPECT_TRUE(summary.HasAlerts());
}

TEST(DirectoriesSummaryTest, AnEmptyEntryIsNotAnAlert)
{
    DirectoriesSummary summary;

    summary.AddEmptyDirectory();

    EXPECT_FALSE(summary.HasAlerts());
    EXPECT_FALSE(MessagesOf(summary, false).empty());
}
