#pragma once

#include "AppDetails.h"
#include "CLI/CLI11.hpp"
#include "src/EnumUtils.h"
#include "src/Strings.h"
#include "Banner.hpp"
#include "CommandLine.hpp"
#include <filesystem>
#include <list>
#include <string>
#include <utility>
#include <vector>

using namespace std;
using namespace CLI;
using namespace DNX::Utilities;
using namespace AppDetails;

// A vector of pairs rather than a map, so the help text lists these in the
// order they are written here. A map sorts by name, which listed them as
// {Center,Centre,Left,Right} - alphabetical, and so unrelated to the order the
// enum declares or to which one is the default. Center and Centre are both
// here deliberately, two spellings of the one value, and DescribeValueMapping
// is what joins them into the one entry rather than two.
inline std::vector<std::pair<std::string, TextAlignmentType>> TextAlignmentTypeMap{
    { "Left", TextAlignmentType::Left },
    { "Right", TextAlignmentType::Right },
    { "Center", TextAlignmentType::Center },
    { "Centre", TextAlignmentType::Center },
};

class Options
{
public:
    list<string> Text;
    Banner Layout;

    static App Application;

    explicit Options(char* programName)
    {
        const auto configFileName = APP_NAME + ".config";

        const auto programPath = filesystem::path(programName).parent_path().string();

        // The documented option names are single dash and multi character:
        // -ta, -minl, -hlc. CLI11 holds them as multi character short names
        // once this is on, and resolves them itself - it used to reject such a
        // name outright, so CommandLine had to rewrite each one to its long
        // form on the way in.
        Application.allow_non_standard_option_names();

        // -h has to go before -hlc and -hln can be added: CLI11 refuses a
        // multi character short name whose first character is already a single
        // character option, and throws OptionAlreadyAdded while constructing
        // the app. --help and -? both remain.
        Application.set_help_flag("--help", "Print this help message and exit");
        Application.set_help_all_flag("-?", "Print this help message and exit");

        Application.set_version_flag("-v,--version", APP_VERSION_HEADER + "\n" + APP_COPYRIGHT);

        Application.set_config("-@,--config", configFileName, "Stored config options file (TOML format)", false)
                   ->transform(CLI::FileOnDefaultPath(programPath, false))
                   ->transform(CLI::FileOnDefaultPath(".", false))
                   ;
        Application.option_defaults()
                   ->configurable(true)
                   ;

        // Repeatable: each value is one line of the banner, so
        // `BannerText "line one" "line two"` prints a two line banner. So is
        // anything else CommandLine could not recognise as an option.
        Application.add_option("message-text,--message-text", this->Text, "The Text to display (repeat for multiple lines)")
                   ->required();

        Application.add_option("-hlc,--header-line-char", this->Layout.HeaderLineChar, "The character to use for header lines");
        Application.add_option("-hln,--header-line-count", this->Layout.HeaderLineCount, "The number of header lines to print")
                   ->check(CLI::NonNegativeNumber);
        Application.add_option("-flc,--footer-line-char", this->Layout.FooterLineChar, "The character to use for footer lines");
        Application.add_option("-fln,--footer-line-count", this->Layout.FooterLineCount, "The number of footer lines to print")
                   ->check(CLI::NonNegativeNumber);
        Application.add_option("-tlc,--text-line-char", this->Layout.TextLineChar, "The character to use for text line prefix/suffix");
        Application.add_option("-tpc,--title-prefix-count", this->Layout.TitlePrefixCount, "The number of prefix characters before the text")
                   ->check(CLI::NonNegativeNumber);
        Application.add_option("-tsc,--title-suffix-count", this->Layout.TitleSuffixCount, "The number of suffix characters after the text")
                   ->check(CLI::NonNegativeNumber);
        Application.add_option("-tpgs,--title-prefix-gap-size", this->Layout.TitlePrefixGapSize, "The number of spaces between the prefix and the text")
                   ->check(CLI::NonNegativeNumber);
        Application.add_option("-tsgs,--title-suffix-gap-size", this->Layout.TitleSuffixGapSize, "The number of spaces between the text and the suffix")
                   ->check(CLI::NonNegativeNumber);
        Application.add_option("-ta,--text-alignment", this->Layout.TextAlignment, "The alignment of the text within the banner")
                   ->default_val(TextAlignmentType::Left)
                   ->transform(CLI::CheckedTransformer(TextAlignmentTypeMap, CLI::ignore_case)
                                   .description(DescribeValueMapping(TextAlignmentTypeMap)));
        Application.add_option("-minl,--min-total-length", this->Layout.MinTotalLength, "The minimum total line length (0 for none)")
                   ->check(CLI::NonNegativeNumber);
        Application.add_option("-maxl,--max-total-length", this->Layout.MaxTotalLength, "The maximum total line length (0 for none)")
                   ->check(CLI::NonNegativeNumber);
    }
};

App Options::Application = App
{
    APP_HEADER,
    APP_NAME
};
