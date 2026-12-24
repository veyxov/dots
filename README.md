# dots

Dotfiles for macOS, managed with [chezmoi](https://chezmoi.io).

## Layout

The repo lives at `~/dots`. That path is fixed: `.zshrc` puts `~/dots/bin`
on `PATH` and the archived Linux configs call scripts through it.

- `mac/` — macOS:
  - `home/` — macOS chezmoi source state, targets `~`. Includes `dot_config/`
    (kanata, rift, git, zsh, ...), the agent configs `dot_claude*`,
    `dot_codex` and `dot_agents`, Firefox, `Library/`, and the
    `run_onchange_*` scripts.
  - `Brewfile` — Homebrew packages and casks (`brew bundle`).
  - `macos/` — manual system-level installs, never touched by chezmoi:
    - `launchdaemons/` — LaunchDaemon plists for kanata and the Karabiner
      VirtualHIDDevice daemon.
    - `install-kanata.sh` — installs the pinned DriverKit driver (6.2.0,
      what kanata 1.12 needs) and bootstraps the driver, kanata and watchdog
      daemons. Restart kanata with `kr`.
    - `defaults.sh` — Finder/Dock/trackpad/keyboard/screenshot defaults; run
      manually with `./mac/macos/defaults.sh`.
- `archive/linux/` — the old Arch setup, kept for reference and no longer
  maintained: chezmoi source in `home/` (Hyprland Lua config, a niri trial
  port), `pkglist.txt`, the pacman hook and the `sony/` headphone scripts.
  Apply it with `chezmoi -S ~/dots/archive/linux/home`.
- `qmk/` — overlay for a `qmk_firmware` checkout. `reflash.sh` symlinks the
  keyboard into it. Keymap docs are in `keymaps/veyxov`.
- `docs/` — [`keyboard/lessons.md`](docs/keyboard/lessons.md) (why the layout is
  the way it is) and [`macbook-power-research.md`](docs/macbook-power-research.md).
- `bin/` — macOS updater (`update.sh`, see Maintenance) and Kanata tools:
  `kanata-layout.py` draws the laptop layout, `kanata-test.py` checks its
  behaviour, `kanata-timing.html` measures chord and hold timing.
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
`sourceDir = "~/dots"` also resolves to the macOS tree.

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
news. GitHub release excerpts are best effort; other packages show upstream links. It ends with
`chezmoi status`, so edits made directly to live files get noticed: a file marked
in the first column changed live and needs folding back before `chezmoi apply`.
The updater requires `brew`, `python3`, `sudo`, `nvim`, `uv`, and `zsh` on `PATH`; it also upgrades uv tools and antidote bundles.
