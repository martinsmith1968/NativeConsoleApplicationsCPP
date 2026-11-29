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

### Toolchain requirement

The apps are linked statically so that each one is a single self-contained
`.exe` with no runtime DLLs beside it. That requires a **MinGW toolchain whose
thread model is `win32`**:

```
g++ -v        # look for "Thread model: win32"
```

A `posix` thread model will **not** work. Its static `libwinpthread.a`
references `__intrinsic_setjmpex`, which only the UCRT import libraries
provide, so linking fails with:

```
undefined reference to `__intrinsic_setjmpex'
undefined reference to `__ms_vsnprintf'
```

**The MinGW bundled with CLion is a `posix` build and cannot be used for
release builds.** Point CLion's toolchain at a `win32` one instead
(Settings > Build, Execution, Deployment > Toolchains). MinGW-Builds and the
MSYS2 `ucrt64` toolchain both qualify.

CMake probes this at configure time rather than letting it fail later at link:

- By default an unsuitable toolchain gets a **warning** and a dynamically
  linked build, so working in an IDE is never blocked. Those executables need
  the MinGW runtime DLLs on `PATH` to run.
- The `release` and `minsize` presets set `REQUIRE_SELF_CONTAINED=ON`, making
  it a **hard error**, so a release build cannot quietly produce executables
  that need DLLs beside them.

To skip static linking entirely, configure with `-DBUILD_SELF_CONTAINED=OFF`.

> If you switch toolchains, delete the build directory first - the probe result
> is cached, so a stale cache will keep reporting the old answer.

### Command line

```
cmake --preset release
cmake --build build/release
```

Presets are `debug`, `release` and `minsize`; binaries land in
`Output/<Config>/`. `cmake --list-presets` shows them all.

## Applications

- [BannerText](.docs/BannerText.md)
- [FigLetText](.docs/FigLetText.md)
- [PauseN](.docs/PauseN.md)
- [ShowDateTime](.docs/ShowDateTime.md)
- [Stopwatch](.docs/Stopwatch.md)

## Additional Docs

- [Future To Do](TODO.md)
