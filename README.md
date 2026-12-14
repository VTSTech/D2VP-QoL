<img width="954" height="815" alt="image" src="https://github.com/user-attachments/assets/d38e5867-2536-488f-b102-8ecd4d8fd6eb" />
<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/bd850c32-2a98-477f-bda9-a22e41d18bbd" />
<img width="1536" height="863" alt="image" src="https://github.com/user-attachments/assets/c1302bd8-0544-4810-9b23-b53554312a32" />
<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/999da238-d2f1-4c83-9a01-910daeea65a2" />
<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/210a2162-a30e-4e84-a3eb-d51d8165f79d" />
<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/416c240a-8f74-48d0-8749-285b3af1a315" />
<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/ef801a70-22e2-4928-b748-54071d9b09d6" />

# D2VP Vanilla+QoL

<a href="https://madeopenly.com/?t=325ab9ffa5494159843c9f9999b41dc3" title="Made Openly: Mostly AI">
  <img src="https://madeopenly.com/b/325ab9ffa5494159843c9f9999b41dc3.svg?l=mostly-ai&s=dark&z=small&v=robot&m=robot"
       width="88" height="31" alt="Made Openly: Mostly AI">
</a>

[![Release](https://img.shields.io/badge/release-0.0.9--R245-8f2b2b)](https://github.com/VTSTech/D2VP-QoL/releases/latest)
[![Build](https://github.com/VTSTech/D2VP-QoL/actions/workflows/build.yml/badge.svg)](https://github.com/VTSTech/D2VP-QoL/actions/workflows/build.yml)
[![Discord](https://img.shields.io/badge/Discord-join%20the%20chat-5865F2?logo=discord&logoColor=white)](https://discord.gg/sv2n5bBbA)

**Setup & play guide: [d2vp.vts-tech.org](https://d2vp.vts-tech.org)** — install steps, screenshots, the full feature list, and how to join the realm.

Diablo II: Lord of Destruction 1.14d with a crash-fix and Quality-of-Life layer maintained by VTSTech directly in the source. True in-game widescreen (not stretched), 60 FPS, auto gold, item-level tooltips, shared stash, and more — all opt-in. No balance changes, no save-format changes, 100% compatible with retail 1.14d saves.

## Install

1. Download the [latest release](https://github.com/VTSTech/D2VP-QoL/releases/latest)
2. Extract into your Diablo II: LoD 1.14d folder (next to `Game.exe`)
3. Run `D2VP-Launcher.exe` (it sits next to `d2vp.exe`) — tick your options and hit **Play D2VP**

**Upgrading:** extract over the previous install — saves and `d2vp.ini` carry over.

## The launcher

`D2VP-Launcher.exe` (bundled at the release root, next to `d2vp.exe`) is a small standalone GUI (no Python, no installer, no admin rights) that covers everything a player needs:

- **Launch options** — windowed (`-w`), skip intros (`-nointro`), Glide3xVK renderer (`-3dfx`), skip to Battle.net (`-skiptobnet`), perspective camera, and any of `-act1`…`-act5` (tick one or more; nothing is passed if you tick none)
- **Resolution** — 640x480, 800x600, 1280x720, 1344x700, 1366x768, 1920x1080
- **Battle.net realm** — shows the current gateway, one click to point at **d2vp.vts-tech.org**, one click to restore retail Battle.net
- **Vanilla+QoL Options** — every `d2vp.ini` key as a toggle, written straight to the file (the game hot-reloads within ~2 s)
- **Shaders** — **Install libretro Shaders** downloads the [slang-shaders](https://github.com/libretro/slang-shaders) pack into `shaders\`; **Configure Shaders** writes `d2slangvk.conf` (active preset + all eight `preset_N` slots, seeded from the existing file). In game with `-3dfx`: **Shift+V** opens the Glide3xVK overlay to switch shaders live, **Ctrl+←/→** cycles presets

It ships in the release archive beside `d2vp.exe` — nothing to install, nothing to run first.

## Play on the realm

The realm is live at **d2vp.vts-tech.org** (open-source [d2-opensource-server](https://github.com/VTSTech/d2-opensource-server), with D2VP-QoL compiled in). Run the launcher, click **Use d2vp.vts-tech.org**, then **Play D2VP**.

Full walkthrough at [d2vp.vts-tech.org](https://d2vp.vts-tech.org).

## Features (opt-in; four default On)

Press **Esc → Options → "Vanilla+ Options"** to toggle in-game (hot-re-read every ~2 s), or set the `d2vp.ini` key. Everything is OFF by default except **Portable Saves**, **No Panel World Shift**, **Unlock FPS** and **FPS Interpolation**.

| Feature | `d2vp.ini` key | What it does |
| --- | --- | --- |
| Show Items Toggle | `[features] alt_toggle` | Alt press flips ground-item labels on/off |
| Portable saves | `[features] portable_save` | Saves read/write `<game folder>\save` (registry untouched) — default On |
| Auto Gold Pickup | `[features] auto_gold` | Gold collected automatically when walking over piles |
| Persistent Globe Text | `[features] globe_persistent` | Life/Mana readout stays visible without hovering |
| Item Level Tooltips | `[features] item_ilvl` | Appends ` (N)` to item name on tooltips |
| Shared Stash | `[features] shared_stash` | 100 shared pages; per-account private pool on realms, shared across your characters |
| No Panel World Shift | `[features] no_panel_shift` | World stays in place when panels open — default On |
| Mana Burn Fix | `[features] mana_burn_fix` | Fixes retail's Mana Burn bug to match D2R post-2.4 |
| Shift Item Compare | `[features] shift_compare` | Shift+hover shows equipped item comparison |
| Ctrl Click Transfer | `[features] ctrl_click_xfer` | Ctrl+Click moves items inventory↔stash (D2R parity) |
| Extended Stats | `[features] extended_stats` | Character screen gains Extended tab with hidden stats |
| Unlock FPS | `[features] unlock_fps` | ~60 FPS present while game stays 25 Hz (default On) |
| FPS Interpolation | `[features] unlock_fps_interp` | World glides between game ticks (default On) |
| Automap Clock | `[features] automap_clock` | Shows session time and system clock on automap |
| Transparent HUD | `[features] transparent_hud` | Bottom bar background, run/menu buttons hidden |
| Camera Zoom | `[features] camera_zoom` | Press **Z** to zoom world (1.0→1.25→1.5→1.0) |
| Palette 37 Tints | `[features] palette_37` | 8 tint rows retail never rendered now appear on champions/uniques |
| Gamble Refresh | `[features] gamble_refresh` | Gamble panel's blank 3rd slot becomes a **Refresh** button that re-rolls the vendor's inventory |
| Shader Overlay | `-3dfx` + **Shift+V** | Browse and switch libretro shaders live (Glide3xVK renderer) |

## Build

```sh
cmake -S . -B build -G Ninja -DCMAKE_TOOLCHAIN_FILE=cmake/mingw-i686.cmake
cmake --build build  # -> build/d2.exe
```

See [docs/building.md](docs/building.md) for details.

## Links

- [d2vp.vts-tech.org](https://d2vp.vts-tech.org) — setup & play guide
- [CHANGELOG.md](CHANGELOG.md) · [docs/FEATURES.md](docs/FEATURES.md) — release history & feature detail
- [CONTRIBUTING.md](CONTRIBUTING.md) · [LICENSE](LICENSE) (MIT)

---

*D2VP Vanilla+QoL is a fork of [Redivivus](https://github.com/jaenster/redivivus) with Vanilla+QoL enhancements by VTSTech.*
