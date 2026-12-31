# To Do

## Fixes

- [ ] `PathList --existance-check` is spelled wrong - it is "existence". Renaming
  it changes the documented command line, so `--existence-check` would want to
  be the name with `--existance-check` kept as an alias.
- [ ] The summary counts read "1 directories that do not exist" - singular and
  plural are not distinguished anywhere in it.
- [ ] `PauseN --timeout` and `--sleep` take any `int`. `-s 0` spins a core,
  `-s -1` does the same, and a negative timeout is a wait that is over before
  it starts. GUIDGen's `-n` got a range over the values it actually takes;
  these want the same.
- [ ] `PauseN` takes no `--config`, where the other three all read a TOML file
  of their own options beside the executable. Nothing about PauseN makes it the
  exception; it was just never given one.
- [ ] `PauseN` always exits 0, so a script cannot tell a keypress from a
  timeout. An exit code that distinguishes them is the obvious use for one.
- [x] `BannerText --text-alignment` listed its numeric values as `{0,1,2,2}`,
  because `Center` and `Centre` are two names for the one value. It now reads
  `{Left->0,Right->1,Center,Centre->2} OR {0,1,2}`: `DescribeValueMapping` in
  `EnumUtils.h` renders the mapping with the names grouped by value, and every
  enum option passes it to CLI11 as the validator's description. What goes
  between two names for the one value is a parameter, a comma by default.

### General

- [x] Tests via GoogleTest
- [x] Tests into separate projects (via CMake)
- [x] Introduce some app output tests (snapshots - see `cmake/cpp_testing.cmake`, used by `apps/BannerText/tests`)
- [x] Invoke via CI
- [x] Snapshot tests can set an environment variable and state an expected exit
      code (`ENV` and `EXIT` on `AddSnapshotTest`), which is what let PathList be
      tested at all

## Enhancements

- [ ] All App implementations
  - [x] BannerText - implemented, documented, tested
  - [x] GUIDGen - implemented, documented, tested
  - [x] PathList - implemented, documented, tested
  - [x] PauseN - implemented, documented, tested
  - [ ] FigLetText - listed in README, not started
  - [ ] ShowDateTime - listed in README, not started
  - [ ] Stopwatch - listed in README, not started

## Spikes

- [x] [FTLC](docs/spikes/ftlc.md) as the compiler - investigated, answer is no.
      Its Windows target is a POSIX environment in a PE wrapper (`_WIN32`
      undefined, `long` 8 bytes, DLLs via `dlopen`), so `<conio.h>`, `<io.h>`
      and the version resource all go, and `DirectoryKey` loses case folding
      silently with the tests still green.
- [ ] Re-read FTLC's `docs/changes/` in around June 2027. A Windows target
      defining `_WIN32` with the LLP64 model, or resource embedding, would be
      the thing that changes the answer.
