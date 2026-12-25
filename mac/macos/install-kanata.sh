#!/bin/sh
# Installs the pinned Karabiner DriverKit driver and the kanata LaunchDaemons.
# Idempotent; run manually: ./mac/macos/install-kanata.sh (asks for sudo).
# Pinned to 8.0.0, the version kanata 1.13 is built against. Bump only together
# with kanata: a client and daemon of different protocols never connect.
set -e

VERSION=8.0.0
SHA256=0d412ea49613b70a981d816461dc3019b84a9659fde0a156939697283a61a7ac
SCRIPT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
DAEMONS=/Library/LaunchDaemons
VHID=org.pqrs.Karabiner-VirtualHIDDevice-Daemon
APP_DIR="/Library/Application Support/org.pqrs/Karabiner-DriverKit-VirtualHIDDevice"

case "$(/opt/homebrew/bin/kanata --version)" in
  "kanata 1."[0-9]|"kanata 1."[0-9].*|"kanata 1.1"[0-2].*) echo "driver $VERSION needs kanata 1.13 or newer" >&2; exit 1 ;;
esac

installed=$(/usr/libexec/PlistBuddy -c 'Print :CFBundleShortVersionString' \
  "$APP_DIR/Applications/Karabiner-VirtualHIDDevice-Daemon.app/Contents/Info.plist" 2>/dev/null || true)

if [ "$installed" != "$VERSION" ]; then
  tmp=$(mktemp -d)
  trap 'rm -rf "$tmp"' EXIT
  pkg="Karabiner-DriverKit-VirtualHIDDevice-$VERSION.pkg"
  curl -fsSL -o "$tmp/$pkg" \
    "https://github.com/pqrs-org/Karabiner-DriverKit-VirtualHIDDevice/releases/download/v$VERSION/$pkg"
  echo "$SHA256  $tmp/$pkg" | shasum -a 256 -c -
  pkgutil --check-signature "$tmp/$pkg" | grep -q 'Developer ID Installer: Fumihiko Takayama (G43BCU2T37)'
  sudo launchctl bootout "system/$VHID" 2>/dev/null || true
  sudo installer -pkg "$tmp/$pkg" -target /
fi
# Outside the version check so a failed or unapproved activation is retried on rerun.
/Applications/.Karabiner-VirtualHIDDevice-Manager.app/Contents/MacOS/Karabiner-VirtualHIDDevice-Manager activate

sudo launchctl enable system/dev.kanata.kanata
for label in "$VHID" dev.kanata.kanata dev.kanata.watchdog; do
  sudo install -m 644 -o root -g wheel "$SCRIPT_DIR/launchdaemons/$label.plist" "$DAEMONS/$label.plist"
  # --wait: bootstrap fails while the old job is still shutting down
  sudo launchctl bootout --wait "system/$label" 2>/dev/null || true
  sudo launchctl bootstrap system "$DAEMONS/$label.plist"
done
