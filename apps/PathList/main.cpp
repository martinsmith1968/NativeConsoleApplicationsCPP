#include "Options.hpp"
#include "DirectoriesSummary.hpp"

#include <iostream>

using namespace std;

//------------------------------------------------------------------------------
// Comparison key for a PATH entry, used only for duplicate detection.
//
// A trailing separator is not significant, and on Windows paths are
// case-insensitive, so "C:\Windows", "C:\Windows\" and "c:\windows" all name
// the same directory and have to count as duplicates of each other.
static string DirectoryKey(const string& directory)
{
    auto key = Strings::Trim(directory);

    const auto directorySeparator    = FileSystemSettings::Current.DIRECTORY_SEPARATOR;
    const auto altDirectorySeparator = FileSystemSettings::Current.ALT_DIRECTORY_SEPARATOR;

    while (key.length() > 1
        && (key.back() == directorySeparator || key.back() == altDirectorySeparator))
    {
        key.pop_back();
    }

#ifdef _WIN32
    key = Strings::ToLower(key);
#endif

    return key;
}

//------------------------------------------------------------------------------
// main
int main(const int argc, char* argv[])
{
    int returnCode = 0;

    Options options(argv[0]);
    CLI11_PARSE(options.Application, argc, argv);

    DirectoriesSummary summary;

    // Initialise
    if (options.OutputHeader)
    {
        cout << APP_HEADER << std::endl;
        cout << APP_COPYRIGHT << std::endl;
        cout << std::endl;
    }

    // Start
    const auto environmentVariableValue = std::getenv(options.EnvironmentVariableName.c_str());
    if (!environmentVariableValue)
    {
        cerr << std::endl << "ERROR: Environment variable: " << options.EnvironmentVariableName << " not found" << std::endl;
        return 2;
    }

    // keepEmpty: a blank entry such as the gap in "C:\a;;C:\b" is a real PATH
    // fault and is what --empty-indicator exists to flag, so it must survive
    // the split rather than being dropped.
    auto elements = Strings::SplitText(environmentVariableValue, options.PathSeparator, '\0', true);
    const auto elementCount = elements.size();
    const int indexPadSize = static_cast<int>(to_string(elementCount).size());

    // Normalised once up front so each entry can be counted against the rest.
    list<string> directoryKeys;
    for (const auto& element : elements)
    {
        directoryKeys.push_back(DirectoryKey(element));
    }

    if (elementCount > 0)
    {
        // Show All Directories
        auto index = 0;
        for (auto &element: elements)
        {
            ++index;

            char indicator = ' ';
            if (Strings::Trim(element).empty())
            {
                indicator = options.EmptyIndicator;
                summary.AddEmptyDirectory(element);
            }
            else if (options.CheckForDirectoryExists && !std::filesystem::is_directory(element))
            {
                indicator = options.NotExistsIndicator;
                summary.AddNonExistentDirectory(element);
            }
            else if (options.CheckForDuplicates
                && std::count(directoryKeys.begin(), directoryKeys.end(), DirectoryKey(element)) > 1)
            {
                indicator = options.DuplicateIndicator;
                summary.AddDuplicateDirectory(DirectoryKey(element));
            }

            cout << std::setfill(' ') << std::setw(indexPadSize) << index
                 << indicator
                 << element
                 << std::endl;
        }
    }

    // Summary
    const bool showSummary = (options.ShowSummaryType == Always)
            || (options.ShowSummaryType == Auto && summary.HasAlerts());
    if (showSummary)
    {
        cout << std::endl;
        cout << "Summary" << std::endl;

        const auto showAll = options.ShowSummaryType == Always;

        for (auto &summaryText : summary.SummaryMessages(showAll))
        {
            cout << summaryText << std::endl;
        }
    }

    if (summary.HasAlerts())
        returnCode = 1;

    return returnCode;
}
