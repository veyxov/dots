#!/bin/sh
# Bootstrap: clone this repo (if not already) and let chezmoi deploy it.
set -eu

for c in git chezmoi; do
  command -v "$c" >/dev/null || { echo "missing $c" >&2; exit 1; }
done

DOTS_DIR="${HOME}/dots"

case "$(uname -s)" in
  Darwin) SOURCE_SUBDIR="mac/home" ;;
  Linux) SOURCE_SUBDIR="archive/linux/home" ;;
  *)
    echo "Unsupported operating system: $(uname -s)" >&2
    exit 1
    ;;
esac

if [ ! -d "$DOTS_DIR" ]; then
  git clone git@github.com:veyxov/dots.git "$DOTS_DIR" ||
    git clone https://github.com/veyxov/dots.git "$DOTS_DIR"
elif [ ! -d "$DOTS_DIR/.git" ]; then
  echo "$DOTS_DIR exists but is not a git checkout" >&2
  exit 1
fi

CONF="${HOME}/.config/chezmoi/chezmoi.toml"
# don't clobber an existing config (it may hold [data] etc.)
if [ ! -f "$CONF" ]; then
  mkdir -p "${HOME}/.config/chezmoi"
  cat > "$CONF" <<EOT
sourceDir = "${DOTS_DIR}/${SOURCE_SUBDIR}"
EOT
fi

chezmoi -S "${DOTS_DIR}/${SOURCE_SUBDIR}" apply --verbose
