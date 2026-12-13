#pragma once

#include "CLI/CLI11.hpp"
#include <map>
#include <string>
#include <vector>

using namespace std;
using namespace CLI;

//------------------------------------------------------------------------------
// Turns a raw command line into one CLI11 can parse, deciding for itself what
// is an option and what is a line of banner text.
//
// Two things make this necessary, and both come from the command line this app
// is documented as accepting:
//
// 1. The documented option names are single dash and multi character: -ta,
//    -minl, -hlc. CLI11 cannot be given a name of that shape at all - a single
//    dash name must be one character, and add_option("-ta,...") throws - so
//    they are rewritten to their long equivalents before it sees them.
//
// 2. An argument that is not recognised is another line of the banner. It is
//    never an error and, more importantly, never silently swallowed. That is
//    what rules out single character short options here: while -t existed,
//    -ta was read as -t with the attached value "a", so
//        BannerText bob dave -ta Right
//    quietly printed three left aligned lines in an "aa" frame instead of two
//    right aligned ones in a "**" frame. Nothing warned, because as far as
//    CLI11 was concerned the command line was valid.
//
// Text is emitted after a -- marker, which is where CLI11 stops looking for
// options, so a line of banner text is free to start with a dash.
class CommandLine
{
private:
    // The documented single dash names, and the long option each one means.
    static const map<string, string>& Aliases()
    {
        static const map<string, string> aliases{
            { "-hlc",  "--header-line-char" },
            { "-hln",  "--header-line-count" },
            { "-flc",  "--footer-line-char" },
            { "-fln",  "--footer-line-count" },
            { "-tlc",  "--text-line-char" },
            { "-tpc",  "--title-prefix-count" },
            { "-tsc",  "--title-suffix-count" },
            { "-tpgs", "--title-prefix-gap-size" },
            { "-tsgs", "--title-suffix-gap-size" },
            { "-ta",   "--text-alignment" },
            { "-minl", "--min-total-length" },
            { "-maxl", "--max-total-length" },
            { "-!",    "--version" },
        };

        return aliases;
    }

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

        const auto name  = NameOf(argument);
        const auto alias = Aliases().find(name);

        const auto resolved = alias == Aliases().end()
            ? argument
            : alias->second + argument.substr(name.length());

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

            // An option written without an attached value takes the next
            // argument as its value, whatever that looks like: -tlc - sets the
            // line character to a dash. An argument that is itself an option
            // is left alone, so a value left off reads as the missing value it
            // is rather than consuming the option after it.
            const auto option = application.get_option_no_throw(NameOf(resolved));

            // get_expected_min, not get_type_size_max: CLI11 builds a flag by
            // calling expected(0) and leaving the type size alone, so -v and
            // -? report a type size of 1 and would be read as options waiting
            // for a value. It is the test CLI11 uses on itself to spot a flag.
            if (resolved.find('=') != string::npos || option->get_expected_min() == 0)
                continue;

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

    // The documented single dash name for a long option, for the help screen.
    static string AliasFor(const string& longName)
    {
        for (const auto& alias : Aliases())
        {
            if (alias.second == longName)
                return alias.first;
        }

        return {};
    }
};
