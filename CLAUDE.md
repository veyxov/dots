# Claude instructions

- Never add `Co-Authored-By` trailers, "Generated with Claude Code" lines, or any AI attribution to commit messages, PR bodies, or code.

## Repo map

- `mac/home` and `linux/home` are the chezmoi source states for macOS and Arch. Edit the one for the target OS.
- Never `chezmoi apply` without reviewing `chezmoi diff` first; live config may hold changes not yet in the repo.
- `mac/macos` and `linux/pacman` are installed by hand, not by chezmoi.
- `qmk/` is an overlay symlinked into a `qmk_firmware` checkout by `reflash.sh`, not a full firmware tree.
- Repo path `~/dots` is fixed; see README.md for the full layout.
