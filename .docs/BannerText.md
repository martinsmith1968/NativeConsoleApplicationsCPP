# BannerText

## Overview

Show a text message in the console, surrounded with lines to appear as a banner.

E.g

```cmd
BannerText "Hello World"
```

```text
*******************
**  Hello World  **
*******************
```

There are options to control almost all aspects of the output

E.g. Fix the output to 80 characters

```cmd
BannerText "Hello World" -minl 80
```

```text
********************************************************************************
**  Hello World                                                               **
********************************************************************************
```

And you can align the text output too

E.g. Fix the output to 80 characters

```cmd
BannerText "Hello World" -minl 80 -ta Center
```

```text
********************************************************************************
**                                Hello World                                 **
********************************************************************************
```

## Multiple lines

Every value that is not an option is a line of the banner, and every line is
drawn to the width of the longest one:

```cmd
BannerText "Line one" "Line two is longer" "Third"
```

```text
**************************
**  Line one            **
**  Line two is longer  **
**  Third               **
**************************
```

A single value containing newlines does the same thing, so text piped or
quoted as one block does not have to be split by hand first.

## Unrecognised arguments

An argument that is not a recognised option is another line of banner text. It
is never an error, and - more to the point - it is never silently swallowed:

```cmd
BannerText bob --bogus -zz
```

```text
***************
**  bob      **
**  --bogus  **
**  -zz      **
***************
```

## Options

Each option has a long `--name` and the short single dash name below, and
either can be used. The short names are not conventional short options - they
are several characters after a single dash - which CLI11 accepts through its
`allow_non_standard_option_names()` modifier.

There is no `-h`: a multi-character short name cannot share its first
character with a single-character option, so `-h` and `-hlc` cannot both
exist. Use `--help` or `-?`.

| Short   | Long                       | Default |
|---------|----------------------------|---------|
| `-hlc`  | `--header-line-char`       | `*`     |
| `-hln`  | `--header-line-count`      | 1       |
| `-flc`  | `--footer-line-char`       | `*`     |
| `-fln`  | `--footer-line-count`      | 1       |
| `-tlc`  | `--text-line-char`         | `*`     |
| `-tpc`  | `--title-prefix-count`     | 2       |
| `-tsc`  | `--title-suffix-count`     | 2       |
| `-tpgs` | `--title-prefix-gap-size`  | 2       |
| `-tsgs` | `--title-suffix-gap-size`  | 2       |
| `-ta`   | `--text-alignment`         | Left    |
| `-minl` | `--min-total-length`       | 0       |
| `-maxl` | `--max-total-length`       | 0       |
| `-!`    | `--version`                |         |

`-!` is the one name BannerText resolves for itself rather than through
CLI11, which rejects `!` as the first character of an option name.

`--text-alignment` takes `Left`, `Right` or `Center` (`Centre` is accepted
too), case insensitively.

`--min-total-length` widens every line of the banner to at least that many
characters; `--max-total-length` caps it, truncating the text to fit. 0 means
no limit. The cap never squeezes out the prefix, suffix and gaps themselves.

## Latest Version

[//]: # (APP_LATESTVERSION)

> BannerText -!

```text
BannerText 2.0
Copyright (c) Martin Smith 2018-2026
```

## Full Help Text

Run with no arguments at all, BannerText prints this rather than complaining
about the message text it was not given.

[//]: # (APP_HELPOUTPUT)

> BannerText -?

```text
BannerText v2.0 - Display a Text Banner in the console


BannerText [OPTIONS] message-text...


POSITIONALS:
  message-text TEXT ... REQUIRED
                              The Text to display (repeat for multiple lines)

OPTIONS:
          --help              Print this help message and exit
  -?                          Print this help message and exit
  -v,     --version           Display program version information and exit
  -@,     --config :FILE:FILE [BannerText.config]  
                              Stored config options file (TOML format)
          --message-text TEXT ... REQUIRED 
                              The Text to display (repeat for multiple lines)
  -hlc,   --header-line-char CHAR 
                              The character to use for header lines
  -hln,   --header-line-count INT:NONNEGATIVE 
                              The number of header lines to print
  -flc,   --footer-line-char CHAR 
                              The character to use for footer lines
  -fln,   --footer-line-count INT:NONNEGATIVE 
                              The number of footer lines to print
  -tlc,   --text-line-char CHAR 
                              The character to use for text line prefix/suffix
  -tpc,   --title-prefix-count INT:NONNEGATIVE 
                              The number of prefix characters before the text
  -tsc,   --title-suffix-count INT:NONNEGATIVE 
                              The number of suffix characters after the text
  -tpgs,  --title-prefix-gap-size INT:NONNEGATIVE 
                              The number of spaces between the prefix and the text
  -tsgs,  --title-suffix-gap-size INT:NONNEGATIVE 
                              The number of spaces between the text and the suffix
  -ta,    --text-alignment ENUM:value in {Left->0,Right->1,Center->2,Centre->2} OR {0,1,2,2} [0]  
                              The alignment of the text within the banner
  -minl,  --min-total-length INT:NONNEGATIVE 
                              The minimum total line length (0 for none)
  -maxl,  --max-total-length INT:NONNEGATIVE 
                              The maximum total line length (0 for none)
```

## Tests

`apps/BannerText/tests` holds both kinds:

- `Banner_Test.cpp` - GoogleTest cases over the rendering itself, which is
  header only in `Banner.hpp` and needs no command line.
- `snapshots/` - the app's own console output for a set of command lines,
  recorded and then held to. The three examples at the top of this file are
  among them, so a change that makes this documentation wrong fails the build's
  tests.

```cmd
cmake --build build/debug
ctest --test-dir build/debug -R BannerText
```

To re-record the snapshots after a deliberate change, and then read the diff
before committing it:

```cmd
cmake -E env UPDATE_SNAPSHOTS=1 ctest --test-dir build/debug -R snapshot
```
