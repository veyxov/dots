#!/usr/bin/env bash
# Build and run the keymap host tests in Docker (QMK's gtest framework). Same QMK tree as ../../../build.sh.
set -euo pipefail
KB_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/../../.." && pwd)"
QMK_HOME="${QMK_HOME:-$HOME/.cache/qmk_firmware}"
docker run --rm \
    -v "$QMK_HOME:/qmk_firmware" \
    -v "$KB_DIR:/qmk_firmware/keyboards/ergohaven/imperial44:ro" \
    -v "$KB_DIR/keymaps/veyxov/tests:/qmk_firmware/tests/veyxov:ro" \
    -w /qmk_firmware qmkfm/qmk_cli \
    make test:veyxov BUILD_DIR=/tmp/build COLOR=false
