# Native Console Applications in C++

A set of native, self-contained console apps in C++.

> NOTE: Uses Jetbrains CLion and MinGW

A work-in-progress

## Overview

This started out as a set of tools for me to have installed on every Windows PC I used (Home / Work / etc), as the complemented and are consumed by,
a set of scripts I also have for automating many repetitive tasks and providing a common command line experience.

They were originally in NET Framework 2.0 as that was a common runtime I always had available.

They have now morphed into a set of tools that provide a useful baseline for developing in a new language with something tangible to build towards
in order to learn the language concepts, tooling and framworks.

These include :

- Working with a suitable IDE
  - JetBrains have largely covered this one off with their suite of IDEs that all operate in an extremely similar way, but sometimes VSCode with
  extensions and learning the command line tooling is a better option for learning.
- Command Line Parsing, with individual Command support
  - _I_ rolled my own (rather crude one) for the C++ version as there are features I required which other libraries did not provide.
  This is not something I would likely repeat for porting to a different language_.
- Modules
  - Separating common code to be consumed across different executable outputs, and (optionally) packaging for wider sonsumption.
- Lite Framework
  - Generally this is not an idea I'm in favour of ('Organisations' having their own Framework layer on top of the language) but for this it made
  spinning up a new application simple and allowed focusing mainly on the implementation logic. The downside being that there are limited docs and
  so trying to revisit at a point in future will likely be tough.
- Compiling to a single self-contained executable
- Unit Testing
- Automated bulids and release publishing (currenly via GitHub actions)
- Classes (if relevant) and/or logic encapsulation / code organisation
- Console input reading (`PauseN`)
- Local file storage (per User)

## Building

### Static linking

The apps are linked statically, so each one is a single self-contained 64-bit
`.exe` with no runtime DLLs beside it: no `libstdc++-6.dll`, no
`libgcc_s_seh-1.dll`, no `libwinpthread-1.dll`. Only the C runtime is dynamic,
and that ships with Windows.

This works with the **MinGW bundled with CLion** and with **MSYS2's `ucrt64`**
(which CI uses). The two need different link lines, so `cmake/cpp_toolchain.cmake`
links a small program at configure time to decide which:

- Where plain `-static` links, it is used.
- Where it does not - the CLion bundle, whose static `libmsvcrt.a` is missing
  `__ms_vsnprintf` - libstdc++, libgcc and winpthread are linked statically by
  name instead, with `__intrinsic_setjmpex` aliased to the `_setjmpex` the
  bundle actually provides.

Neither branch falls back to a dynamically linked build. If neither can link,
the build fails. The reasoning behind each flag is in the comments at the top of
`cmake/cpp_toolchain.cmake`.

> If you switch toolchains, delete the build directory first - the decision is
> cached, so a stale cache will keep reporting the old answer.

### Command line

```
cmake --preset release
cmake --build build/release
```

Presets are `debug`, `release` and `minsize`; binaries land in
`Output/<Config>/`. `cmake --list-presets` shows them all.

### Versions

Every version number in this repository is written in one file, `version.properties`:

```
APP_VERSION=2.0
PRODUCT_VERSION=2.0
```

`APP_VERSION` is what every application and library carries and reports as its
file version - one number for all of them, since they are built, tested and
released together. `PRODUCT_VERSION` is what the repository as a whole is: the
tag, the release, the zip, and the `ProductVersion` field of every executable
in it. No `CMakeLists.txt` states a version; `BeginProjectCPP` takes only a
name and a description.

Both consumers read that same file, so a release and a local build cannot
disagree:

- CMake, through `ReadVersionEnv()` in `cmake/common.cmake`, which turns each
  entry into a CMake variable of the same name.
- The CI workflow, which appends the lines to `$GITHUB_ENV`. The file is
  `KEY=VALUE` so this needs no parser.

Both readers trim each line before using it, so the file works as CRLF or LF
and needs no `.gitattributes` rule of its own.

Only major and minor belong there, and configuration fails if either entry says
otherwise. The remaining two fields identify the build: CI passes
`BUILD_DATE_NUMBER` and `BUILD_RUN_NUMBER` at configure time, so a released
executable reports `2.0.<yyjjj>.<run><attempt>` and can be traced back to the
run that produced it and the zip it shipped in. A local build leaves both 0.

## Applications

- [BannerText](.docs/BannerText.md)
- [FigLetText](.docs/FigLetText.md)
- [GUIDGen](.docs/GUIDGen.md)
- [PathList](.docs/PathList.md)
- [PauseN](.docs/PauseN.md)
- [ShowDateTime](.docs/ShowDateTime.md)
- [Stopwatch](.docs/Stopwatch.md)

## Additional Docs

- [Future To Do](TODO.md)
- [Spike: FTLC as this project's compiler](docs/spikes/ftlc.md)
