#include <gtest/gtest.h>

#include "src/EnumUtils.h"

#include <list>
#include <string>

using namespace DNX::Utilities;

// TextEnum is a template with a protected SetText, so it is exercised through
// a derived type - which is how the header intends it to be used.
namespace
{
    enum class Colour
    {
        Red   = 1,
        Green = 2,
        Blue  = 3,
    };

    class ColourText final : public TextEnum<Colour>
    {
    public:
        ColourText()
        {
            SetText(Colour::Red, "Red");
            SetText(Colour::Green, "Green");
            SetText(Colour::Blue, "Blue");
        }
    };

    class NumberText final : public TextEnum<>
    {
    public:
        NumberText()
        {
            SetText(1, "One");
            SetText(2, "Two");
        }
    };
}

//------------------------------------------------------------------------------
// GetText
//------------------------------------------------------------------------------

TEST(TextEnum_GetText, ReturnsTheTextForEachValue)
{
    const ColourText colours;

    EXPECT_EQ("Red", colours.GetText(Colour::Red));
    EXPECT_EQ("Green", colours.GetText(Colour::Green));
    EXPECT_EQ("Blue", colours.GetText(Colour::Blue));
}

TEST(TextEnum_GetText, ReturnsAnEmptyStringForAnUnknownValue)
{
    const ColourText colours;

    EXPECT_EQ("", colours.GetText(static_cast<Colour>(99)));
}

//------------------------------------------------------------------------------
// GetValue
//------------------------------------------------------------------------------

TEST(TextEnum_GetValue, ReturnsTheValueForEachText)
{
    const ColourText colours;

    EXPECT_EQ(Colour::Red, colours.GetValue("Red"));
    EXPECT_EQ(Colour::Green, colours.GetValue("Green"));
    EXPECT_EQ(Colour::Blue, colours.GetValue("Blue"));
}

TEST(TextEnum_GetValue, IsCaseSensitive)
{
    const ColourText colours;

    EXPECT_NE(Colour::Red, colours.GetValue("red"));
}

// The lookup underneath used to declare its result without an initialiser, so
// an enum or an int with no match came back holding an indeterminate value.
TEST(TextEnum_GetValue, ReturnsAZeroedValueForUnknownText)
{
    const ColourText colours;
    const NumberText numbers;

    EXPECT_EQ(static_cast<Colour>(0), colours.GetValue("Puce"));
    EXPECT_EQ(0, numbers.GetValue("Three"));
}

//------------------------------------------------------------------------------
// GetAllText / GetAllValues
//------------------------------------------------------------------------------

TEST(TextEnum_GetAllText, ReturnsEveryTextInValueOrder)
{
    const ColourText colours;

    const std::list<std::string> expected{ "Red", "Green", "Blue" };

    EXPECT_EQ(expected, colours.GetAllText());
}

TEST(TextEnum_GetAllValues, ReturnsEveryValueInOrder)
{
    const ColourText colours;

    const std::list<Colour> expected{ Colour::Red, Colour::Green, Colour::Blue };

    EXPECT_EQ(expected, colours.GetAllValues());
}

TEST(TextEnum_GetAll, AreEmptyWhenNothingHasBeenRegistered)
{
    const TextEnum<Colour> empty;

    EXPECT_TRUE(empty.GetAllText().empty());
    EXPECT_TRUE(empty.GetAllValues().empty());
}

//------------------------------------------------------------------------------
// Defaulted template argument
//------------------------------------------------------------------------------

TEST(TextEnum_DefaultsToInt, MapsBothWays)
{
    const NumberText numbers;

    EXPECT_EQ("Two", numbers.GetText(2));
    EXPECT_EQ(1, numbers.GetValue("One"));
}
