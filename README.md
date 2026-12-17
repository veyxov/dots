# dots

Dotfiles for macOS and Linux, managed with [chezmoi](https://chezmoi.io).

## Layout

- `mac/` — macOS setup:
  - `home/` — macOS chezmoi source state. Targets `~`:
    `dot_config/` → `~/.config/`, plus `dot_zshenv`, `Library/`, etc.
  - `Brewfile` — Homebrew packages and casks (`brew bundle`).
  - `macos/launchdaemons/` — LaunchDaemon plists for kanata and the
    Karabiner VirtualHIDDevice daemon.
  - `macos/install-kanata.sh` — installs the pinned DriverKit driver (6.2.0,
    what kanata 1.12 needs) and bootstraps both daemons; run manually. Kanata
    then starts at every boot. Left Shift + Right Shift toggles plain QWERTY
    for games and video. Tap Right Cmd for Neru hints (click by label). Hold it for the WIN layer
    (right-hand lower row there = Neru grid/scroll/recursive/bisect/vim/monitor):
    `q w e r` = workspace 1-4, `o p [ ]` = move window left/down/up/right, Space or
    Left Shift sends it to a workspace, left thumb `x c v` = previous window / next window /
    previous workspace (see `rift/config.toml`). `kr` restarts kanata.
    After `brew upgrade kanata`, re-grant Input Monitoring and Accessibility to the new binary.
  - `macos/defaults.sh` — Finder/Dock/trackpad/keyboard/screenshot defaults,
    not applied automatically; run manually with `./mac/macos/defaults.sh`.
- `linux/` — Arch Linux setup:
  - `home/` — Linux chezmoi source state.
  - `pacman/etc/pacman.d/hooks/precommit.hook` is system-level and remains a
    manual install; chezmoi manages only home-relative Linux files.
- `install.sh` — bootstrap: clone the repo, choose the OS-specific chezmoi
  source state, then run `chezmoi apply`.
- `qmk/` — QMK keyboard firmware/layout.
- `bin/`, `sony/` — personal utility scripts.

## Usage

The bootstrap requires Git/SSH access and an installed `chezmoi`; it does
not install package managers. On a new Mac, install the Brewfile packages
and launch Firefox once to create its profile before applying the home
configuration. Neovim's configuration is maintained in a separate repository.

```sh
brew bundle --file mac/Brewfile       # macOS packages
./install.sh                         # select the OS source and apply dotfiles
ya pkg install                        # yazi plugins and flavors from package.toml
brew services start colima            # Docker engine VM at login (vz, virtiofs, Rosetta; see below)

# Explicit source roots; use the one for the current operating system.
chezmoi -S "$HOME/dots/mac/home" diff
chezmoi -S "$HOME/dots/mac/home" apply
chezmoi -S "$HOME/dots/linux/home" diff
chezmoi -S "$HOME/dots/linux/home" apply
```

Edit the source tree for the target OS, then use the matching explicit
`chezmoi -S ... apply` command.

Docker runs in Colima. Create the VM once with
`colima start --vm-type vz --vz-rosetta --mount-type virtiofs --cpu 6 --memory 8 --disk 80`;
`brew services start colima` then reuses that config at every login.

## Maintenance and discoveries

Run `brew bundle check --file mac/Brewfile --no-upgrade --verbose` to check
for missing packages without upgrading them. Review `chezmoi -S ... diff`
before applying: live configuration can contain changes not yet in this repo.

Use `./bin/update.sh --check` to refresh Homebrew metadata and preview available
versions without installing anything. Run `./bin/update.sh` to upgrade Homebrew
packages and Neovim plugins, then see actual installed version changes and release
news. GitHub release excerpts are best effort; other packages show upstream links.
The updater requires `brew`, `python3`, `sudo`, `nvim`, `uv`, and `zsh` on `PATH`; it also upgrades uv tools and antidote bundles.
