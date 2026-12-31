#include "Options.hpp"
#include "Generators/GUIDGeneratorFactory.hpp"

#include <iostream>

using namespace std;

//------------------------------------------------------------------------------
// main
int main(const int argc, char* argv[])
{
    Options options(argv[0]);
    CLI11_PARSE(options.Application, argc, argv);

    // Initialise
    if (options.OutputHeader)
    {
        cout << APP_HEADER << std::endl;
        cout << APP_COPYRIGHT << std::endl;
        cout << std::endl;
    }

    // Start
    //
    // Both the generator and the system random source behind it report failure
    // by throwing, so one message here is better than the terminate() a stray
    // runtime_error would otherwise produce.
    try
    {
        const auto generator = GUIDGeneratorFactory::Create(options.GenerationMode);

        // --number is checked as a positive number, so there is always one to
        // generate; the delimiter goes between them, not after the last.
        for (unsigned int index = 1; index <= options.Count; ++index)
        {
            if (index > 1)
                cout << options.Formatting.DelimiterText();

            cout << options.Formatting.FormatGUID(generator->Generate(), static_cast<int>(index));
        }

        cout << std::endl;
    }
    catch (const std::exception& error)
    {
        cerr << std::endl << "ERROR: " << error.what() << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
