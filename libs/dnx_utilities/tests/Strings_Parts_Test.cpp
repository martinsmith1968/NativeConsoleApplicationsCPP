//
// Strings: the prefix, suffix and marker functions.
//
// Split out from Strings_Test.cpp, which covers trimming, replacement,
// splitting and case conversion.
//

#include <gtest/gtest.h>

#include "src/Strings.h"

#include <list>
#include <string>

using namespace DNX::Utilities;

//------------------------------------------------------------------------------
// IsEmpty / IsEmptyOrWhiteSpace / ToString
//------------------------------------------------------------------------------

TEST(Strings_IsEmpty, BasicAssertions)
{
    EXPECT_TRUE(Strings::IsEmpty(""));
    EXPECT_FALSE(Strings::IsEmpty(" "));
    EXPECT_FALSE(Strings::IsEmpty("a"));
}

TEST(Strings_IsEmptyOrWhiteSpace, BasicAssertions)
{
    EXPECT_TRUE(Strings::IsEmptyOrWhiteSpace(""));
    EXPECT_TRUE(Strings::IsEmptyOrWhiteSpace(" "));
    EXPECT_TRUE(Strings::IsEmptyOrWhiteSpace("   "));
    EXPECT_FALSE(Strings::IsEmptyOrWhiteSpace("a"));
    EXPECT_FALSE(Strings::IsEmptyOrWhiteSpace(" a "));
}

TEST(Strings_ToString, BasicAssertions)
{
    EXPECT_EQ("a", Strings::ToString('a'));
    EXPECT_EQ(";", Strings::ToString(';'));
}

//------------------------------------------------------------------------------
// StartsWith / EndsWith
//
// Both treat an empty needle as "no", which is worth pinning down: it is the
// opposite of what std::string::starts_with does.
//------------------------------------------------------------------------------

TEST(Strings_StartsWith, BasicAssertions)
{
    EXPECT_TRUE(Strings::StartsWith("hello", "he"));
    EXPECT_TRUE(Strings::StartsWith("hello", "hello"));
    EXPECT_FALSE(Strings::StartsWith("hello", "lo"));
    EXPECT_FALSE(Strings::StartsWith("he", "hello"));
    EXPECT_FALSE(Strings::StartsWith("hello", ""));
    EXPECT_FALSE(Strings::StartsWith("", "he"));
}

TEST(Strings_EndsWith, BasicAssertions)
{
    EXPECT_TRUE(Strings::EndsWith("hello", "lo"));
    EXPECT_TRUE(Strings::EndsWith("hello", "hello"));
    EXPECT_FALSE(Strings::EndsWith("hello", "he"));
    EXPECT_FALSE(Strings::EndsWith("lo", "hello"));
    EXPECT_FALSE(Strings::EndsWith("hello", ""));
}

TEST(Strings_StartsAndEndsWith, BasicAssertions)
{
    EXPECT_TRUE(Strings::StartsAndEndsWith("[abc]", "[", "]"));
    EXPECT_FALSE(Strings::StartsAndEndsWith("[abc", "[", "]"));
    EXPECT_FALSE(Strings::StartsAndEndsWith("abc]", "[", "]"));
}

TEST(Strings_StartsAndEndsWith, SingleMarkerUsesItForBothEnds)
{
    EXPECT_TRUE(Strings::StartsAndEndsWith("**abc**", "**"));
    EXPECT_FALSE(Strings::StartsAndEndsWith("**abc", "**"));
}

//------------------------------------------------------------------------------
// Ensure*
//------------------------------------------------------------------------------

TEST(Strings_EnsureStartsWith, AddsThePrefixOnlyWhenMissing)
{
    EXPECT_EQ("/path", Strings::EnsureStartsWith("path", "/"));
    EXPECT_EQ("/path", Strings::EnsureStartsWith("/path", "/"));
}

TEST(Strings_EnsureEndsWith, AddsTheSuffixOnlyWhenMissing)
{
    EXPECT_EQ("path/", Strings::EnsureEndsWith("path", "/"));
    EXPECT_EQ("path/", Strings::EnsureEndsWith("path/", "/"));
}

TEST(Strings_EnsureStartsAndEndsWith, WrapsBothEnds)
{
    EXPECT_EQ("[abc]", Strings::EnsureStartsAndEndsWith("abc", "[", "]"));
    EXPECT_EQ("[abc]", Strings::EnsureStartsAndEndsWith("[abc", "[", "]"));
    EXPECT_EQ("[abc]", Strings::EnsureStartsAndEndsWith("[abc]", "[", "]"));
}

TEST(Strings_EnsureStartsAndEndsWith, SingleMarkerWrapsWithTheSameText)
{
    EXPECT_EQ("**abc**", Strings::EnsureStartsAndEndsWith("abc", "**"));
    EXPECT_EQ("**abc**", Strings::EnsureStartsAndEndsWith("**abc**", "**"));
}

//------------------------------------------------------------------------------
// Remove*
//
// These loop, so a repeated prefix is stripped every time rather than once.
//------------------------------------------------------------------------------

TEST(Strings_RemoveStartsWith, StripsEveryLeadingOccurrence)
{
    EXPECT_EQ("path", Strings::RemoveStartsWith("/path", "/"));
    EXPECT_EQ("path", Strings::RemoveStartsWith("///path", "/"));
    EXPECT_EQ("path", Strings::RemoveStartsWith("path", "/"));
    EXPECT_EQ("", Strings::RemoveStartsWith("/", "/"));
}

TEST(Strings_RemoveEndsWith, StripsEveryTrailingOccurrence)
{
    EXPECT_EQ("path", Strings::RemoveEndsWith("path/", "/"));
    EXPECT_EQ("path", Strings::RemoveEndsWith("path///", "/"));
    EXPECT_EQ("path", Strings::RemoveEndsWith("path", "/"));
    EXPECT_EQ("", Strings::RemoveEndsWith("/", "/"));
}

TEST(Strings_RemoveStartsAndEndsWith, StripsBothEnds)
{
    EXPECT_EQ("abc", Strings::RemoveStartsAndEndsWith("[abc]", "[", "]"));
    EXPECT_EQ("abc", Strings::RemoveStartsAndEndsWith("abc", "[", "]"));
}

TEST(Strings_RemoveStartsAndEndsWith, SingleMarkerUnwraps)
{
    EXPECT_EQ("abc", Strings::RemoveStartsAndEndsWith("**abc**", "**"));
    EXPECT_EQ("abc", Strings::RemoveStartsAndEndsWith("abc", "**"));
}

//------------------------------------------------------------------------------
// Before / After / BeforeLast / AfterLast
//
// A marker that is not present yields "", not the original text.
//------------------------------------------------------------------------------

TEST(Strings_Before, ReturnsTheTextUpToTheFirstMarker)
{
    EXPECT_EQ("a", Strings::Before("a=b=c", "="));
    EXPECT_EQ("", Strings::Before("=b", "="));
    EXPECT_EQ("", Strings::Before("abc", "="));
    EXPECT_EQ("", Strings::Before("a=b", ""));
}

TEST(Strings_After, ReturnsTheTextAfterTheFirstMarker)
{
    EXPECT_EQ("b=c", Strings::After("a=b=c", "="));
    EXPECT_EQ("", Strings::After("a=", "="));
    EXPECT_EQ("", Strings::After("abc", "="));
}

TEST(Strings_BeforeLast, ReturnsTheTextUpToTheLastMarker)
{
    EXPECT_EQ("a=b", Strings::BeforeLast("a=b=c", "="));
    EXPECT_EQ("", Strings::BeforeLast("abc", "="));
}

TEST(Strings_AfterLast, ReturnsTheTextAfterTheLastMarker)
{
    EXPECT_EQ("c", Strings::AfterLast("a=b=c", "="));
    EXPECT_EQ("", Strings::AfterLast("abc", "="));
}

TEST(Strings_BeforeAfter, HandleMultiCharacterMarkers)
{
    EXPECT_EQ("a", Strings::Before("a<=>b", "<=>"));
    EXPECT_EQ("b", Strings::After("a<=>b", "<=>"));
}

//------------------------------------------------------------------------------
// Between / BetweenInner / BetweenOuter
//
// The three differ only in which markers they anchor on, which is clearest
// against the same nested input: "a[b[c]d]e".
//------------------------------------------------------------------------------

TEST(Strings_Between, TakesTheFirstMarkerAndThenTheNextOne)
{
    EXPECT_EQ("b", Strings::Between("a[b]c", "[", "]"));
    EXPECT_EQ("", Strings::Between("abc", "[", "]"));
}

TEST(Strings_Between, SingleMarkerUsesItForBothEnds)
{
    EXPECT_EQ("b", Strings::Between("a|b|c", "|"));
}

TEST(Strings_Between, AnchorsOnTheFirstOpenAndTheFirstCloseAfterIt)
{
    EXPECT_EQ("b[c", Strings::Between("a[b[c]d]e", "[", "]"));
}

TEST(Strings_BetweenInner, AnchorsOnTheLastOpenMarker)
{
    EXPECT_EQ("c", Strings::BetweenInner("a[b[c]d]e", "[", "]"));
}

TEST(Strings_BetweenInner, SingleMarkerOverloadIsCallable)
{
    // Declared in Strings.h but never defined, so nothing could link against
    // it. With one marker used for both ends there is nothing after the last
    // occurrence, so the result is empty - the overload exists to complete the
    // set, as Between and BetweenOuter both have one.
    EXPECT_EQ("", Strings::BetweenInner("a|b|c", "|"));
}

TEST(Strings_BetweenOuter, AnchorsOnTheLastCloseMarker)
{
    EXPECT_EQ("b[c]d", Strings::BetweenOuter("a[b[c]d]e", "[", "]"));
}

TEST(Strings_BetweenOuter, SingleMarkerUsesItForBothEnds)
{
    EXPECT_EQ("b", Strings::BetweenOuter("a|b|c", "|"));
}

//------------------------------------------------------------------------------
// JoinText, the inverse of SplitText
//------------------------------------------------------------------------------

TEST(Strings_JoinText, JoinsWithTheDelimiter)
{
    const std::list<std::string> parts { "a", "b", "c" };

    EXPECT_EQ("a,b,c", Strings::JoinText(parts, ","));
    EXPECT_EQ("a - b - c", Strings::JoinText(parts, " - "));
    EXPECT_EQ("abc", Strings::JoinText(parts, ""));
}

TEST(Strings_JoinText, HandlesEdgeCases)
{
    const std::list<std::string> none {};
    const std::list<std::string> one { "a" };

    EXPECT_EQ("", Strings::JoinText(none, ","));
    EXPECT_EQ("a", Strings::JoinText(one, ","));
}

TEST(Strings_SplitJoin, RoundTrips)
{
    const std::string original = "a,b,c";

    EXPECT_EQ(original, Strings::JoinText(Strings::SplitText(original), ","));
}
