# PauseN

## Overview

`pause` that gives up on its own. Prints a prompt, waits for a keypress, and
carries on anyway once the timeout runs out.

E.g

```cmd
PauseN
```

```text
Press any key to continue (or wait 30 seconds) . . .
```

Which is the whole point of it: a batch file can stop to be read without
stopping forever. Windows' own `pause` waits for a keypress and nothing else,
so a script that hits one unattended - from the Task Scheduler, from a build
step, from a double-clicked shortcut whose window nobody is watching - sits
there until someone finds it. `PauseN` prints the same kind of prompt and then
gets on with it.

There is no application header and no version banner: the prompt is the whole
output, because it is written to be read in the middle of somebody else's.

## How long it waits

`--timeout` is the number of seconds, and 30 is the default:

```cmd
PauseN -t 5
```

```text
Press any key to continue (or wait 5 seconds) . . .
```

`0` is the one value that does not mean what it looks like. It is not "do not
wait" - it is "wait with no timeout at all", and only a keypress ends it:

```cmd
PauseN -t 0 -m "Press a key when you are ready . . . "
```

A negative timeout is over before it starts. Neither is refused, so `-t 0` in
a script that meant `-t 1` waits for a keypress that is never coming.

The keyboard is read, then the clock, then the keyboard again, so the wait
always reads the keyboard at least once however short the timeout is.

`--sleep` is how long it waits between one look at the keyboard and the next,
in milliseconds, and defaults to 200. It is the difference between answering a
keypress instantly and not spinning a core while it waits; 200ms is below
what anyone notices. A smaller value answers sooner and costs more, and `0`
spins.

## What it says

`--message-text` replaces the prompt:

```cmd
PauseN -m "Carry on"
```

```text
Carry on
```

Two placeholders are filled in, as many times as each appears:

| Placeholder | Becomes                                  |
|-------------|------------------------------------------|
| `{timeout}` | `--timeout`, in seconds                  |
| `{sleep}`   | `--sleep`, in milliseconds               |

```cmd
PauseN -t 5 -s 50 -m "Waiting {timeout}s, checking every {sleep}ms"
```

```text
Waiting 5s, checking every 50ms
```

Neither is case sensitive, so `{TIMEOUT}` and `{timeout}` are the one
placeholder. Anything else in braces is text:

```cmd
PauseN -t 5 -m "{timout} seconds"
```

```text
{timout} seconds
```

Nothing warns about that, which is worth knowing - a mistyped placeholder
prints itself rather than failing.

The message is written exactly as it is given, with no newline of its own, so
the trailing spaces in the default prompt are deliberate: they are what puts
the cursor a little clear of the text. A newline is written after the wait
ends, whether it ended on a keypress or on the timeout.

## Options

| Short | Long             | Default                                           |
|-------|------------------|---------------------------------------------------|
| `-m`  | `--message-text` | `Press any key to continue (or wait {timeout} seconds) . . . ` |
| `-t`  | `--timeout`      | 30                                                |
| `-s`  | `--sleep`        | 200                                               |
| `-v`  | `--version`      |                                                   |

There is no `-h`: `--help` and `-?` are the help flags, as in the other
applications here.

Unlike the other three, `PauseN` takes no `--config`: there is no TOML file of
stored options for it, and no `--output-header` either, since it writes no
header to suppress.

It always exits 0. Whether the wait ended on a keypress or on the timeout is
not reported, so a script cannot currently tell the two apart.

## Latest Version

[//]: # (APP_LATESTVERSION)

> PauseN -v

```text
PauseN 2.0
Copyright (c) Martin Smith 2011-2026
```

## Full Help Text

[//]: # (APP_HELPOUTPUT)

> PauseN -?

```text
PauseN v2.0 - Pause console output for a keypress, or a timeout


PauseN [OPTIONS]


OPTIONS:
          --help              Print this help message and exit
  -?                          Print this help message and exit
  -v,     --version           Display program version information and exit
  -m,     --message-text TEXT The text to Display (Use {timeout} and {sleep} for dynamic
                              values)
  -t,     --timeout INT       The timeout to wait for in seconds (0 to wait for a keypress
                              alone)
  -s,     --sleep INT         The time to sleep between checks in milliseconds
```

## Tests

`apps/PauseN/tests` holds both kinds:

- `PauseSettings_Test.cpp` - GoogleTest cases over the two things that can be
  decided without a keyboard: the prompt, and whether the clock says to carry
  on. `PauseSettings.hpp` is header only and needs no command line.
- `snapshots/` - the app's own console output for a set of command lines,
  recorded and then held to.

A snapshot test cannot press a key, so every case passes `-t 1`: with the
default timeout each one would sit there for thirty seconds. What the keyboard
does makes no difference to what is recorded, though - the prompt is written
before the wait and the newline after it either way - so these hold the prompt
to its text and nothing in them depends on there being no console.

`KeepWaiting` takes the start time and the current time rather than reading the
clock itself, so the timeout rules are tested against fixed numbers instead of
against however long a test happened to take. That is what makes `-t 0`
meaning "forever" a test rather than a comment.

```cmd
cmake --build build/debug
ctest --test-dir build/debug -R PauseN
```

To re-record the snapshots after a deliberate change, and then read the diff
before committing it:

```cmd
cmake -E env UPDATE_SNAPSHOTS=1 ctest --test-dir build/debug -R snapshot
```
