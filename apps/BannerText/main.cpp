#include "Options.hpp"
#include "CommandLine.hpp"

#include <iostream>
#include <vector>

using namespace std;

//------------------------------------------------------------------------------
// main
int main(const int argc, char* argv[])
{
    Options options(argv[0]);

    // With no arguments at all there is no text to put in a banner, and the
    // bare "--message-text is required" that CLI11 prints for that reads as a
    // failure rather than as an invitation - it exits 106, which an IDE
    // reports as an abnormal exit. The run configuration the IDE generates for
    // this target passes no arguments, so this is the first thing anyone
    // running the app sees.
    if (argc <= 1)
    {
        cout << options.Application.help();
        return EXIT_SUCCESS;
    }

    // The command line is sorted into options and banner text first - see
    // CommandLine for why CLI11 cannot be handed argv directly.
    const CommandLine commandLine(options.Application, argc, argv);

    if (!commandLine.MissingValueOption.empty())
    {
        cerr << commandLine.MissingValueOption << ": requires a value" << endl;
        cerr << "Run with --help or -? for more information." << endl;
        return EXIT_FAILURE;
    }

    const auto arguments = commandLine.ToArguments();

    vector<const char*> parseArguments;
    parseArguments.reserve(arguments.size() + 1);
    parseArguments.push_back(argv[0]);
    for (const auto& argument : arguments)
    {
        parseArguments.push_back(argument.c_str());
    }

    CLI11_PARSE(options.Application, static_cast<int>(parseArguments.size()), parseArguments.data());

    for (const auto& line : options.Layout.GetLines(options.Text))
    {
        cout << line << std::endl;
    }

    return EXIT_SUCCESS;
}
