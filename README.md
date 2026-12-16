# dots

Dotfiles for macOS and Linux, managed with [chezmoi](https://chezmoi.io).

## Layout

The repo lives at `~/dots`. That path is fixed: `hyprland.lua` calls the
`sony/` scripts through it and the pacman hook writes into it.

- `mac/` — macOS:
  - `home/` — macOS chezmoi source state, targets `~`. Includes `dot_config/`
    (kitty, kanata, git, jj, zsh, ...), the agent configs `dot_claude*`,
    `dot_codex` and `dot_agents`, Firefox, `Library/`, and the
    `run_onchange_*` scripts.
  - `Brewfile` — Homebrew packages and casks (`brew bundle`).
  - `macos/` — manual system-level installs, never touched by chezmoi:
    - `launchdaemons/` — LaunchDaemon plists for kanata and the Karabiner
      VirtualHIDDevice daemon.
    - `install-kanata.sh` — installs the pinned DriverKit driver (6.2.0,
      what kanata 1.12 needs) and bootstraps the driver daemon. Kanata Bar
      manages Kanata itself. Open it with `kr`, then use its menu bar
      Start/Stop controls. Grant Accessibility when prompted. Remapping and
      crash restarts are off by default; Launch at Login can be enabled in
      the app menu. The installer disables the legacy Kanata LaunchDaemon.
    - `defaults.sh` — Finder/Dock/trackpad/keyboard/screenshot defaults; run
      manually with `./mac/macos/defaults.sh`.
- `linux/` — Arch Linux:
  - `home/` — Linux chezmoi source state. Hyprland (`hypr/hyprland.lua`) is the
    daily compositor; `niri/config.kdl` is a trial port with the same keys
    (`sudo pacman -S niri xwayland-satellite`, `niri validate`, then pick niri
    at login).
  - `pkglist.txt` — explicit package list, rewritten by the pacman hook.
    Restore with `yay -S --needed - < linux/pkglist.txt`.
  - `pacman/etc/pacman.d/hooks/pkglist.hook` — manual install into `/etc`
    (replace the installed copy by hand after changes).
- `qmk/` — overlay for a `qmk_firmware` checkout. `reflash.sh` symlinks the
  keyboard into it. Keymap docs are in `keymaps/veyxov`.
- `docs/` — `keyboard/` (keymap-drawer layout; regenerate with
  `uvx --from keymap-drawer keymap draw -j docs/keyboard/imperial44.json docs/keyboard/layout.yaml -o docs/keyboard/layout.svg`)
  and [`macbook-power-research.md`](docs/macbook-power-research.md).
- `bin/` — macOS updater (`update.sh`, see Maintenance).
- `sony/` — Linux headphone scripts, bound in Hyprland.
- `install.sh` — bootstrap: clone the repo, write chezmoi's `sourceDir` for
  the current OS, run `chezmoi apply`.
- `CLAUDE.md` — instructions for coding agents.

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

chezmoi diff
chezmoi apply
```

`install.sh` writes `sourceDir` for the current OS into chezmoi's config on a
fresh machine. The root `.chezmoiroot` points at `mac/home`, so a config with
`sourceDir = "~/dots"` also resolves to the macOS tree; on Linux use
`chezmoi -S ~/dots/linux/home`.

Edit the source tree for the target OS, review `chezmoi diff`, then apply.

Docker runs in Colima. Create the VM once with
`colima start --vm-type vz --vz-rosetta --mount-type virtiofs --cpu 6 --memory 8 --disk 80`;
`brew services start colima` then reuses that config at every login.

## Maintenance and discoveries

Run `brew bundle check --file mac/Brewfile --no-upgrade --verbose` to check
for missing packages without upgrading them. Review `chezmoi diff`
before applying: live configuration can contain changes not yet in this repo.

Use `./bin/update.sh --check` to refresh Homebrew metadata and preview available
versions without installing anything. Run `./bin/update.sh` to upgrade Homebrew
packages and Neovim plugins, then see actual installed version changes and release
news. GitHub release excerpts are best effort; other packages show upstream links.
The updater requires `brew`, `python3`, `sudo`, `nvim`, `uv`, and `zsh` on `PATH`; it also upgrades uv tools and antidote bundles.
