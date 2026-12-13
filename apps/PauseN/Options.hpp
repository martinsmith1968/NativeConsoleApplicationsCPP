#pragma once

#include "AppDetails.h"
#include "CLI/CLI11.hpp"
#include "PauseSettings.hpp"
#include <string>

using namespace std;
using namespace CLI;
using namespace DNX::Utilities;
using namespace AppDetails;

class Options
{
public:
    PauseSettings Pause;

    static App Application;

    Options()
    {
        // -h, as agreed, is not a help shortcut here. --help and -? are.
        Application.set_help_flag("--help", "Print this help message and exit");
        Application.set_help_all_flag("-?", "Print this help message and exit");
        Application.set_version_flag("-v,--version", APP_VERSION_HEADER + "\n" + APP_COPYRIGHT);

        Application.add_option("-m,--message-text", this->Pause.MessageText, "The text to Display (Use " + PauseSettings::PLACEHOLDER_TIMEOUT + " and " + PauseSettings::PLACEHOLDER_SLEEP + " for dynamic values)");
        Application.add_option("-t,--timeout", this->Pause.TimeoutSeconds, "The timeout to wait for in seconds (0 to wait for a keypress alone)");
        Application.add_option("-s,--sleep", this->Pause.SleepMilliseconds, "The time to sleep between checks in milliseconds");
    }
};

App Options::Application = App
{
    APP_HEADER,
    APP_NAME
};
