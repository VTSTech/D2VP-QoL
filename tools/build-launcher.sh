#!/usr/bin/env bash
# Build D2VP-Launcher.exe - a pure C Win32 GUI launcher (no Python, no runtime).
#
# The exe is a single small binary: an animated banner (the Diablo II
# Resurrected GIF, 111 frames extracted at build time and embedded as BMP
# resources), options (-w, -nointro, -3dfx), starting act (-act1..-act5),
# current realm display, buttons to set d2vp.vts-tech.org or restore the
# original Battle.net gateways, and Play D2VP.
#
# Requirements: mingw-w64 (g++ + windres), python3 + Pillow (frame extraction).
# Output: tools/D2VP-Launcher.exe  (gitignored)
set -euo pipefail

HERE="$(cd "$(dirname "$0")" && pwd)"
OUT="$HERE/D2VP-Launcher.exe"
GIF="${1:-https://media.tenor.com/pjLsAVyJPwwAAAAd/diablo-ii-remaster-resurrected.gif}"
FRAMES="$HERE/frames"

command -v i686-w64-mingw32-g++    >/dev/null || { echo "missing i686-w64-mingw32-g++" >&2; exit 2; }
command -v i686-w64-mingw32-windres >/dev/null || { echo "missing i686-w64-mingw32-windres" >&2; exit 2; }
python3 -c "import PIL" 2>/dev/null || { echo "missing Pillow: pip3 install pillow" >&2; exit 2; }

# --- 1. extract the GIF frames as 200x150 BMPs ------------------------------
rm -rf "$FRAMES" && mkdir -p "$FRAMES"
if [ -f "$GIF" ]; then
  GIF_PATH="$GIF"
else
  GIF_PATH="${TMPDIR:-/tmp}/d2vp-banner.gif"
  [ -f "$GIF_PATH" ] || curl -sL -o "$GIF_PATH" "$GIF"
fi
python3 - "$GIF_PATH" "$FRAMES" <<'EOF'
import sys
from PIL import Image
im = Image.open(sys.argv[1])
frames = []
try:
    while True:
        frames.append(im.convert("RGB").resize((320, 240), Image.LANCZOS))
        im.seek(im.tell() + 1)
except EOFError:
    pass
for i, f in enumerate(frames):
    # 8-bit palette BMP: ~3x smaller than 24-bit with no visible loss for
    # this art, and LoadImage() reads it fine. Keeps the exe small.
    f.convert("P", palette=Image.ADAPTIVE, colors=256).save(
        "%s/frame%03d.bmp" % (sys.argv[2], i))
print("extracted %d frames" % len(frames))
EOF

# --- 2. compile the resources (icon/version + frames) -----------------------
i686-w64-mingw32-windres -I "$HERE" -O coff "$HERE/launcher.rc" "$HERE/launcher.res"

# --- 3. compile the launcher ------------------------------------------------
# Build tag from D2VP/d2_boot.h's D2VP_ROUND, so the launcher and the client
# always report the same round.
BOOT_H="$HERE/../D2VP/d2_boot.h"
ROUND="$(sed -n 's/^#define D2VP_ROUND "\([0-9]*\)".*/\1/p' "$BOOT_H")"
[ -n "$ROUND" ] || { echo "could not read D2VP_ROUND from $BOOT_H" >&2; exit 2; }

# -static -static-libgcc -static-libstdc++: no libgcc_s_dw2-1.dll /
# libwinpthread-1.dll dependency on the player's PC. Imports end up
# ADVAPI32/GDI32/KERNEL32/msvcrt/USER32 only - all stock Windows.
i686-w64-mingw32-g++ -O2 -mwindows -static -static-libgcc -static-libstdc++ \
    -DD2VP_BUILD_TAG="\"D2VP-R${ROUND}\"" \
    "$HERE/D2VP-Launcher.c" "$HERE/launcher.res" \
    -o "$OUT" -lshell32
echo "built $OUT ($(du -h "$OUT" | cut -f1)) - zero dependency - D2VP-R${ROUND}"