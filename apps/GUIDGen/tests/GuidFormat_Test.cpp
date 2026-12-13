#include <gtest/gtest.h>

#include "GuidFormat.hpp"
#include "src/Strings.h"

#include <string>

using namespace std;

namespace
{
    // A GUID of the right shape with no randomness in it: what the formatting
    // does to a value is all that is under test here.
    const string SampleGuid = "0f14d0ab-9605-4a62-a9e4-5ed26688389b";
}

//------------------------------------------------------------------------------
// The defaults, which are what `GUIDGen` on its own produces.
TEST(GuidFormat_Defaults, ShowTheValueOnItsOwn)
{
    const GuidFormat format;

    EXPECT_EQ(SampleGuid, format.FormatGUID(SampleGuid, 1));
}

TEST(GuidFormat_Defaults, SeparateOneValueFromTheNextWithANewline)
{
    const GuidFormat format;

    EXPECT_EQ("\n", format.DelimiterText());
}

//------------------------------------------------------------------------------
// --case
TEST(GuidFormat_Case, LeavesTheValueAsGeneratedByDefault)
{
    GuidFormat format;

    EXPECT_EQ(SampleGuid, format.FormatGUID(SampleGuid, 1));
}

TEST(GuidFormat_Case, UpperCasesTheValue)
{
    GuidFormat format;
    format.CaseConversion = CaseConversionType::UpperCase;

    EXPECT_EQ("0F14D0AB-9605-4A62-A9E4-5ED26688389B", format.FormatGUID(SampleGuid, 1));
}

TEST(GuidFormat_Case, LowerCasesTheValue)
{
    GuidFormat format;
    format.CaseConversion = CaseConversionType::LowerCase;

    EXPECT_EQ(SampleGuid, format.FormatGUID(Strings::ToUpper(SampleGuid), 1));
}

// The case applies to the generated value, not to the text the user wrapped it
// in - upper casing a SQL statement around the GUID is not what -c Upper means.
TEST(GuidFormat_Case, LeavesTheRestOfTheFormatAlone)
{
    GuidFormat format;
    format.Format         = "insert {GUID}";
    format.CaseConversion = CaseConversionType::UpperCase;

    EXPECT_EQ("insert 0F14D0AB-9605-4A62-A9E4-5ED26688389B", format.FormatGUID(SampleGuid, 1));
}

//------------------------------------------------------------------------------
// --format
TEST(GuidFormat_Format, ReplacesTheIndexPlaceholder)
{
    GuidFormat format;
    format.Format = "{INDEX}: {GUID}";

    EXPECT_EQ("7: " + SampleGuid, format.FormatGUID(SampleGuid, 7));
}

TEST(GuidFormat_Format, ReplacesEveryOccurrenceOfAPlaceholder)
{
    GuidFormat format;
    format.Format = "{INDEX} {GUID} {GUID} {INDEX}";

    EXPECT_EQ("2 " + SampleGuid + " " + SampleGuid + " 2", format.FormatGUID(SampleGuid, 2));
}

TEST(GuidFormat_Format, LeavesAFormatWithNoPlaceholderAlone)
{
    GuidFormat format;
    format.Format = "no placeholder here";

    EXPECT_EQ("no placeholder here", format.FormatGUID(SampleGuid, 1));
}

//------------------------------------------------------------------------------
// --delimiter
//
// stdout turns each newline into the platform's own line ending, so a delimiter
// that carries a carriage return of its own is written twice over - "\r\n"
// became "\r\r\n". The default cannot do that any more, but --delimiter and the
// config file can both still supply one.
TEST(GuidFormat_Delimiter, FoldsACarriageReturnAndNewlineIntoTheNewline)
{
    GuidFormat format;
    format.Delimiter = "\r\n";

    EXPECT_EQ("\n", format.DelimiterText());
}

TEST(GuidFormat_Delimiter, FoldsALoneCarriageReturnIntoANewline)
{
    GuidFormat format;
    format.Delimiter = "\r";

    EXPECT_EQ("\n", format.DelimiterText());
}

TEST(GuidFormat_Delimiter, LeavesAnythingElseAsGiven)
{
    GuidFormat format;
    format.Delimiter = ", ";

    EXPECT_EQ(", ", format.DelimiterText());
}
