#pragma once

#include "src/Strings.h"
#include <ctime>
#include <string>

using namespace std;
using namespace DNX::Utilities;

//------------------------------------------------------------------------------
// The pause the user asked for: what it says, how long it waits, and how often
// it looks at the keyboard while it does.
//
// Header only and free of CLI11, so the prompt and the timeout can be tested
// without an application around it. Options binds the command line onto one of
// these, and main does the part that needs a keyboard.
class PauseSettings
{
public:
    static inline const string PLACEHOLDER_TIMEOUT = "{timeout}";
    static inline const string PLACEHOLDER_SLEEP   = "{sleep}";

    string MessageText =
        "Press any key to continue (or wait " + PLACEHOLDER_TIMEOUT + " seconds) . . . ";

    int TimeoutSeconds    = 30;
    int SleepMilliseconds = 200;

    //--------------------------------------------------------------------------
    // The prompt, with what it says about itself filled in. Every occurrence of
    // each placeholder is replaced, so a message can use one twice.
    //
    // Both are matched without regard to case, which is why the default text
    // and the help text can write them in lower case while the constants above
    // are the one spelling either has to agree with.
    [[nodiscard]] string PromptText() const
    {
        const auto withTimeout = Strings::Replace(MessageText, PLACEHOLDER_TIMEOUT, to_string(TimeoutSeconds), false);

        return Strings::Replace(withTimeout, PLACEHOLDER_SLEEP, to_string(SleepMilliseconds), false);
    }

    //--------------------------------------------------------------------------
    // Whether the wait carries on, given when it started and what the time is
    // now. A keypress is main's business; this is only the clock.
    //
    // A timeout of 0 means there is no timeout: nothing but a keypress ends the
    // wait. That is what the loop condition has always said - with an
    // `|| TimeoutSeconds == 0` and no comment - and it is the one surprising
    // thing about the application, so it is stated here and held to by a test.
    [[nodiscard]] bool KeepWaiting(const time_t startTime, const time_t now) const
    {
        if (TimeoutSeconds == 0)
            return true;

        return now < startTime + TimeoutSeconds;
    }
};
