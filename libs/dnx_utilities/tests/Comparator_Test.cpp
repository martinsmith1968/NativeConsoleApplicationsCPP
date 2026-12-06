#include <gtest/gtest.h>

#include "src/Comparator.h"

#include <string>

using namespace DNX::Utilities;

//------------------------------------------------------------------------------
// CaseInsensitiveStringComparator
//------------------------------------------------------------------------------

TEST(Comparator_CaseInsensitive, MatchesRegardlessOfCase)
{
    EXPECT_TRUE(Comparator::CaseInsensitiveStringComparator("abc", "ABC"));
    EXPECT_TRUE(Comparator::CaseInsensitiveStringComparator("AbC", "aBc"));
    EXPECT_TRUE(Comparator::CaseInsensitiveStringComparator("abc", "abc"));
}

TEST(Comparator_CaseInsensitive, DoesNotMatchDifferentText)
{
    EXPECT_FALSE(Comparator::CaseInsensitiveStringComparator("abc", "abd"));
}

TEST(Comparator_CaseInsensitive, RequiresTheSameLength)
{
    EXPECT_FALSE(Comparator::CaseInsensitiveStringComparator("abc", "ab"));
    EXPECT_FALSE(Comparator::CaseInsensitiveStringComparator("ab", "abc"));
}

TEST(Comparator_CaseInsensitive, HandlesEmptyStrings)
{
    EXPECT_TRUE(Comparator::CaseInsensitiveStringComparator("", ""));
    EXPECT_FALSE(Comparator::CaseInsensitiveStringComparator("", "a"));
}

TEST(Comparator_CaseInsensitive, IsNotConfusedByDigitsOrPunctuation)
{
    EXPECT_TRUE(Comparator::CaseInsensitiveStringComparator("a1-B", "A1-b"));
    EXPECT_FALSE(Comparator::CaseInsensitiveStringComparator("a1-B", "a2-B"));
}

// The characters used to be passed to tolower as plain char. That is undefined
// for any value above 127 on a platform where char is signed, which is every
// platform this builds on. Identical bytes must still compare equal.
TEST(Comparator_CaseInsensitive, HandlesNonAsciiBytesWithoutUndefinedBehaviour)
{
    const std::string highBit = "caf\xC3\xA9";

    EXPECT_TRUE(Comparator::CaseInsensitiveStringComparator(highBit, highBit));
    EXPECT_FALSE(Comparator::CaseInsensitiveStringComparator(highBit, "cafe"));
}

//------------------------------------------------------------------------------
// DefaultComparator - a template, so it is instantiated per type here
//------------------------------------------------------------------------------

TEST(Comparator_Default, ComparesIntegers)
{
    EXPECT_TRUE(Comparator::DefaultComparator<int>(1, 1));
    EXPECT_FALSE(Comparator::DefaultComparator<int>(1, 2));
}

TEST(Comparator_Default, ComparesStringsExactly)
{
    EXPECT_TRUE(Comparator::DefaultComparator<std::string>("a", "a"));
    EXPECT_FALSE(Comparator::DefaultComparator<std::string>("a", "A"));
}

TEST(Comparator_Default, ComparesBooleans)
{
    EXPECT_TRUE(Comparator::DefaultComparator<bool>(true, true));
    EXPECT_FALSE(Comparator::DefaultComparator<bool>(true, false));
}
