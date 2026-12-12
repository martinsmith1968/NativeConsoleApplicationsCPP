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

//------------------------------------------------------------------------------
// IsEnum
//
// Used to be "!value.empty() || IsInt(value)", so it accepted every non-empty
// string. These are the cases that used to pass and should not.
//------------------------------------------------------------------------------

TEST(Converter_IsEnum, RejectsStringsThatAreNotWrittenLikeAnEnumValue)
{
    EXPECT_FALSE(Converter::IsEnum(" "));
    EXPECT_FALSE(Converter::IsEnum("!!!"));
    EXPECT_FALSE(Converter::IsEnum("12abc"));
    EXPECT_FALSE(Converter::IsEnum("has space"));
    EXPECT_FALSE(Converter::IsEnum("-"));
    EXPECT_FALSE(Converter::IsEnum("a-b"));
}

TEST(Converter_IsEnum, RejectsAnEmptyString)
{
    EXPECT_FALSE(Converter::IsEnum(""));
}

TEST(Converter_IsEnum, AcceptsAnIdentifier)
{
    EXPECT_TRUE(Converter::IsEnum("Standard"));
    EXPECT_TRUE(Converter::IsEnum("_hidden"));
    EXPECT_TRUE(Converter::IsEnum("Mode2"));
    EXPECT_TRUE(Converter::IsEnum("A"));
    EXPECT_TRUE(Converter::IsEnum("SCREAMING_CASE"));
}

TEST(Converter_IsEnum, AcceptsTheUnderlyingInteger)
{
    EXPECT_TRUE(Converter::IsEnum("0"));
    EXPECT_TRUE(Converter::IsEnum("42"));
}

//------------------------------------------------------------------------------
// IsEnum against a known set of names, which is the question usually worth
// asking. Mirrors the IsBool overloads.
//------------------------------------------------------------------------------

TEST(Converter_IsEnum, ChecksAgainstTheGivenNames)
{
    const std::list<std::string> names { "Standard", "Kashmir" };

    EXPECT_TRUE(Converter::IsEnum("Standard", names));
    EXPECT_TRUE(Converter::IsEnum("Kashmir", names));
    EXPECT_FALSE(Converter::IsEnum("Other", names));

    // An identifier that is not one of these names is still not this enum,
    // even though the no-argument overload would accept it.
    EXPECT_TRUE(Converter::IsEnum("Other"));
}

TEST(Converter_IsEnum, IgnoresCaseAgainstNamesByDefault)
{
    const std::list<std::string> names { "Standard", "Kashmir" };

    EXPECT_TRUE(Converter::IsEnum("STANDARD", names));
    EXPECT_TRUE(Converter::IsEnum("standard", names));
}

TEST(Converter_IsEnum, HonoursCaseSensitivityAgainstNames)
{
    const std::list<std::string> names { "Standard", "Kashmir" };

    EXPECT_TRUE(Converter::IsEnum("Standard", names, true));
    EXPECT_FALSE(Converter::IsEnum("STANDARD", names, true));
    EXPECT_TRUE(Converter::IsEnum("STANDARD", names, false));
}

TEST(Converter_IsEnum, HandlesAnEmptyNameList)
{
    const std::list<std::string> names {};

    EXPECT_FALSE(Converter::IsEnum("Standard", names));
}

//------------------------------------------------------------------------------
// IsLong / IsInt / ToLong / ToInt
//
// IsLong used to ask only whether strtol had consumed anything, so a string
// with a numeric prefix passed. That is what made IsEnum accept "12abc".
//------------------------------------------------------------------------------

TEST(Converter_IsLong, RequiresTheWholeValueToBeNumeric)
{
    EXPECT_TRUE(Converter::IsLong("12"));
    EXPECT_FALSE(Converter::IsLong("12abc"));
    EXPECT_FALSE(Converter::IsLong("abc12"));
    EXPECT_FALSE(Converter::IsLong("12.5"));
    EXPECT_FALSE(Converter::IsLong("1 2"));
}

TEST(Converter_IsLong, AcceptsASignedValue)
{
    EXPECT_TRUE(Converter::IsLong("-5"));
    EXPECT_TRUE(Converter::IsLong("+5"));
}

TEST(Converter_IsLong, IgnoresSurroundingWhitespace)
{
    EXPECT_TRUE(Converter::IsLong("  12  "));
}

TEST(Converter_IsLong, RejectsEmptyAndNonNumeric)
{
    EXPECT_FALSE(Converter::IsLong(""));
    EXPECT_FALSE(Converter::IsLong("   "));
    EXPECT_FALSE(Converter::IsLong("abc"));
    EXPECT_FALSE(Converter::IsLong("-"));
}

TEST(Converter_IsLong, RejectsAValueTooLargeToHold)
{
    EXPECT_FALSE(Converter::IsLong("99999999999999999999999999"));
}

TEST(Converter_IsInt, BoundsTheValueBothWays)
{
    EXPECT_TRUE(Converter::IsInt("0"));
    EXPECT_TRUE(Converter::IsInt("-2147483648"));
    EXPECT_TRUE(Converter::IsInt("2147483647"));
    EXPECT_FALSE(Converter::IsInt("2147483648"));
    EXPECT_FALSE(Converter::IsInt("-2147483649"));
}

TEST(Converter_ToLong, ConvertsOrReturnsZero)
{
    EXPECT_EQ(12, Converter::ToLong("12"));
    EXPECT_EQ(-12, Converter::ToLong("-12"));
    EXPECT_EQ(0, Converter::ToLong("abc"));
    EXPECT_EQ(0, Converter::ToLong("12abc"));
}

TEST(Converter_ToInt, ConvertsOrReturnsZero)
{
    EXPECT_EQ(12, Converter::ToInt("12"));
    EXPECT_EQ(-12, Converter::ToInt("-12"));
    EXPECT_EQ(0, Converter::ToInt("abc"));
}

TEST(Converter_IsNumeric, AcceptsIntegersAndDecimals)
{
    EXPECT_TRUE(Converter::IsNumeric("12"));
    EXPECT_TRUE(Converter::IsNumeric("12.5"));
    EXPECT_FALSE(Converter::IsNumeric("abc"));
}
