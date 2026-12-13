#include <gtest/gtest.h>

#include "src/EnumUtils.h"

#include <list>
#include <string>
#include <utility>
#include <vector>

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

//------------------------------------------------------------------------------
// DescribeValueMapping
//
// What a command line option shows for the set of values it accepts. The shape
// is CLI11's, because it replaces what CLI11 would have generated for the same
// mapping: the names with their values, then the values on their own.
//------------------------------------------------------------------------------

namespace
{
    enum Alignment
    {
        Left = 0,
        Right,
        Center,
    };
}

TEST(DescribeValueMapping, NamesEachValueInTheOrderGiven)
{
    const std::vector<std::pair<std::string, Alignment>> mapping{
        { "Left", Left },
        { "Right", Right },
        { "Center", Center },
    };

    EXPECT_EQ("value in {Left->0,Right->1,Center->2} OR {0,1,2}",
              DescribeValueMapping(mapping));
}

// The order is the mapping's own, not the values' - that is the whole reason
// these mappings are vectors rather than maps.
TEST(DescribeValueMapping, KeepsTheMappingsOrderRatherThanSorting)
{
    const std::vector<std::pair<std::string, Alignment>> mapping{
        { "Center", Center },
        { "Left", Left },
    };

    EXPECT_EQ("value in {Center->2,Left->0} OR {2,0}",
              DescribeValueMapping(mapping));
}

// The case this exists for. CLI11 would render both spellings as entries of
// their own and list 2 twice in the values.
TEST(DescribeValueMapping, JoinsTwoNamesForOneValue)
{
    const std::vector<std::pair<std::string, Alignment>> mapping{
        { "Left", Left },
        { "Right", Right },
        { "Center", Center },
        { "Centre", Center },
    };

    EXPECT_EQ("value in {Left->0,Right->1,Center,Centre->2} OR {0,1,2}",
              DescribeValueMapping(mapping));
}

TEST(DescribeValueMapping, JoinsEveryNameForOneValue)
{
    const std::vector<std::pair<std::string, Alignment>> mapping{
        { "Center", Center },
        { "Centre", Center },
        { "Middle", Center },
    };

    EXPECT_EQ("value in {Center,Centre,Middle->2} OR {2}",
              DescribeValueMapping(mapping));
}

// A value is listed where it is first named, so a repeat later in the mapping
// joins the entry already there rather than adding one at the end.
TEST(DescribeValueMapping, GroupsNamesThatAreNotAdjacent)
{
    const std::vector<std::pair<std::string, Alignment>> mapping{
        { "Center", Center },
        { "Left", Left },
        { "Centre", Center },
    };

    EXPECT_EQ("value in {Center,Centre->2,Left->0} OR {2,0}",
              DescribeValueMapping(mapping));
}

// The separator between two names for the one value is the caller's, for where
// the grouping wants to stand out from the entries around it.
TEST(DescribeValueMapping, TakesTheSeparatorBetweenNames)
{
    const std::vector<std::pair<std::string, Alignment>> mapping{
        { "Left", Left },
        { "Center", Center },
        { "Centre", Center },
    };

    EXPECT_EQ("value in {Left->0,Center/Centre->2} OR {0,2}",
              DescribeValueMapping(mapping, "/"));
    EXPECT_EQ("value in {Left->0,Center or Centre->2} OR {0,2}",
              DescribeValueMapping(mapping, " or "));
}

// It separates names, and nothing else: an entry that has only one name never
// sees it, and the entries are divided by a comma whatever it is.
TEST(DescribeValueMapping, LeavesTheRestOfTheListAlone)
{
    const std::vector<std::pair<std::string, Alignment>> mapping{
        { "Left", Left },
        { "Right", Right },
    };

    EXPECT_EQ("value in {Left->0,Right->1} OR {0,1}",
              DescribeValueMapping(mapping, "/"));
}

TEST(DescribeValueMapping, DescribesASingleValue)
{
    const std::vector<std::pair<std::string, Alignment>> mapping{
        { "Left", Left },
    };

    EXPECT_EQ("value in {Left->0} OR {0}", DescribeValueMapping(mapping));
}

TEST(DescribeValueMapping, DescribesAnEmptyMapping)
{
    const std::vector<std::pair<std::string, Alignment>> mapping;

    EXPECT_EQ("value in {} OR {}", DescribeValueMapping(mapping));
}
