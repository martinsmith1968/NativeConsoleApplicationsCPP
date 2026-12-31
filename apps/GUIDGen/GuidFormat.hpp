#pragma once

#include "src/Strings.h"
#include <string>

using namespace std;
using namespace DNX::Utilities;

enum CaseConversionType
{
    None = 0,
    LowerCase,
    UpperCase
};

//------------------------------------------------------------------------------
// How a generated GUID is written out: the text it sits in, the case it is
// shown in, and what separates one from the next.
//
// Header only and free of CLI11, so what the user sees can be tested without an
// application around it. Options binds the command line onto one of these.
class GuidFormat
{
public:
    static inline const string PLACEHOLDER_GUID  = "{GUID}";
    static inline const string PLACEHOLDER_INDEX = "{INDEX}";

    CaseConversionType CaseConversion = CaseConversionType::None;

    // One GUID per line by default. A lone newline, because stdout is a text
    // stream and supplies the platform's line ending itself - see DelimiterText().
    string Delimiter = "\n";
    string Format    = PLACEHOLDER_GUID;

    //--------------------------------------------------------------------------
    // The delimiter as it should actually be written to stdout.
    //
    // stdout is a text stream, so it expands each newline to the platform's own
    // line ending on the way out. A delimiter carrying its own carriage return
    // is therefore emitted twice over, which is how "\r\n" became "\r\r\n". The
    // default no longer does that, but --delimiter and the config file can both
    // still supply one, so a carriage return is folded into the newline it
    // belongs to here rather than being trusted never to turn up.
    [[nodiscard]] string DelimiterText() const
    {
        const auto normalised = Strings::Replace(Delimiter, "\r\n", "\n");
        return Strings::Replace(normalised, "\r", "\n");
    }

    //--------------------------------------------------------------------------
    // One generated GUID, as the user asked to see it. Every occurrence of each
    // placeholder is replaced, so a format can use one twice.
    [[nodiscard]] string FormatGUID(const string& guidText, const int index) const
    {
        auto value = Format;
        value = Strings::Replace(value, PLACEHOLDER_GUID, ConvertCase(guidText));
        value = Strings::Replace(value, PLACEHOLDER_INDEX, to_string(index));
        return value;
    }

private:
    [[nodiscard]] string ConvertCase(const string& value) const
    {
        switch (CaseConversion)
        {
            case LowerCase:
                return Strings::ToLower(value);
            case UpperCase:
                return Strings::ToUpper(value);
            default:
                return value;
        }
    }
};
