<!--
Before anything else, check which kind of change this is.

  A crash while playing
      -> open an issue and attach the d2crash-<date>-<time>.txt report. Do not patch around it;
         fix the wrong type or lost value it comes from.

  Hand-written code, PRs welcome  ->  project.json (the module table), D2VP/,
                                      3rdparty/libbacktrace/, 3rdparty/implibs/, cmake/, docs/,
                                      tools/, Source/, CMakeLists.txt, .github/, README.md,
                                      vanilla-plus/

See CONTRIBUTING.md for the long version. Delete this comment block and fill in below.
-->

## What this changes

<!-- One or two sentences. -->

## Which kind of change is it?

- [ ] Hand-written code or docs (`project.json`, `D2VP/`, `3rdparty/libbacktrace/`, `3rdparty/implibs/`, `cmake/`, `docs/`, `tools/`, `Source/`, `CMakeLists.txt`, `.github/`, `README.md`, `vanilla-plus/`)
- [ ] Bug fix (issue number / d2crash report attached)
- [ ] Something else, explained below

## Checks

- [ ] `cmake -S . -B build -G Ninja -DCMAKE_TOOLCHAIN_FILE=cmake/mingw-i686.cmake && cmake --build build` still succeeds.
- [ ] Field-tested on the owner build (or explain why not).

## Anything a reviewer should know
