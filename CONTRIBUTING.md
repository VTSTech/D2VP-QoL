# Contributing

This fork serves 2 goals, and almost any contribution lands under one of them:

1. **Improve beyond retail** — the Vanilla+ layer: crash fixes players feel, the
   widescreen resolution ladder, opt-in quality-of-life. That is **this repository**,
   [VTSTech/D2VP-QoL](https://github.com/VTSTech/D2VP-QoL), and the rest of this file
   is about it.
2. **Port to Linux** — **`d2linux`**, a native Linux build of the same recovered
   source: the game itself as the host, no Windows, no Wine, no PE. That is the
   **[`linux` branch](https://github.com/VTSTech/D2VP-QoL/tree/linux)** of this
   repository; the `main` line stays the Windows/PE build.


## If you want to improve the game (Vanilla+)

This is the repo for that. The layer sits directly in the recovered source: crash fixes,
the six-stop resolution ladder (1344x700 / 1366x768 / 1920x1080 included), the Vanilla+
Options page, and the opt-in feature set — shared stash, alt-toggle labels,
shift-item-compare, auto gold pickup and the rest ([FEATURES.md](docs/FEATURES.md) is the full
slate). The client ships as **`d2vp.exe`**; the Vulkan `glide3x.dll` lives in its own
repo, [Glide3xVK](https://github.com/VTSTech/Glide3xVK).

Releases also bundle **`D2VP-Launcher.exe`** beside `d2vp.exe` — a standalone C Win32 GUI
([`tools/D2VP-Launcher.c`](tools/D2VP-Launcher.c), built by
[`tools/build-launcher.sh`](tools/build-launcher.sh)) that sets the realm, resolution,
perspective and launch flags, and edits `d2vp.ini` without starting the game. It is
dependency-free by policy: static mingw runtime, stock Windows DLLs only, no Python.

### The house rules

These invariants keep the fork's edits pinned and reviewable. The original
525-check gate suite (`tools/check-vanilla-plus.sh`) was **retired** with the upstream
merge line (rev 152; the script lives in git history), so today the mechanical
enforcement is:

- [`tools/docs_gate.py`](tools/docs_gate.py) — round identity, Options-page
  row-table invariants, FEATURES row-count parity, VP-BEGIN/VP-END **pairing on
  git-changed files** (§8) and brace/paren balance (§9), overlay-zip verification
- [`tools/check-build.sh`](tools/check-build.sh) — the clean-clone mingw-w64 i686
  build gate (links `build/d2.exe`, no undefined symbols, no `-fpermissive`)
- the owner's Win11 MSYS2 build — the compile gate of record

The remaining rules are enforced by review and the conventions below, not by script:

1. **Vanilla by default.** With no `d2vp.ini` (or a missing key) the game behaves like
   retail 1.14d. Every feature is **opt-in** via a `[features]` key, hot-re-read every
   ~2 s, with a row on the Vanilla+ Options page. Four ship **ON** by default — Portable
   Saves, No Panel World Shift, Unlock FPS and FPS Interpolation — and read a *missing*
   key as 1; an explicit `0` turns any of them off.
2. **No balance changes, no save-format changes.** `.d2s`/`.d2x` layouts stay untouched;
   the shared stash keeps its own `_d2vp_shared.sss` and character files stay
   retail-compatible.
3. **Fork edits are marked.** Edits inside upstream files ride between `// VP-BEGIN` and
   `// VP-END` markers; new code goes in fork-only TUs
   (`D2Client/UI/VanillaPlusCore.{h,cpp}` and friends). Upstream files stay free of new
   code so hand-ported upstream material diffs clean.
4. **Every source change updates the gate.** New feature, new anchor, new marker — add
   the gate rows that pin it, and the suite stays green.
5. **LF everywhere.** Merged `main` is LF-normalized; detect and preserve each file's
   ending, never mix.
6. **The build identifies itself.** The self-ID derives from `D2VP_ROUND` in
   [`D2VP/d2_boot.h`](D2VP/d2_boot.h), which composes the boot line, the title/automap tag
   and the launcher's tag — bump it once per code round; `d2boot.log` line 1 pins any exe
   to its round.
7. **Realm-capable.** Single-player and the private realm at `d2vp.vts-tech.org` are both
   supported; realm-side features need their key in the D2GS's own `d2vp.ini` as well. The
   repo holds **no game data** — no assets, no MPQs, no copyrighted content from the
   original; you build and run against your own 1.14d installation.

### Fixing a crash

Crash reports are the most valuable contributions this project gets — the D3D fullscreen
boot crash and the Gheed gamble click-crash both started as one. To attribute a crash
correctly, collect **both** artifacts from one repro:

| Artifact | Comes from | Tells us |
| --- | --- | --- |
| `d2crash-<date>-<time>.txt` | `d2vp.exe` (symbolised, written next to the exe) | the crashed module, function and offset |
| `glide3x.log` | the glide3xvk wrapper | what the wrapper was doing; whether the faulting thread was wrapper code |

Rule of thumb: faulting frame in `glide3xvk`/`vk_backend`/slang →
[Glide3xVK](https://github.com/VTSTech/Glide3xVK) issue; faulting frame in
`D2*`/`Storm`/`Fog` with a d2crash report → issue here (and upstream too, if it reads like
a reconstruction bug). A crash without both artifacts cannot be attributed — attach the
first line of `d2boot.log` as well, so the build is pinned.

### Proposing a feature

Check [FEATURES.md](docs/FEATURES.md) first — the slate scopes what is plausible and what is
already ruled out. Then open an issue describing the behavior you want, not the
implementation. What lands with a feature:

- an opt-in `[features]` key and an Options-page row (rule 1),
- gate rows pinning its anchor/marker surface (rule 4),
- [SMOKE-CHECKLIST.md](docs/SMOKE-CHECKLIST.md) checks if it changes something a player sees,
- one short entry in [CHANGELOG.md](CHANGELOG.md).

### Building and testing

[docs/building.md](docs/building.md) has the full toolchain story; the short version:

```sh
cmake -S . -B build -G Ninja -DCMAKE_TOOLCHAIN_FILE=cmake/mingw-i686.cmake
cmake --build build
```

On Windows, `tools/build-local-win11.ps1` sets up MSYS2's i686 toolchain and runs the same
gates CI runs. GitHub CI builds every release tag and ships the stripped
`d2s-<sha>.exe` plus the linker map (load-bearing for crash symbolisation). Run
[`tools/docs_gate.py`](tools/docs_gate.py) and
[`tools/check-build.sh`](tools/check-build.sh) before opening a PR — green is the bar.

### PR checklist

- [ ] `tools/docs_gate.py` green and `tools/check-build.sh` builds clean
- [ ] fork edits marked (`VP-BEGIN`/`VP-END`) or confined to fork-only TUs
- [ ] new feature = ini key + Options row + gate rows (+ SMOKE checks if visible)
- [ ] CHANGELOG carries one short entry
- [ ] LF endings preserved; `D2VP_ROUND` bumped if the PR is a code round
- [ ] realm-side keys documented for the D2GS; no game data added

### The docs lanes

Human-facing docs stay short: [README.md](README.md), [CHANGELOG.md](CHANGELOG.md),
[SMOKE-CHECKLIST.md](docs/SMOKE-CHECKLIST.md). The engineering detail lives in the agent lane:
[FEATURES.md](docs/FEATURES.md) (the slate), [handoff.md](docs/handoff.md) (the live work log),
[HISTORY.md](docs/HISTORY.md) (the verbatim archive) and [plans/](plans/). A behavior change
puts one line in the human lane and the detail in the agent lane.

## If you want to help port the game to Linux

Goal 2 lives on the **[`linux` branch](https://github.com/VTSTech/D2VP-QoL/tree/linux)**:
**`d2linux`**, a native Linux ELF that *is* the game host — no Windows, no Wine, no PE.
It shares `main`'s recovered game source but swaps the Windows host layer for an SDL3
one ([`platform/linux/`](https://github.com/VTSTech/D2VP-QoL/tree/linux/platform/linux)
on that branch), keeps the game code i386 (the decompiled logic assumes the 32-bit x86
ABI), and is verified by behavior — no byte-match is possible for a port. Its charter,
mission split, milestone ladder and build instructions are in
[`docs/linux-port.md`](https://github.com/VTSTech/D2VP-QoL/blob/linux/docs/linux-port.md)
on that branch. The two tracks must not break each other: a game-source change made *for*
Linux is `#ifdef`-guarded and has to leave the Windows PE build byte-identical — so
branch off `linux` and start from its docs, not from `main`.

## License

MIT — see [LICENSE](LICENSE); code under `3rdparty/` keeps its own license. By
contributing you agree your work is released under it.
