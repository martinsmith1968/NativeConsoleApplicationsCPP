#pragma once

#include "src/Strings.h"
#include <algorithm>
#include <list>
#include <string>

using namespace std;
using namespace DNX::Utilities;

enum TextAlignmentType
{
    Left = 0,
    Right,
    Center,
};

//------------------------------------------------------------------------------
// The shape of a banner, and the lines it renders to.
//
// Everything here is a plain value with a default that reproduces the
// documented output for `BannerText "Hello World"`, so the rendering can be
// exercised without a command line.
class Banner
{
private:
    //--------------------------------------------------------------------------
    // Every text line, with each embedded newline starting a new one.
    //
    // A banner is a block of fixed width lines, so a value carrying a newline
    // cannot be printed as one line - it would run straight through the suffix
    // and leave the banner open. Splitting here means a quoted multi-line
    // argument and repeated --message-text options produce the same output.
    static list<string> SplitTextLines(const list<string>& textLines)
    {
        list<string> lines;

        for (const auto& text : textLines)
        {
            for (const auto& line : Strings::SplitText(text, '\n', '\r', true))
            {
                lines.push_back(line);
            }
        }

        return lines;
    }

    static size_t GetLongestLength(const list<string>& textLines)
    {
        size_t longest = 0;

        for (const auto& text : textLines)
        {
            longest = max(longest, text.length());
        }

        return longest;
    }

    //--------------------------------------------------------------------------
    // The width every line of the banner is drawn to.
    //
    // The natural width - the longest text plus its prefix, suffix and gaps -
    // is only a starting point: --min-total-length widens it and
    // --max-total-length caps it. The cap is never allowed below the
    // decoration itself, otherwise the text area would be a negative width,
    // which as a size_t is an enormous positive one.
    [[nodiscard]] size_t GetTotalLength(const size_t naturalLength, const size_t decorationLength) const
    {
        auto totalLength = max(naturalLength, static_cast<size_t>(MinTotalLength));

        if (MaxTotalLength > 0)
            totalLength = min(totalLength, max(static_cast<size_t>(MaxTotalLength), decorationLength));

        return totalLength;
    }

    //--------------------------------------------------------------------------
    // The space to the left of the text within the text area.
    //
    // Center puts the odd character on the right, so "Hello World" in a 72
    // character area is preceded by 30 spaces and followed by 31.
    [[nodiscard]] size_t GetLeftPadding(const size_t padding) const
    {
        switch (TextAlignment)
        {
            case Right:
                return padding;
            case Center:
                return padding / 2;
            default:
                return 0;
        }
    }

public:
    char HeaderLineChar  = '*';
    int  HeaderLineCount = 1;
    char FooterLineChar  = '*';
    int  FooterLineCount = 1;
    char TextLineChar    = '*';
    int  TitlePrefixCount   = 2;
    int  TitleSuffixCount   = 2;
    int  TitlePrefixGapSize = 2;
    int  TitleSuffixGapSize = 2;
    TextAlignmentType TextAlignment = Left;
    int  MinTotalLength = 0;
    int  MaxTotalLength = 0;

    [[nodiscard]] list<string> GetLines(const list<string>& textLines) const
    {
        const auto prefix    = string(static_cast<size_t>(TitlePrefixCount), TextLineChar);
        const auto suffix    = string(static_cast<size_t>(TitleSuffixCount), TextLineChar);
        const auto prefixGap = string(static_cast<size_t>(TitlePrefixGapSize), ' ');
        const auto suffixGap = string(static_cast<size_t>(TitleSuffixGapSize), ' ');

        const auto textLinesToShow  = SplitTextLines(textLines);
        const auto decorationLength = prefix.length() + prefixGap.length() + suffixGap.length() + suffix.length();
        const auto totalLength      = GetTotalLength(decorationLength + GetLongestLength(textLinesToShow), decorationLength);
        const auto textAreaLength   = totalLength - decorationLength;

        list<string> lines;

        for (auto index = 0; index < HeaderLineCount; ++index)
            lines.push_back(string(totalLength, HeaderLineChar));

        for (const auto& text : textLinesToShow)
        {
            // Truncated rather than wrapped: each value is its own line, and
            // --max-total-length is a promise about the width of every line
            // the banner prints.
            const auto displayText = Strings::Left(text, textAreaLength);

            const auto padding  = textAreaLength - displayText.length();
            const auto padLeft  = GetLeftPadding(padding);
            const auto padRight = padding - padLeft;

            lines.push_back(
                prefix
                + prefixGap
                + string(padLeft, ' ')
                + displayText
                + string(padRight, ' ')
                + suffixGap
                + suffix
            );
        }

        for (auto index = 0; index < FooterLineCount; ++index)
            lines.push_back(string(totalLength, FooterLineChar));

        return lines;
    }

    // Convenience for the single line case, which is most of them.
    [[nodiscard]] list<string> GetLines(const string& text) const
    {
        return GetLines(list<string>{ text });
    }
};
