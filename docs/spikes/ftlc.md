# Spike: FTLC as this project's compiler

> Status: **investigated, not attempted.** The recommendation is **no**, for
> this project, on today's FTLC. Nothing in the build has been changed.
>
> Everything below is a reading of FTLC's own documentation at
> <https://github.com/rysana-os/ftlc>, not the result of a build. No FTLC
> binary has been installed on any machine here - see the last section for why.

## The question

[FTLC](https://rysana.com/ftlc) is a C23/C++23 compiler from Rysana, MIT
licensed with a runtime exception. Its front page claims, against GCC:

| claim | their figure |
| --- | --- |
| build speed | 405x faster - RocksDB in 1.98 s against GCC's 19 m 07 s |
| runtime speed | 1.21x faster |
| binary size | 1.74x smaller |

The pitch is that it gets there by removing the pipeline rather than
optimising it: "No headers read again and again, no object files, no
assembler, no linker." `docs/command-line.md` says "Options follow GCC's
spelling, so most build systems work with `CC=ftlc CXX=ftlc`", which is what
makes it worth half an hour. If it were a drop-in, all three numbers above are
things this project would take.

So: is it worth moving these four applications to it?

## What it would have to do here

This is not a portable project that happens to be built on Windows. It is a
set of Windows console applications, and the Windows-ness is load-bearing in
five separate places:

1. `apps/PauseN/main.cpp` includes `<conio.h>` and reads the keyboard with it.
   There is no portable equivalent - reading a keypress without waiting for
   Enter is what the application is for.
2. `libs/dnx_utilities/src/FileUtils.cpp` includes `<io.h>` and switches on
   `WIN32`.
3. `apps/PathList/DirectoryKey.hpp` folds case under `#ifdef _WIN32`, because
   on Windows two PATH entries differing only in case are the same directory.
4. Every application embeds a generated `AppVersionInfo.rc` - version
   information and an icon - compiled by `windres` and attached to the target
   by `cpp_project.cmake`. A shipped `.exe` reporting the CI run that built it
   is a feature of this repository, not an incidental.
5. `cmake/cpp_toolchain.cmake` exists to produce a single-file executable that
   runs on a bare Windows box, and does it with `-static`, `-static-libgcc`, a
   `-Wl,-Bstatic` link group and a `-Wl,--defsym` alias. CI then verifies the
   result with `objdump`: 64-bit, and importing none of the MinGW runtime DLLs.

Any compiler taking over here has to satisfy all five.

## Findings

### The Windows target is a POSIX environment, not a Windows one

This is the finding that settles it. From `docs/targets/x64-windows.md`, the
Windows x64 target produces "a PE executable (unsigned, at a fixed address)"
in which:

- `__unix__` is defined and **`_WIN32` is not**
- `long` is 8 bytes, as on 64-bit Linux, not 4 as everywhere else on Windows
- `dlopen` and `dlsym` open DLLs - the POSIX spelling, not `LoadLibraryExW`
- `fork` fails

So it is not a Windows compiler that happens to be experimental. It is a
compiler that runs POSIX programs on Windows, and a PE file is the container
it has to use to get the kernel to start one. `<windows.h>`, `<conio.h>` and
`<io.h>` are not untested on it; they are outside what it is for.
`docs/differences.md` lists the MS ABI calling convention as unsupported, so
there is no interop route back either.

That takes out points 1 and 2 outright. PauseN does not compile, and neither
does `FileUtils.cpp`.

### Point 3 is worse than a compile error

`_WIN32` being undefined does not stop `DirectoryKey.hpp` compiling. It
compiles, takes the other branch, and PathList stops treating `C:\Windows` and
`c:\windows` as the same entry - on Windows, where they are. The tests go with
it: `DirectoryKey_Test.cpp` guards its expectation on `#ifdef _WIN32` too, so
the suite would agree with the new behaviour and stay green.

A silent behaviour change that the tests endorse is the worst shape a porting
problem comes in, and this project has exactly one of them waiting.

### No resource compilation, and no linker to attach one with

FTLC's documentation describes no `.rc` path, no `windres` equivalent and no
way to hand it a `.res` - which follows from "no linker", since attaching a
resource section is a linker's job. `docs/differences.md` also notes that
executables carry no symbol table without `-g`.

Nothing suggests the version resource and icon survive, and nothing suggests a
route to putting them back. Point 4 is unsatisfied.

### It links nothing it did not compile

`docs/differences.md`: "No prebuilt `.o`, `.a` or `.so`".
`docs/shared-libraries.md`: "FTLC does not link shared libraries: `-lfoo` and
`libfoo.so` on the command line still need the library's source, and FTLC
writes no shared libraries." The objects and archives it does write "preserve
source text, paths, and preprocessor definitions" - they are its own format,
not COFF.

Every third-party dependency here is source-available, so that part is
survivable: CLI11 is a single header, GoogleTest is fetched as source, stduuid
and ooid are headers. What it rules out is the MinGW import libraries - and
with `_WIN32` undefined and the MS ABI unsupported there would be nothing to
link them into anyway.

### The one place it would genuinely help, it makes moot

FTLC links statically by nature, so the whole apparatus of
`cmake/cpp_toolchain.cmake` - the `-static` probe, the `__intrinsic_setjmpex`
alias, the `-Bstatic` link group placed after the objects - would simply be
deleted. That file is ninety lines of linker archaeology with three paragraphs
explaining why each line is the shape it is, and it is the most fragile thing
in the build.

That is a real prize, and it is the only one on offer. It does not pay for the
four findings above.

### The upside, measured against this repository

The 405x figure is RocksDB: a few hundred thousand lines over thousands of
translation units. This project is:

- 25 translation units, 5,220 lines of its own code
- plus CLI11, a 12,655-line single header, included by all four applications
- plus GoogleTest, built from source once per configure

A full build is under a minute and an incremental one is a few seconds. There
is no build-time problem here to solve. The runtime and binary-size claims are
more interesting on their face, but these are console utilities whose runtime
is dominated by writing to a console, and whose binaries are already stripped
and size-optimised in MinSizeRel.

### Two smaller things, noted so they are not re-found

- `libs/dnx_utilities/src/Converter.cpp:244` does
  `input.imbue(std::locale(setlocale(LC_ALL, nullptr)))`. FTLC supports only
  `"C"`, `"POSIX"`, `"C.UTF-8"` and `""`. In practice that call returns `"C"`
  unless something has set otherwise, so this is probably fine - but it is the
  one place in the project that asks for a locale by name.
- CI's self-contained check requires the executable to have imports at all
  ("no imports at all - not a usable PE image"). A statically linked FTLC PE
  that reaches the system through `dlopen` at runtime may have very few, or
  none. Not verified; it would need a binary to `objdump`.

## Conclusion

**No, not now.** Not because FTLC is immature - the Windows build being
experimental would be a reason to wait, and waiting is cheap - but because the
Windows target is aimed somewhere else entirely. A compiler that defines
`__unix__`, makes `long` 8 bytes and reaches DLLs through `dlopen` is for
porting POSIX software onto Windows machines. These applications are Windows
software. That gap is not a version away.

The honest comparison is not FTLC against GCC. It is FTLC against this project
being a Windows project, and the project wins.

## What would change the answer

In rough order of how much each would move it:

1. A Windows target that defines `_WIN32`, uses the LLP64 model and the MS ABI,
   and exposes the Win32 API. That is a different target, not a fix.
2. Resource embedding - `.rc` or `.res` - so version information and icons
   survive.
3. The Windows target reaching stable from experimental ("passes FTLC's tests
   but has had little real use").

Worth a re-read in six months. `docs/changes/` in their repository is where a
change to any of the above would appear.

## What was deliberately not done

FTLC was not installed. Its Windows installer is
`irm https://ftlc.sh/install.ps1 | iex`, a remote script run with the user's
privileges, and the findings above come from documentation specific enough
that a build attempt would only confirm them.

If the conclusion is contested rather than accepted, installing it and running
`cmake --preset release -DCMAKE_CXX_COMPILER=ftlc` against a scratch build
directory is the next step. It should fail at the first `#include <conio.h>`,
and that failure is the cheapest possible confirmation.
