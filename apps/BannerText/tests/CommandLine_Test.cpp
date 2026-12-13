#include <gtest/gtest.h>

#include "CommandLine.hpp"

#include <list>
#include <string>
#include <vector>

using namespace std;

namespace
{
    // A command line shaped like BannerText's, built here rather than through
    // Options so the test needs neither CLI11 wiring it does not exercise nor
    // the app's generated AppDetails.h.
    class TestCommandLine
    {
    public:
        App          Application{ "A test command line", "test" };
        list<string> Text;
        string       TextAlignment;
        char         TextLineChar  = '*';
        int          MinTotalLength = 0;

        TestCommandLine()
        {
            Application.set_help_all_flag("-?", "Print this help message and exit");
            Application.set_version_flag("-v,--version", "1.0");

            Application.add_option("message-text,--message-text", Text, "The Text to display")
                       ->required();
            Application.add_option("--text-alignment", TextAlignment, "Alignment");
            Application.add_option("--text-line-char", TextLineChar, "Text line character");
            Application.add_option("--min-total-length", MinTotalLength, "Minimum length");
        }

        [[nodiscard]] CommandLine Split(const vector<string>& arguments) const
        {
            vector<const char*> argv;
            argv.push_back("test");
            for (const auto& argument : arguments)
            {
                argv.push_back(argument.c_str());
            }

            return CommandLine(Application, static_cast<int>(argv.size()), argv.data());
        }
    };
}

//------------------------------------------------------------------------------
// Flags take no value
//
// CLI11 builds a flag by calling expected(0) and leaving the type size at 1,
// so asking a flag for its type size says it wants a value - which made -v and
// -? report "requires a value" instead of printing anything.
TEST(CommandLine_Flags, AreNotWaitingForAValue)
{
    const TestCommandLine commandLine;

    for (const auto& flag : { "-v", "--version", "-?" })
    {
        const auto split = commandLine.Split({ flag });

        EXPECT_EQ("", split.MissingValueOption) << flag;
        EXPECT_EQ(vector<string>{ flag }, split.OptionArguments) << flag;
        EXPECT_TRUE(split.TextArguments.empty()) << flag;
    }
}

TEST(CommandLine_Options, TakeTheFollowingArgumentAsTheirValue)
{
    const auto split = TestCommandLine().Split({ "-minl", "80" });

    EXPECT_EQ("", split.MissingValueOption);
    EXPECT_EQ((vector<string>{ "--min-total-length", "80" }), split.OptionArguments);
}

TEST(CommandLine_Options, ReportAMissingValueRatherThanTakingTheNextOption)
{
    EXPECT_EQ("--min-total-length", TestCommandLine().Split({ "-minl" }).MissingValueOption);
    EXPECT_EQ("--min-total-length", TestCommandLine().Split({ "-minl", "-ta", "Left" }).MissingValueOption);
}

TEST(CommandLine_Options, WithAnAttachedValueTakeNothingFurther)
{
    const auto split = TestCommandLine().Split({ "--min-total-length=20", "Hi" });

    EXPECT_EQ("", split.MissingValueOption);
    EXPECT_EQ((vector<string>{ "--min-total-length=20" }), split.OptionArguments);
    EXPECT_EQ((vector<string>{ "Hi" }), split.TextArguments);
}

TEST(CommandLine_Options, TakeAValueThatIsItselfADash)
{
    // -tlc - sets the text line character to a dash, so a lone dash has to be
    // read as a value rather than as something option shaped.
    const auto split = TestCommandLine().Split({ "-tlc", "-" });

    EXPECT_EQ("", split.MissingValueOption);
    EXPECT_EQ((vector<string>{ "--text-line-char", "-" }), split.OptionArguments);
}

TEST(CommandLine_Options, TakeANegativeNumberAsAValue)
{
    const auto split = TestCommandLine().Split({ "-minl", "-5" });

    EXPECT_EQ("", split.MissingValueOption);
    EXPECT_EQ((vector<string>{ "--min-total-length", "-5" }), split.OptionArguments);
}

//------------------------------------------------------------------------------
// The documented single dash names
TEST(CommandLine_Aliases, BecomeTheirLongOption)
{
    const auto split = TestCommandLine().Split({ "bob", "dave", "-ta", "Right" });

    EXPECT_EQ((vector<string>{ "--text-alignment", "Right" }), split.OptionArguments);
    EXPECT_EQ((vector<string>{ "bob", "dave" }), split.TextArguments);
}

TEST(CommandLine_Aliases, KeepAnAttachedValue)
{
    EXPECT_EQ((vector<string>{ "--text-alignment=Right" }),
              TestCommandLine().Split({ "-ta=Right" }).OptionArguments);
}

TEST(CommandLine_Aliases, AreReportedForTheHelpScreen)
{
    EXPECT_EQ("-ta", CommandLine::AliasFor("--text-alignment"));
    EXPECT_EQ("-minl", CommandLine::AliasFor("--min-total-length"));
    EXPECT_EQ("", CommandLine::AliasFor("--no-such-option"));
}

//------------------------------------------------------------------------------
// Anything unrecognised
TEST(CommandLine_Unrecognised, BecomesText)
{
    const auto split = TestCommandLine().Split({ "bob", "--bogus", "-zz" });

    EXPECT_EQ("", split.MissingValueOption);
    EXPECT_TRUE(split.OptionArguments.empty());
    EXPECT_EQ((vector<string>{ "bob", "--bogus", "-zz" }), split.TextArguments);
}

TEST(CommandLine_Unrecognised, IsPassedAfterThePositionalMarker)
{
    // Without the marker, CLI11 would classify --bogus as an option it does
    // not know and refuse the whole command line.
    EXPECT_EQ((vector<string>{ "--text-alignment", "Right", "--", "bob", "--bogus" }),
              TestCommandLine().Split({ "bob", "-ta", "Right", "--bogus" }).ToArguments());
}

TEST(CommandLine_Unrecognised, NoMarkerIsAddedWhenThereIsNoText)
{
    EXPECT_EQ((vector<string>{ "--text-alignment", "Right" }),
              TestCommandLine().Split({ "-ta", "Right" }).ToArguments());
}
