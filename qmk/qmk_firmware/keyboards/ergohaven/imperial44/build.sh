#!/usr/bin/env bash
# Compile ergohaven/imperial44:veyxov in Docker and print the firmware size. Never flashes.
# Usage: ./build.sh [keyboard_dir]   (default: this directory)
# One-time setup:
#   git clone --depth 1 https://github.com/qmk/qmk_firmware ~/.cache/qmk_firmware
#   git -C ~/.cache/qmk_firmware submodule update --init --depth 1 lib/chibios lib/chibios-contrib lib/pico-sdk lib/printf lib/lufa lib/googletest
set -euo pipefail

KB_DIR="$(cd -- "${1:-$(dirname -- "${BASH_SOURCE[0]}")}" && pwd)"
QMK_HOME="${QMK_HOME:-$HOME/.cache/qmk_firmware}"
OUT="${OUT:-$QMK_HOME/.build/imperial44}"
[[ -d "$QMK_HOME/lib/chibios/os" ]] || { echo "QMK tree missing at $QMK_HOME (see setup above)" >&2; exit 1; }
mkdir -p "$OUT"

# The keyboard dir is mounted read-only into the QMK tree; build output goes to $OUT.
docker run --rm \
    -v "$QMK_HOME:/qmk_firmware" \
    -v "$KB_DIR:/qmk_firmware/keyboards/ergohaven/imperial44:ro" \
    -v "$OUT:/out" \
    -w /qmk_firmware qmkfm/qmk_cli \
    sh -c 'qmk compile -kb ergohaven/imperial44 -km veyxov -e BUILD_DIR=/tmp/build && cp /tmp/build/*.uf2 /tmp/build/*.elf /out/ &&
           arm-none-eabi-size /out/*.elf'
ls -l "$OUT"/*.uf2
