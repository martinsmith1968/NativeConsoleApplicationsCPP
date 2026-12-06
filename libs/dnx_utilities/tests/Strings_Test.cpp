//
// Created by marti on 27/09/2023.
//

#include <gtest/gtest.h>

#include "src/Strings.h"

using namespace DNX::Utilities;

TEST(IsNullOrEmpty, BasicAssertions)
{
    const std::string text1 = "";
    EXPECT_TRUE(Strings::IsNullOrEmpty(&text1));

    const std::string* text2 = nullptr;
    EXPECT_TRUE(Strings::IsNullOrEmpty(text2));

    const std::string text3 = "a";
    EXPECT_FALSE(Strings::IsNullOrEmpty(&text3));
}

TEST(IsNullOrWhiteSpace, BasicAssertions)
{
    const std::string text1 = "";
    EXPECT_TRUE(Strings::IsNullOrWhiteSpace(&text1));

    const std::string* text2 = nullptr;
    EXPECT_TRUE(Strings::IsNullOrWhiteSpace(text2));

    const std::string text3 = " ";
    EXPECT_TRUE(Strings::IsNullOrWhiteSpace(&text3));

    const std::string text4 = "a";
    EXPECT_FALSE(Strings::IsNullOrWhiteSpace(&text4));

    const std::string text5 = "abcde fghij klmno pqrst uvwxy z";
    EXPECT_FALSE(Strings::IsNullOrWhiteSpace(&text5));

    const std::string text6 = "                                              ";
    EXPECT_TRUE(Strings::IsNullOrWhiteSpace(&text6));
}

TEST(Strings_LTrim, BasicAssertions)
{
    EXPECT_EQ("hello", Strings::LTrim("   hello"));
    EXPECT_EQ("hello   ", Strings::LTrim("   hello   "));
    EXPECT_EQ("hello", Strings::LTrim("hello"));
    EXPECT_EQ("", Strings::LTrim("   "));
    EXPECT_EQ("", Strings::LTrim(""));

    // Non-space trim character
    EXPECT_EQ("hello...", Strings::LTrim("...hello...", '.'));
}

TEST(Strings_RTrim, BasicAssertions)
{
    EXPECT_EQ("hello", Strings::RTrim("hello   "));
    EXPECT_EQ("   hello", Strings::RTrim("   hello   "));
    EXPECT_EQ("", Strings::RTrim("   "));
    EXPECT_EQ("...hello", Strings::RTrim("...hello...", '.'));
}

TEST(Strings_Trim, BasicAssertions)
{
    EXPECT_EQ("hello", Strings::Trim("   hello   "));
    EXPECT_EQ("", Strings::Trim("   "));
    EXPECT_EQ("hello", Strings::Trim("...hello...", '.'));
}

// Regression cover for the fault that corrupted every GUID GUIDGen printed:
// the search haystack was built from the search term rather than the text, so
// find() always matched at position 0 and the start of the text was overwritten.
TEST(Strings_Replace, ReplacesEveryOccurrence)
{
    EXPECT_EQ("aXcaXc", Strings::Replace("abcabc", "b", "X"));
    EXPECT_EQ("xyz", Strings::Replace("{GUID}", "{GUID}", "xyz"));
    EXPECT_EQ("id=abc", Strings::Replace("id={GUID}", "{GUID}", "abc"));
}

TEST(Strings_Replace, LeavesTextAloneWhenThereIsNoMatch)
{
    EXPECT_EQ("abc", Strings::Replace("abc", "z", "X"));
    EXPECT_EQ("AAA", Strings::Replace("AAA", "a", "b", true));
}

TEST(Strings_Replace, HonoursCaseSensitivity)
{
    EXPECT_EQ("bbb", Strings::Replace("AAA", "a", "b", false));
    EXPECT_EQ("AAA", Strings::Replace("AAA", "a", "b", true));
}

TEST(Strings_Replace, TerminatesOnAnEmptyReplacement)
{
    // Used to loop forever: the position never advanced past a match that
    // could not disappear.
    EXPECT_EQ("heo", Strings::Replace("hello", "l", ""));
    EXPECT_EQ("", Strings::Replace("aaa", "a", ""));
}

TEST(Strings_Replace, HandlesAReplacementContainingTheSearchText)
{
    EXPECT_EQ("aa", Strings::Replace("a", "a", "aa"));
    EXPECT_EQ("abb", Strings::Replace("ab", "b", "bb"));

    // The replacement re-introduces the search text, so the position has to
    // advance past what was just written or this would grow forever.
    EXPECT_EQ("--a--a", Strings::Replace("-a-a", "-", "--"));
}

TEST(Strings_Replace, TreatsAnEmptySearchAsNoOp)
{
    EXPECT_EQ("abc", Strings::Replace("abc", "", "X"));
}

TEST(Strings_SplitText, SplitsOnTheGivenCharacter)
{
    const auto parts = Strings::SplitText("a,b,c");
    EXPECT_EQ(3u, parts.size());
    EXPECT_EQ("a", parts.front());
    EXPECT_EQ("c", parts.back());
}

TEST(Strings_SplitText, DropsEmptyPiecesByDefault)
{
    EXPECT_EQ(2u, Strings::SplitText("a,,b").size());
}

// PathList needs the blank entries: the gap in "C:\a;;C:\b" is a real PATH
// fault and is what its --empty-indicator exists to report.
TEST(Strings_SplitText, KeepsEmptyPiecesWhenAsked)
{
    const auto parts = Strings::SplitText("a,,b", ',', '\0', true);
    EXPECT_EQ(3u, parts.size());
    auto it = parts.begin();
    EXPECT_EQ("a", *it++);
    EXPECT_EQ("", *it++);
    EXPECT_EQ("b", *it);
}

TEST(Strings_SplitText, AppliesTheTrimCharacter)
{
    const auto parts = Strings::SplitText("..a..,..b..", ',', '.');
    EXPECT_EQ(2u, parts.size());
    EXPECT_EQ("a", parts.front());
    EXPECT_EQ("b", parts.back());
}

TEST(Strings_CaseConversion, BasicAssertions)
{
    EXPECT_EQ("hello", Strings::ToLower("HeLLo"));
    EXPECT_EQ("HELLO", Strings::ToUpper("HeLLo"));
    EXPECT_EQ("", Strings::ToLower(""));
}

TEST(Strings_LeftAndRight, BasicAssertions)
{
    EXPECT_EQ("he", Strings::Left("hello", 2));
    EXPECT_EQ("lo", Strings::Right("hello", 2));
    EXPECT_EQ("hello", Strings::Left("hello", 99));
    EXPECT_EQ("hello", Strings::Right("hello", 99));
}

TEST(Strings_Contains, BasicAssertions)
{
    EXPECT_TRUE(Strings::Contains("hello", "ell"));
    EXPECT_FALSE(Strings::Contains("hello", "ELL"));
    EXPECT_TRUE(Strings::Contains("hello", "ELL", false));
}

TEST(Strings_Equals, BasicAssertions)
{
    EXPECT_TRUE(Strings::Equals("abc", "ABC"));
    EXPECT_FALSE(Strings::Equals("abc", "ABC", true));
    EXPECT_TRUE(Strings::Equals("abc", "abc", true));
}

// These three are inline and used to be defined in Strings.cpp, so no other
// translation unit - including this one - could link against them.
TEST(Strings_LowercaseTrims, BasicAssertions)
{
    EXPECT_EQ("x", Strings::ltrim("  x"));
    EXPECT_EQ("x", Strings::rtrim("x  "));
    EXPECT_EQ("x", Strings::trim("  x  "));
}
