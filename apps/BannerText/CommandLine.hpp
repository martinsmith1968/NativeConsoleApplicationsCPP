#pragma once

#include "CLI/CLI11.hpp"
#include <string>
#include <vector>

using namespace std;
using namespace CLI;

//------------------------------------------------------------------------------
// Sorts a raw command line into the options CLI11 understands and the lines of
// banner text, which is everything else.
//
// An argument that is not a recognised option is another line of the banner.
// It is never an error and, more importantly, never silently swallowed - which
// it was: while a single character -t option existed, -ta was read as -t with
// the attached value "a", so
//     BannerText bob dave -ta Right
// quietly printed three left aligned lines in an "aa" frame instead of two
// right aligned ones in a "**" frame. Nothing warned, because as far as CLI11
// was concerned the command line was valid. Options now carry their documented
// single dash names, so there is no single character option for one of them to
// be mistaken for - see Options, and allow_non_standard_option_names.
//
// Text is emitted after a -- marker, which is where CLI11 stops looking for
// options, so a line of banner text is free to start with a dash.
class CommandLine
{
private:
    // The name part of "--name=value", or the whole argument.
    static string NameOf(const string& argument)
    {
        const auto separator = argument.find('=');

        return separator == string::npos
            ? argument
            : argument.substr(0, separator);
    }

    // "-5" and "-" are values for the option before them, not options.
    static bool IsNumeric(const string& argument)
    {
        return argument.find_first_not_of("+-.0123456789") == string::npos;
    }

    static bool LooksLikeOption(const string& argument)
    {
        return argument.length() > 1
            && argument.front() == '-'
            && !IsNumeric(argument);
    }

    // The argument as CLI11 knows it, or empty if CLI11 does not know it.
    static string Resolve(const App& application, const string& argument)
    {
        if (!LooksLikeOption(argument))
            return {};

        // The one documented name CLI11 cannot be given, with or without
        // non-standard option names: it rejects '!' as the first character of
        // a name outright - valid_first_char requires a character above 33,
        // and '!' is 33 - so this one is still rewritten.
        const auto resolved = argument == "-!"
            ? string{ "--version" }
            : argument;

        return application.get_option_no_throw(NameOf(resolved)) == nullptr
            ? string{}
            : resolved;
    }

public:
    vector<string> OptionArguments;
    vector<string> TextArguments;

    // The first option given without the value it needs, if any. Reported
    // before parsing rather than left to CLI11: the text is passed to it after
    // a -- marker, and an option still waiting for a value would take that
    // marker as the value and complain that "--" is not a number.
    string MissingValueOption;

    CommandLine(const App& application, const int argc, const char* const* argv)
    {
        for (auto index = 1; index < argc; ++index)
        {
            const string argument = argv[index];
            const auto   resolved = Resolve(application, argument);

            if (resolved.empty())
            {
                TextArguments.push_back(argument);
                continue;
            }

            OptionArguments.push_back(resolved);

            const auto option = application.get_option_no_throw(NameOf(resolved));

            // get_expected_min, not get_type_size_max: CLI11 builds a flag by
            // calling expected(0) and leaving the type size alone, so -v and
            // -? report a type size of 1 and would be read as options waiting
            // for a value. It is the test CLI11 uses on itself to spot a flag.
            if (resolved.find('=') != string::npos || option->get_expected_min() == 0)
                continue;

            // An option written without an attached value takes the next
            // argument as its value, whatever that looks like: -tlc - sets the
            // line character to a dash. An argument that is itself an option
            // is left alone, so a value left off reads as the missing value it
            // is rather than consuming the option after it.
            if (index + 1 < argc && !LooksLikeOption(argv[index + 1]))
            {
                ++index;
                OptionArguments.emplace_back(argv[index]);
            }
            else if (MissingValueOption.empty())
            {
                MissingValueOption = NameOf(resolved);
            }
        }
    }

    // The command line as CLI11 should see it: the options it understands,
    // then everything else as positional text.
    [[nodiscard]] vector<string> ToArguments() const
    {
        auto arguments = OptionArguments;

        if (!TextArguments.empty())
        {
            arguments.emplace_back("--");
            arguments.insert(arguments.end(), TextArguments.begin(), TextArguments.end());
        }

        return arguments;
    }
};
