# GUIDGen

## Overview

Generate GUIDs in the console, one or many, formatted however the thing
consuming them needs them.

E.g

```cmd
GUIDGen
```

```text
GUIDGen v2.0 - Generate GUIDs, optionally with formatting
Copyright (c) Martin Smith 2011-2026

50dd2334-0f0b-4036-8cf6-6bd6d0bd8655
```

Every value is a version 4 GUID in the canonical `8-4-4-4-12` lowercase form,
with no braces - `--case` and `--format` are there to make it into anything
else.

## How many, and what separates them

`--number` asks for more than one, and each goes on its own line:

```cmd
GUIDGen --no-header -n 3
```

```text
74cbc7d0-0247-4542-8fd2-68eec5276aac
a461dda5-7d3c-4dbc-9d01-b25b7d51744a
0a511545-61c5-4f0c-8fea-df4b211aa79e
```

`--delimiter` is what goes *between* one value and the next, and never after
the last one:

```cmd
GUIDGen --no-header -n 3 -d ", "
```

```text
8a932c64-df2c-4b1d-a401-ff974683e0a6, 0b6d4e30-bf33-4492-949a-6b7cfd98aacf, 2c7817bb-ae3d-419d-bd70-985976cc5653
```

The default delimiter is a single newline rather than a carriage return and a
newline, because the console is a text stream and supplies the platform's own
line ending itself. A delimiter that carries a carriage return of its own is
folded back into the newline it belongs to, so `--delimiter` cannot produce the
blank lines that `\r\n` used to.

## Formatting

`--format` is the text each value is written into. `{GUID}` is replaced with
the value and `{INDEX}` with its position, each as many times as it appears:

```cmd
GUIDGen --no-header -n 3 -c Upper -f "{INDEX}: {GUID}"
```

```text
1: 71E33E66-79F6-4118-BCE1-BF9E960F3F6B
2: AC9F25E3-93F6-4FCE-8116-FC523DDAC374
3: F56C8104-9E28-422D-9429-39702C119EF7
```

Which is most of the point of the application: the GUID goes straight into the
line that needs it, ready to paste.

```cmd
GUIDGen --no-header -f "set GUID={GUID}"
```

```text
set GUID=7e30beda-059b-49bd-9ab7-0a528da7f6b8
```

`--case` applies to the generated value alone, not to the text around it:
`-c Upper` upper cases the GUID in the example above and leaves `set GUID=`
exactly as it was typed.

## Generation modes

`--mode` chooses the library that builds the GUID. Both produce a version 4
GUID of the same shape from system entropy, so the choice makes no difference
to what the output looks like:

| Mode       | Built by                                                                    |
|------------|-----------------------------------------------------------------------------|
| `Standard` | [stduuid](https://github.com/mariusbancila/stduuid), over a Mersenne Twister seeded from `std::random_device` |
| `Kashmir`  | [ooid](https://sourceforge.net/projects/ooid/), from `std::random_device` directly |

```cmd
GUIDGen --no-header -m Kashmir
```

```text
7cf14ea5-936b-4bf0-bdd3-bb814e45b093
```

`Kashmir` is where this application started - it is the generator the C++
version was first written against - and the mode keeps it reachable now that
stduuid is the default. It does not use Kashmir's own `WinRand`: that header
includes `<windows.h>`, whose `rpcndr.h` declares a global `byte` that becomes
ambiguous with `std::byte` in a repository whose headers are read with
`using namespace std` in effect. A `randomstream` of our own is all the library
actually asks for, and the entropy is the same either way.

## Options

| Short | Long              | Default    |
|-------|-------------------|------------|
| `-n`  | `--number`        | 1          |
| `-d`  | `--delimiter`     | newline    |
| `-f`  | `--format`        | `{GUID}`   |
| `-c`  | `--case`          | None       |
| `-m`  | `--mode`          | Standard   |
| `-p`  | `--output-header` | on         |
|       | `--no-header`     |            |
| `-@`  | `--config`        |            |
| `-v`  | `--version`       |            |

There is no `-h`: `--help` and `-?` are the help flags, as in the other
applications here.

`--case` takes `None`, `Lower` or `Upper`, and `--mode` takes `Standard` or
`Kashmir`, both case insensitively.

`--number` is a count, so it has to be 1 or more; `-n 0` is refused rather than
printing nothing.

`--config` reads a TOML file of these same options, looked for beside the
executable and then in the current directory, and defaults to
`GUIDGen.config`.

## Latest Version

[//]: # (APP_LATESTVERSION)

> GUIDGen -v

```text
GUIDGen 2.0
Copyright (c) Martin Smith 2011-2026
```

## Full Help Text

[//]: # (APP_HELPOUTPUT)

> GUIDGen -?

```text
GUIDGen v2.0 - Generate GUIDs, optionally with formatting


GUIDGen [OPTIONS]


OPTIONS:
          --help              Print this help message and exit
  -?                          Print this help message and exit
  -v,     --version           Display program version information and exit
  -@,     --config :FILE:FILE [GUIDGen.config]  
                              Stored config options file (TOML format)
  -p,     --output-header, --no-header{false} [1]  
                              Output the Application Header
  -n,     --number UINT:POSITIVE 
                              The number of GUIDs to generate
  -d,     --delimiter TEXT    The delimiter between generated GUIDs
  -f,     --format TEXT       The format to use when displaying GUIDs. Use {GUID} for the value
                              and {INDEX} for its position
  -c,     --case ENUM:value in {Lower->1,None->0,Upper->2} OR {1,0,2} 
                              Set the case of the generated value
  -m,     --mode ENUM:value in {Kashmir->1,Standard->0} OR {1,0} 
                              Define the generator algorithm to use
```

## Tests

`apps/GUIDGen/tests` holds both kinds:

- `GuidFormat_Test.cpp` - GoogleTest cases over the formatting, which is header
  only in `GuidFormat.hpp` and needs no command line.
- `Generators_Test.cpp` - GoogleTest cases over each generator and the factory:
  that every mode produces a canonical version 4 GUID, that it does not repeat
  itself, and that `--mode` reaches the generator it names.
- `snapshots/` - the app's own console output for a set of command lines,
  recorded and then held to.

A generated GUID is different every run, so the snapshots cover the formatting
around it - the `{INDEX}` placeholder, the delimiter, and the absence of one
after the last value - while the shape of the value itself is checked in
`Generators_Test.cpp`.

```cmd
cmake --build build/debug
ctest --test-dir build/debug -R GUIDGen
```

To re-record the snapshots after a deliberate change, and then read the diff
before committing it:

```cmd
cmake -E env UPDATE_SNAPSHOTS=1 ctest --test-dir build/debug -R snapshot
```
