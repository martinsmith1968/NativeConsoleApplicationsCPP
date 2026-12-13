# To Do

## Fixes

- [ ] `PathList --existance-check` is spelled wrong - it is "existence". Renaming
  it changes the documented command line, so `--existence-check` would want to
  be the name with `--existance-check` kept as an alias.
- [ ] The summary counts read "1 directories that do not exist" - singular and
  plural are not distinguished anywhere in it.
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
  - [ ] PauseN - implemented, no docs, no tests
  - [ ] FigLetText - listed in README, not started
  - [ ] ShowDateTime - listed in README, not started
  - [ ] Stopwatch - listed in README, not started
