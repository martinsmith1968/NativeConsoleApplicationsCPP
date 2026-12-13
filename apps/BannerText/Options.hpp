#pragma once

#include "AppDetails.h"
#include "CLI/CLI11.hpp"
#include "src/Strings.h"
#include "Banner.hpp"
#include "CommandLine.hpp"
#include <filesystem>
#include <list>
#include <string>

using namespace std;
using namespace CLI;
using namespace DNX::Utilities;
using namespace AppDetails;

inline std::map<std::string, TextAlignmentType> TextAlignmentTypeMap{
    { "Left", TextAlignmentType::Left },
    { "Right", TextAlignmentType::Right },
    { "Center", TextAlignmentType::Center },
    { "Centre", TextAlignmentType::Center },
};

class Options
{
private:
    // Every option has a documented single dash name as well as its long one,
    // and CLI11 cannot hold a name of that shape - CommandLine rewrites them
    // on the way in. The help screen has to say so, or the documented name
    // looks unsupported, so the alias is read from the same map that resolves
    // it and the two cannot drift apart.
    template<typename T>
    Option* AddOption(const string& name, T& value, const string& description) const
    {
        const auto alias = CommandLine::AliasFor(name);

        return Application.add_option(
            name,
            value,
            alias.empty() ? description : "[" + alias + "] " + description);
    }

public:
    list<string> Text;
    Banner Layout;

    static App Application;

    explicit Options(char* programName)
    {
        const auto configFileName = APP_NAME + ".config";

        const auto programPath = filesystem::path(programName).parent_path().string();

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
        AddOption("message-text,--message-text", this->Text, "The Text to display (repeat for multiple lines)")
                   ->required();

        AddOption("--header-line-char", this->Layout.HeaderLineChar, "The character to use for header lines");
        AddOption("--header-line-count", this->Layout.HeaderLineCount, "The number of header lines to print")
                   ->check(CLI::NonNegativeNumber);
        AddOption("--footer-line-char", this->Layout.FooterLineChar, "The character to use for footer lines");
        AddOption("--footer-line-count", this->Layout.FooterLineCount, "The number of footer lines to print")
                   ->check(CLI::NonNegativeNumber);
        AddOption("--text-line-char", this->Layout.TextLineChar, "The character to use for text line prefix/suffix");
        AddOption("--title-prefix-count", this->Layout.TitlePrefixCount, "The number of prefix characters before the text")
                   ->check(CLI::NonNegativeNumber);
        AddOption("--title-suffix-count", this->Layout.TitleSuffixCount, "The number of suffix characters after the text")
                   ->check(CLI::NonNegativeNumber);
        AddOption("--title-prefix-gap-size", this->Layout.TitlePrefixGapSize, "The number of spaces between the prefix and the text")
                   ->check(CLI::NonNegativeNumber);
        AddOption("--title-suffix-gap-size", this->Layout.TitleSuffixGapSize, "The number of spaces between the text and the suffix")
                   ->check(CLI::NonNegativeNumber);
        AddOption("--text-alignment", this->Layout.TextAlignment, "The alignment of the text within the banner")
                   ->default_val(TextAlignmentType::Left)
                   ->transform(CLI::CheckedTransformer(TextAlignmentTypeMap, CLI::ignore_case));
        AddOption("--min-total-length", this->Layout.MinTotalLength, "The minimum total line length (0 for none)")
                   ->check(CLI::NonNegativeNumber);
        AddOption("--max-total-length", this->Layout.MaxTotalLength, "The maximum total line length (0 for none)")
                   ->check(CLI::NonNegativeNumber);
    }
};

App Options::Application = App
{
    APP_HEADER,
    APP_NAME
};
