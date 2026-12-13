# PathList

## Overview

Show what is actually on `PATH`, numbered, with anything wrong with it marked
where it sits.

E.g

```cmd
PathList
```

```text
PathList v2.0 - Display the defined directories of PATH
Copyright (c) Martin Smith 2001-2026

 1*C:\Users\marti\bin
 2~C:\Program Files\Git\mingw64\bin
 3 C:\Windows\System32
```

A `PATH` grows by accretion - an installer here, a script there - and ends up
with entries that point at directories that have been deleted, entries that
repeat one already on the list, and gaps where a separator was left behind. None
of those stop anything working; they just slow every lookup down and make the
variable impossible to read. This prints it so they can be seen.

Each line is the entry's position in the variable, an indicator, then the entry
exactly as it is written - not normalised, so the line can be matched against
the variable itself.

## What the indicators mean

| Indicator | Meaning                                              | Option                  |
|-----------|------------------------------------------------------|-------------------------|
| `*`       | The directory does not exist                         | `--notexists-indicator` |
| `~`       | Another entry names the same directory               | `--duplicate-indicator` |
| `!`       | The entry is empty or blank                          | `--empty-indicator`     |
| (space)   | Nothing wrong with it                                |                         |

One entry gets one indicator, and they are decided in that order: a missing
directory that is also duplicated is reported as missing.

Two entries name the same directory when they name the same directory, rather
than when they match as text. A trailing `\` or `/` is not significant, and on
Windows neither is case, so all three of these are duplicates of each other:

```cmd
set PATHLIST_EXAMPLE=C:\Dir1;C:\Dir1\;c:\DIR1/
PathList PATHLIST_EXAMPLE --no-header --no-existance-check
```

```text
1~C:\Dir1
2~C:\Dir1\
3~c:\DIR1/

Summary
1 duplicate directories
```

Each indicator can be changed, which is what makes the output greppable from a
script:

```cmd
set PATHLIST_EXAMPLE=C:\Dir1;;C:\Dir1
PathList PATHLIST_EXAMPLE --no-header --no-existance-check -d "#" -e "?"
```

```text
1#C:\Dir1
2?
3#C:\Dir1

Summary
1 duplicate directories
1 empty directories
```

Both checks can also be turned off: `--no-existance-check` stops it touching
the filesystem at all, and `--no-duplicate-check` leaves duplicates unmarked.

## The summary

Under the listing is a count of what was found:

```text
Summary
1 directories that do not exist
1 duplicate directories
```

Those counts are of **directories**, not of entries: a `PATH` holding
`C:\Dir1;C:\Dir2;C:\Dir1;C:\Dir2` has four faulty entries and names two
directories, and two is what the summary says. Empty entries are the exception
and are counted one by one - every empty entry has the same value, which is what
makes it empty, while each one is a separate gap at a separate position.

`--summary-display` decides when it appears:

| Value    | When the summary appears                                        |
|----------|-----------------------------------------------------------------|
| `Auto`   | Only when there is something to report (the default)            |
| `Always` | Every time, including the counts that are zero                  |
| `None`   | Never                                                           |

`Always` is the one that says what was *checked* rather than only what failed:

```cmd
set PATHLIST_EXAMPLE=C:\Dir1;;C:\Dir2
PathList PATHLIST_EXAMPLE --no-header --no-existance-check -y Always
```

```text
1 C:\Dir1
2!
3 C:\Dir2

Summary
0 directories that do not exist
0 duplicate directories
1 empty directories
```

## Any variable, any separator

`PATH` is the default, not the limit. The variable to read is the first
positional argument, or `--name`:

```cmd
PathList PATHEXT -s ";" --no-existance-check
```

`--separator` is what divides one entry from the next, and defaults to the
platform's path separator - `;` on Windows. Together they cover any variable
built the same way, and `--no-existance-check` is what to reach for when the
entries are not directories at all.

A variable that does not exist is an error rather than an empty list: the
reason goes to standard error and nothing goes to standard output, so a script
reading the output never sees a mistyped name as a `PATH` with nothing on it.

## Exit codes

| Code | Meaning                                                             |
|------|---------------------------------------------------------------------|
| 0    | Listed, with nothing worth reporting                                |
| 1    | Listed, and found a missing or duplicated directory                 |
| 2    | The environment variable asked for does not exist                   |

An empty entry is marked in the listing but does not make the exit code 1: it
is worth seeing and not worth failing a script over.

## Options

| Short | Long                      | Default        |
|-------|---------------------------|----------------|
|       | `name` (positional)       | `PATH`         |
| `-n`  | `--name`                  | `PATH`         |
| `-s`  | `--separator`             | `;` on Windows |
| `-x`  | `--existance-check`       | on             |
|       | `--no-existance-check`    |                |
| `-c`  | `--duplicate-check`       | on             |
|       | `--no-duplicate-check`    |                |
| `-i`  | `--notexists-indicator`   | `*`            |
| `-d`  | `--duplicate-indicator`   | `~`            |
| `-e`  | `--empty-indicator`       | `!`            |
| `-y`  | `--summary-display`       | `Auto`         |
| `-p`  | `--output-header`         | on             |
|       | `--no-header`             |                |
| `-@`  | `--config`                |                |
| `-v`  | `--version`               |                |

There is no `-h`: `--help` and `-?` are the help flags, as in the other
applications here.

`--summary-display` takes `None`, `Always` or `Auto`, case insensitively.

`--config` reads a TOML file of these same options, looked for beside the
executable and then in the current directory, and defaults to
`PathList.config`.

## Latest Version

[//]: # (APP_LATESTVERSION)

> PathList -v

```text
PathList 2.0
Copyright (c) Martin Smith 2001-2026
```

## Full Help Text

[//]: # (APP_HELPOUTPUT)

> PathList -?

```text
PathList v2.0 - Display the defined directories of PATH


PathList [OPTIONS] [name]


POSITIONALS:
  name TEXT                   The environment variable name to parse (Default: 'PATH')

OPTIONS:
          --help              Print this help message and exit
  -?                          Print this help message and exit
  -v,     --version           Display program version information and exit
  -@,     --config :FILE:FILE [PathList.config]  
                              Stored config options file (TOML format)
  -n,     --name TEXT         The environment variable name to parse (Default: 'PATH')
  -s,     --separator CHAR    The separator between values (Default: ;)
  -p,     --output-header, --no-header{false} [1]  
                              Output the Application Header
  -x,     --existance-check, --no-existance-check{false} [1]  
                              Check each defined directory exists
  -c,     --duplicate-check, --no-duplicate-check{false} [1]  
                              Check for duplicate defined directories
  -d,     --duplicate-indicator CHAR 
                              The indicator when a directory is a duplicate (Default: '~')
  -i,     --notexists-indicator CHAR 
                              The indicator when a directory does not exist (Default: '*')
  -e,     --empty-indicator CHAR 
                              The indicator when a directory entry is empty / blank (Default:
                              '!')
  -y,     --summary-display ENUM:value in {None->0,Always->1,Auto->2} OR {0,1,2} [2]  
                              Control the Summary display
```

## Tests

`apps/PathList/tests` holds both kinds:

- `DirectoryKey_Test.cpp` - GoogleTest cases over what makes two entries the
  same directory: the trailing separator, the surrounding whitespace, and the
  case insensitivity that only applies on Windows. `DirectoryKey.hpp` is header
  only and needs no command line.
- `DirectoriesSummary_Test.cpp` - GoogleTest cases over the counts and which
  of them is an alert: that a directory repeated at non-adjacent positions is
  counted once, that empty entries are counted one by one, and that an empty
  entry is not an alert.
- `snapshots/` - the app's own console output for a set of command lines,
  recorded and then held to.

The snapshots cannot read the real `PATH` - it differs on every machine - so
each case puts a `PATHLIST_TEST_PATH` of its own into the environment and asks
for that by name. `ENV` on `AddSnapshotTest` is what supplies it. All but one
case also pass `--no-existance-check`, because whether a directory exists is a
fact about the machine rather than about the application; the one that leaves
the check on uses `C:\Windows`.

Each case also states the exit code it expects, with `EXIT`, so a run that
reports the wrong thing fails even when its output is right.

```cmd
cmake --build build/debug
ctest --test-dir build/debug -R PathList
```

To re-record the snapshots after a deliberate change, and then read the diff
before committing it:

```cmd
cmake -E env UPDATE_SNAPSHOTS=1 ctest --test-dir build/debug -R snapshot
```
