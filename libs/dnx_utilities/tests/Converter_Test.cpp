#include <gtest/gtest.h>

#include "src/Converter.h"

#include <map>
#include <string>

using namespace DNX::Utilities;

namespace
{
    // Deliberately not the default map, and deliberately maps a word to false
    // whose spelling says nothing about its value.
    const std::map<std::string, bool> YesNo
    {
        { "no",  false },
        { "yes", true  },
    };
}

//------------------------------------------------------------------------------
// ToBool
//
// Every overload used to return whether the word was a recognised boolean
// rather than the boolean it stands for, so ToBool("false") came back true.
//------------------------------------------------------------------------------

TEST(Converter_ToBool, ReturnsTheMappedValueNotWhetherItIsRecognised)
{
    EXPECT_TRUE(Converter::ToBool("true"));
    EXPECT_FALSE(Converter::ToBool("false"));
}

TEST(Converter_ToBool, IgnoresCaseByDefault)
{
    EXPECT_TRUE(Converter::ToBool("TRUE"));
    EXPECT_TRUE(Converter::ToBool("True"));
    EXPECT_FALSE(Converter::ToBool("FALSE"));
    EXPECT_FALSE(Converter::ToBool("False"));
}

TEST(Converter_ToBool, HonoursAnExplicitCaseSensitiveRequest)
{
    EXPECT_TRUE(Converter::ToBool("true", true));

    // "TRUE" is not a key of the default map when case matters, so there is
    // no value to return.
    EXPECT_FALSE(Converter::ToBool("TRUE", true));

    EXPECT_TRUE(Converter::ToBool("TRUE", false));
}

TEST(Converter_ToBool, YieldsFalseForAnUnrecognisedValue)
{
    EXPECT_FALSE(Converter::ToBool("banana"));
    EXPECT_FALSE(Converter::ToBool(""));
}

TEST(Converter_ToBool, UsesACustomMap)
{
    EXPECT_TRUE(Converter::ToBool("yes", YesNo));
    EXPECT_FALSE(Converter::ToBool("no", YesNo));

    // Not a key of the custom map, even though it is one of the default map.
    EXPECT_FALSE(Converter::ToBool("true", YesNo));
}

TEST(Converter_ToBool, UsesACustomMapWithExplicitCaseSensitivity)
{
    EXPECT_TRUE(Converter::ToBool("YES", YesNo, false));
    EXPECT_FALSE(Converter::ToBool("YES", YesNo, true));
    EXPECT_TRUE(Converter::ToBool("yes", YesNo, true));
}

//------------------------------------------------------------------------------
// IsBool
//------------------------------------------------------------------------------

TEST(Converter_IsBool, RecognisesTheDefaultWords)
{
    EXPECT_TRUE(Converter::IsBool("true"));
    EXPECT_TRUE(Converter::IsBool("false"));
}

TEST(Converter_IsBool, IgnoresCaseByDefault)
{
    EXPECT_TRUE(Converter::IsBool("TRUE"));
    EXPECT_TRUE(Converter::IsBool("False"));
}

TEST(Converter_IsBool, RejectsAnythingElse)
{
    EXPECT_FALSE(Converter::IsBool("banana"));
    EXPECT_FALSE(Converter::IsBool(""));
    EXPECT_FALSE(Converter::IsBool("1"));
}

TEST(Converter_IsBool, HonoursCaseSensitivity)
{
    EXPECT_TRUE(Converter::IsBool("true", true));
    EXPECT_FALSE(Converter::IsBool("TRUE", true));
    EXPECT_TRUE(Converter::IsBool("TRUE", false));
}

//------------------------------------------------------------------------------
// The two have to agree. This is the invariant that the old ToBool violated:
// it answered the IsBool question while being asked the ToBool one.
//------------------------------------------------------------------------------

TEST(Converter_BoolFamily, IsBoolAndToBoolAgreeWithTheMap)
{
    for (const auto& entry : YesNo)
    {
        EXPECT_TRUE(Converter::IsBool(entry.first, YesNo))
            << "IsBool rejected a key of its own map: " << entry.first;

        EXPECT_EQ(entry.second, Converter::ToBool(entry.first, YesNo))
            << "ToBool disagreed with the map for: " << entry.first;
    }
}

TEST(Converter_BoolFamily, RecognisedWordsConvertUnderTheSameCaseRules)
{
    // Anything IsBool accepts with a given case setting must convert under it.
    const std::string mixed = "TrUe";

    ASSERT_TRUE(Converter::IsBool(mixed, false));
    EXPECT_TRUE(Converter::ToBool(mixed, false));

    ASSERT_FALSE(Converter::IsBool(mixed, true));
}

//------------------------------------------------------------------------------
// ToText, the inverse
//------------------------------------------------------------------------------

TEST(Converter_ToText, ReturnsTheWordForTheValue)
{
    EXPECT_EQ("true", Converter::ToText(true));
    EXPECT_EQ("false", Converter::ToText(false));
}

TEST(Converter_ToText, UsesACustomMap)
{
    EXPECT_EQ("yes", Converter::ToText(true, YesNo));
    EXPECT_EQ("no", Converter::ToText(false, YesNo));
}

TEST(Converter_BoolFamily, RoundTripsThroughText)
{
    EXPECT_TRUE(Converter::ToBool(Converter::ToText(true)));
    EXPECT_FALSE(Converter::ToBool(Converter::ToText(false)));

    EXPECT_TRUE(Converter::ToBool(Converter::ToText(true, YesNo), YesNo));
    EXPECT_FALSE(Converter::ToBool(Converter::ToText(false, YesNo), YesNo));
}

//------------------------------------------------------------------------------
// IsChar / ToChar
//------------------------------------------------------------------------------

TEST(Converter_Char, IsCharAcceptsExactlyOneCharacter)
{
    EXPECT_TRUE(Converter::IsChar("a"));
    EXPECT_FALSE(Converter::IsChar(""));
    EXPECT_FALSE(Converter::IsChar("ab"));
}

TEST(Converter_Char, ToCharReturnsTheFirstCharacter)
{
    EXPECT_EQ('a', Converter::ToChar("a"));
    EXPECT_EQ('a', Converter::ToChar("abc"));
}
