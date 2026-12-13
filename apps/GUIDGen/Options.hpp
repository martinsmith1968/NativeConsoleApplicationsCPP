#pragma once

#include "AppDetails.h"
#include "CLI/CLI11.hpp"
#include "src/EnumUtils.h"
#include "src/Strings.h"
#include "GuidFormat.hpp"
#include "Generators/GUIDGeneratorFactory.hpp"
#include <filesystem>
#include <limits>
#include <string>
#include <utility>
#include <vector>

using namespace std;
using namespace CLI;
using namespace DNX::Utilities;
using namespace AppDetails;

// Vectors of pairs rather than maps, because CLI11 renders the help text in the
// container's own order. A map sorts by name, which listed --case as
// {Lower,None,Upper} and --mode as {Kashmir,Standard} - alphabetical, and so
// unrelated to the order the enum declares or to which one is the default.
inline std::vector<std::pair<std::string, CaseConversionType>> CaseConversionTypeMap{
    { "None", CaseConversionType::None },
    { "Lower", CaseConversionType::LowerCase },
    { "Upper", CaseConversionType::UpperCase },
};

inline std::vector<std::pair<std::string, GUIDGenerationModeType>> GUIDGenerationModeTypeMap{
    { "Standard", GUIDGenerationModeType::Standard },
    { "Kashmir", GUIDGenerationModeType::Kashmir },
};

class Options
{
public:
    bool OutputHeader                     = true;
    unsigned int Count                    = 1;
    GUIDGenerationModeType GenerationMode = GUIDGenerationModeType::Standard;
    GuidFormat Formatting;

    static App Application;

    explicit Options(char* programName)
    {
        const auto configFileName = APP_NAME + ".config";

        const auto programPath = filesystem::path(programName).parent_path().string();

        // -h, as agreed, is not a help shortcut here. --help and -? are.
        Application.set_help_flag("--help", "Print this help message and exit");
        Application.set_help_all_flag("-?", "Print this help message and exit");
        Application.set_version_flag("-v,--version", APP_VERSION_HEADER + "\n" + APP_COPYRIGHT);

        // Beside the executable first, then the current directory - the same
        // two places BannerText looks. These transforms used to be commented
        // out, which left the config file findable only by its full path.
        Application.set_config("-@,--config", configFileName, "Stored config options file (TOML format)", false)
                   ->transform(CLI::FileOnDefaultPath(programPath, false))
                   ->transform(CLI::FileOnDefaultPath(".", false))
                   ;
        Application.option_defaults()
                   ->configurable(true)
                   ;

        Application.add_flag("-p,--output-header,!--no-header", this->OutputHeader, "Output the Application Header")
                   ->default_val(true);

        // A count, so one or more. This used to be CLI::PositiveNumber, which is
        // a range over doubles: `-n 0` was refused with "not in range
        // [4.94066e-324 - 1.79769e+308]". The readable message that used to sit
        // beside it was never printed either - check()'s second argument names
        // the validator, it is not the text of a failure - so the range is
        // stated in the values the option actually takes, and still shown in
        // help as POSITIVE rather than as both of its bounds.
        Application.add_option("-n,--number", this->Count, "The number of GUIDs to generate")
            ->check(CLI::Range(1u, (numeric_limits<unsigned int>::max)()).description("POSITIVE"));
        Application.add_option("-d,--delimiter", this->Formatting.Delimiter, "The delimiter between generated GUIDs");
        Application.add_option("-f,--format", this->Formatting.Format, "The format to use when displaying GUIDs. Use " + GuidFormat::PLACEHOLDER_GUID + " for the value and " + GuidFormat::PLACEHOLDER_INDEX + " for its position");
        Application.add_option("-c,--case", this->Formatting.CaseConversion, "Set the case of the generated value")
           ->transform(CLI::CheckedTransformer(CaseConversionTypeMap, CLI::ignore_case)
                           .description(DescribeValueMapping(CaseConversionTypeMap)));
        Application.add_option("-m,--mode", this->GenerationMode, "Define the generator algorithm to use")
           ->transform(CLI::CheckedTransformer(GUIDGenerationModeTypeMap, CLI::ignore_case)
                           .description(DescribeValueMapping(GUIDGenerationModeTypeMap)));
    }
};

App Options::Application = App
{
    APP_HEADER,
    APP_NAME
};
