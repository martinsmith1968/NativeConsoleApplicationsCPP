#include "Options.hpp"

#include <iostream>
#include <conio.h>
#include <ctime>
#include <thread>
#include <chrono>

using namespace std;

//------------------------------------------------------------------------------
// main
int main(const int argc, char* argv[])
{
    Options options;
    CLI11_PARSE(options.Application, argc, argv);

    // Start
    cout << options.Pause.PromptText();

    const auto startTime     = time(nullptr);
    const auto sleepDuration = chrono::duration<double, milli>(options.Pause.SleepMilliseconds);

    // do/while, so the keyboard is read at least once however short the timeout
    // is. Whether the clock says to carry on is PauseSettings::KeepWaiting; the
    // keypress is the only part that needs to be here.
    do
    {
        if (_kbhit())
        {
            _getch();
            break;
        }
        this_thread::sleep_for(sleepDuration);
    }
    while (options.Pause.KeepWaiting(startTime, time(nullptr)));

    cout << endl;

    return 0;
}
