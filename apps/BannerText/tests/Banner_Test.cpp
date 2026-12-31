#include <gtest/gtest.h>

#include "Banner.hpp"
#include "src/Strings.h"

#include <list>
#include <string>

using namespace std;
using namespace DNX::Utilities;

namespace
{
    // The whole banner as one string, so an expectation reads the way the
    // output looks.
    string RenderLines(const Banner& banner, const list<string>& textLines)
    {
        return Strings::JoinText(banner.GetLines(textLines), "\n");
    }

    string Render(const Banner& banner, const string& text)
    {
        return RenderLines(banner, list<string>{ text });
    }

    string TextLineOf(const Banner& banner, const string& text)
    {
        const auto lines = banner.GetLines(text);
        return *next(lines.begin());
    }
}

//------------------------------------------------------------------------------
// The example in .docs/BannerText.md, which is what the defaults exist to
// produce.
TEST(Banner_Defaults, ProduceTheDocumentedBanner)
{
    const Banner banner;

    EXPECT_EQ(
        "*******************\n"
        "**  Hello World  **\n"
        "*******************",
        Render(banner, "Hello World"));
}

TEST(Banner_MinTotalLength, WidensEveryLineToThatLength)
{
    Banner banner;
    banner.MinTotalLength = 80;

    const auto lines = banner.GetLines("Hello World");

    ASSERT_EQ(3u, lines.size());
    for (const auto& line : lines)
    {
        EXPECT_EQ(80u, line.length());
    }
}

TEST(Banner_MinTotalLength, ShorterThanTheTextIsIgnored)
{
    Banner banner;
    banner.MinTotalLength = 4;

    EXPECT_EQ(
        "*******************\n"
        "**  Hello World  **\n"
        "*******************",
        Render(banner, "Hello World"));
}

TEST(Banner_TextAlignment, LeftPadsOnTheRight)
{
    Banner banner;
    banner.MinTotalLength = 80;

    // 2 prefix + 2 gap, then the text, then the 61 characters it does not
    // fill, then 2 gap + 2 suffix.
    EXPECT_EQ("**" + string(2, ' ') + "Hello World" + string(61 + 2, ' ') + "**",
              TextLineOf(banner, "Hello World"));
}

TEST(Banner_TextAlignment, RightPadsOnTheLeft)
{
    Banner banner;
    banner.MinTotalLength = 80;
    banner.TextAlignment  = Right;

    EXPECT_EQ("**" + string(2 + 61, ' ') + "Hello World" + string(2, ' ') + "**",
              TextLineOf(banner, "Hello World"));
}

TEST(Banner_TextAlignment, CenterPutsTheOddSpaceOnTheRight)
{
    Banner banner;
    banner.MinTotalLength = 80;
    banner.TextAlignment  = Center;

    // A 72 character text area holding 11 characters leaves 61 - an odd
    // number, so 30 go to the left and 31 to the right.
    EXPECT_EQ("**" + string(2 + 30, ' ') + "Hello World" + string(31 + 2, ' ') + "**",
              TextLineOf(banner, "Hello World"));
}

TEST(Banner_MaxTotalLength, TruncatesTheText)
{
    Banner banner;
    banner.MaxTotalLength = 10;

    EXPECT_EQ(
        "**********\n"
        "**  He  **\n"
        "**********",
        Render(banner, "Hello World"));
}

TEST(Banner_MaxTotalLength, NeverNarrowerThanTheDecorationItself)
{
    Banner banner;
    banner.MaxTotalLength = 2;

    // 8 characters of prefix, suffix and gaps cannot be squeezed into 2, and
    // trying to would make the text area a negative width. The decoration wins
    // and the text is left with nothing.
    EXPECT_EQ(
        "********\n"
        "**    **\n"
        "********",
        Render(banner, "Hello World"));
}

TEST(Banner_MaxTotalLength, ZeroMeansNoLimit)
{
    Banner banner;
    banner.MaxTotalLength = 0;

    EXPECT_EQ(19u, TextLineOf(banner, "Hello World").length());
}

TEST(Banner_LineCounts, ControlHeaderAndFooterSeparately)
{
    Banner banner;
    banner.HeaderLineCount = 2;
    banner.FooterLineCount = 0;

    EXPECT_EQ(
        "**********\n"
        "**********\n"
        "**  Hi  **",
        Render(banner, "Hi"));
}

TEST(Banner_LineCounts, ZeroLeavesOnlyTheText)
{
    Banner banner;
    banner.HeaderLineCount = 0;
    banner.FooterLineCount = 0;

    EXPECT_EQ("**  Hi  **", Render(banner, "Hi"));
}

TEST(Banner_Characters, AreIndependentPerLineType)
{
    Banner banner;
    banner.HeaderLineChar = '=';
    banner.FooterLineChar = '-';
    banner.TextLineChar   = '|';

    EXPECT_EQ(
        "==========\n"
        "||  Hi  ||\n"
        "----------",
        Render(banner, "Hi"));
}

TEST(Banner_Decoration, CanBeRemovedEntirely)
{
    Banner banner;
    banner.HeaderLineCount    = 0;
    banner.FooterLineCount    = 0;
    banner.TitlePrefixCount   = 0;
    banner.TitleSuffixCount   = 0;
    banner.TitlePrefixGapSize = 0;
    banner.TitleSuffixGapSize = 0;

    EXPECT_EQ("Plain text", Render(banner, "Plain text"));
}

TEST(Banner_Decoration, GapsApplyWithoutAPrefixCharacter)
{
    Banner banner;
    banner.TitlePrefixCount   = 0;
    banner.TitleSuffixCount   = 0;
    banner.TitlePrefixGapSize = 3;
    banner.TitleSuffixGapSize = 3;

    // 3 gap + 2 text + 3 gap, with no prefix or suffix character: 8 wide.
    EXPECT_EQ(
        "********\n"
        "   Hi   \n"
        "********",
        Render(banner, "Hi"));
}

//------------------------------------------------------------------------------
// Multiple lines
TEST(Banner_MultipleTextLines, AllShareTheWidthOfTheLongest)
{
    const Banner banner;

    EXPECT_EQ(
        "***************\n"
        "**  One      **\n"
        "**  Three    **\n"
        "**  Hundred  **\n"
        "***************",
        RenderLines(banner, { "One", "Three", "Hundred" }));
}

TEST(Banner_MultipleTextLines, AreEachAligned)
{
    Banner banner;
    banner.TextAlignment = Right;

    EXPECT_EQ(
        "***************\n"
        "**      One  **\n"
        "**  Hundred  **\n"
        "***************",
        RenderLines(banner, { "One", "Hundred" }));
}

TEST(Banner_MultipleTextLines, EmbeddedNewlinesStartANewLine)
{
    const Banner banner;

    // Printing a value containing a newline as one line would run straight
    // through the suffix and leave the banner open, so it is split instead -
    // and a quoted multi-line argument then matches repeated arguments.
    EXPECT_EQ(RenderLines(banner, { "One", "Two" }), Render(banner, "One\nTwo"));
    EXPECT_EQ(RenderLines(banner, { "One", "Two" }), Render(banner, "One\r\nTwo"));
}

TEST(Banner_MultipleTextLines, BlankLinesAreKept)
{
    const Banner banner;

    EXPECT_EQ(
        "*********\n"
        "**  A  **\n"
        "**     **\n"
        "**  B  **\n"
        "*********",
        RenderLines(banner, { "A", "", "B" }));
}

TEST(Banner_EmptyText, LeavesTheDecorationAlone)
{
    const Banner banner;

    EXPECT_EQ(
        "********\n"
        "**    **\n"
        "********",
        Render(banner, ""));
}

TEST(Banner_EmptyText, StillHonoursMinTotalLength)
{
    Banner banner;
    banner.MinTotalLength = 20;

    // The whole 12 character text area is empty, inside the 2 gap and 2 prefix
    // characters on each side.
    EXPECT_EQ(
        "********************\n"
        + ("**" + string(16, ' ') + "**") + "\n"
        + "********************",
        Render(banner, ""));
}
