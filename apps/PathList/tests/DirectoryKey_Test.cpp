#include <gtest/gtest.h>

#include "DirectoryKey.hpp"

#include <string>

using namespace std;

//------------------------------------------------------------------------------
// What the key is for
//
// Two PATH entries are duplicates when they name the same directory, and the
// key is the only thing that decides that. Everything below is a pair of
// entries that do, or do not, name the same one.
//------------------------------------------------------------------------------

TEST(DirectoryKeyTest, SameTextIsTheSameDirectory)
{
    EXPECT_EQ(DirectoryKey("C:\\Dir1"), DirectoryKey("C:\\Dir1"));
}

TEST(DirectoryKeyTest, DifferentDirectoriesDoNotCollide)
{
    EXPECT_NE(DirectoryKey("C:\\Dir1"), DirectoryKey("C:\\Dir2"));
}

// "C:\Dir1" is a prefix of "C:\Dir10", so a key that stopped at a prefix match
// would report two unrelated directories as duplicates of each other.
TEST(DirectoryKeyTest, OneDirectoryIsNotAPrefixOfAnother)
{
    EXPECT_NE(DirectoryKey("C:\\Dir1"), DirectoryKey("C:\\Dir10"));
}

//------------------------------------------------------------------------------
// A trailing separator is not significant

TEST(DirectoryKeyTest, TrailingDirectorySeparatorIsIgnored)
{
    EXPECT_EQ(DirectoryKey("C:\\Dir1"), DirectoryKey("C:\\Dir1\\"));
}

TEST(DirectoryKeyTest, TrailingAltDirectorySeparatorIsIgnored)
{
    EXPECT_EQ(DirectoryKey("C:\\Dir1"), DirectoryKey("C:\\Dir1/"));
}

TEST(DirectoryKeyTest, RepeatedTrailingSeparatorsAreIgnored)
{
    EXPECT_EQ(DirectoryKey("C:\\Dir1"), DirectoryKey("C:\\Dir1\\\\//"));
}

// The one entry that is nothing but a separator. Stripping it would leave an
// empty key, which would then match every other empty-keyed entry - so the
// loop stops at a single character.
TEST(DirectoryKeyTest, RootKeepsItsSeparator)
{
    EXPECT_FALSE(DirectoryKey("\\").empty());
    EXPECT_EQ(DirectoryKey("\\"), DirectoryKey("\\"));
}

//------------------------------------------------------------------------------
// Surrounding whitespace is not significant
//
// A PATH assembled by hand or by a script often has a space after a separator,
// and "C:\Dir1" with one in front of it is still C:\Dir1.

TEST(DirectoryKeyTest, SurroundingSpacesAreIgnored)
{
    EXPECT_EQ(DirectoryKey("C:\\Dir1"), DirectoryKey("  C:\\Dir1  "));
}

TEST(DirectoryKeyTest, SpacesAndATrailingSeparatorTogetherAreIgnored)
{
    EXPECT_EQ(DirectoryKey("C:\\Dir1"), DirectoryKey(" C:\\Dir1\\ "));
}

//------------------------------------------------------------------------------
// Case
//
// Only on Windows, where the filesystem itself does not distinguish them. The
// key is built with #ifdef _WIN32 around exactly this, so the expectation has
// to be too.

#ifdef _WIN32

TEST(DirectoryKeyTest, CaseIsIgnoredOnWindows)
{
    EXPECT_EQ(DirectoryKey("C:\\Windows"), DirectoryKey("c:\\windows"));
    EXPECT_EQ(DirectoryKey("C:\\Windows"), DirectoryKey("C:\\WINDOWS\\"));
}

#else

TEST(DirectoryKeyTest, CaseIsSignificantElsewhere)
{
    EXPECT_NE(DirectoryKey("/usr/Local"), DirectoryKey("/usr/local"));
}

#endif
