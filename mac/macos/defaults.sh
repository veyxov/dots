#!/bin/sh
# macOS system defaults. Idempotent, safe to re-run.
# Not applied automatically by chezmoi — run manually: ./mac/macos/defaults.sh
set -e

# Finder
defaults write NSGlobalDomain AppleShowAllExtensions -bool true
defaults write com.apple.finder ShowPathbar -bool true
defaults write com.apple.finder ShowStatusBar -bool true
defaults write com.apple.finder FXDefaultSearchScope -string "SCcf" # search current folder
defaults write com.apple.desktopservices DSDontWriteNetworkStores -bool true
defaults write com.apple.desktopservices DSDontWriteUSBStores -bool true

# Dock
defaults write com.apple.dock autohide -bool true
defaults write com.apple.dock tilesize -int 128
defaults write com.apple.dock show-recents -bool false
defaults write com.apple.dock wvous-br-corner -int 1 # bottom-right: no action
defaults write com.apple.dock wvous-br-modifier -int 0

# Trackpad
defaults write com.apple.AppleMultitouchTrackpad Clicking -bool false # no tap to click
defaults -currentHost write NSGlobalDomain com.apple.mouse.tapBehavior -int 0
defaults write com.apple.AppleMultitouchTrackpad TrackpadThreeFingerDrag -bool true

# Keyboard: fast repeat
defaults write NSGlobalDomain KeyRepeat -int 2
defaults write NSGlobalDomain InitialKeyRepeat -int 15

# Snappiness: cut animations
defaults write NSGlobalDomain NSAutomaticWindowAnimationsEnabled -bool false
defaults write com.apple.dock expose-animation-duration -float 0.1
defaults write com.apple.dock launchanim -bool false

# Menu bar
defaults write com.apple.controlcenter BatteryShowPercentage -bool true
defaults write com.apple.Spotlight MenuItemHidden -bool true # Vorssaint command bar is the launcher

killall Finder Dock SystemUIServer 2>/dev/null || true

echo "Done. Some changes (trackpad, keyboard repeat) may need logout/restart to fully apply."
