# Claude instructions

- Never add `Co-Authored-By` trailers, "Generated with Claude Code" lines, or any AI attribution to commit messages, PR bodies, or code.

## Repo map

- `mac/home` is the chezmoi source state for macOS, the only machine in use.
- `archive/linux` is the old Arch setup, kept for reference. Do not maintain it unless asked.
- Never `chezmoi apply` without reviewing `chezmoi diff` first; live config may hold changes not yet in the repo.
- `mac/macos` is installed by hand, not by chezmoi.
- `qmk/` is an overlay symlinked into a `qmk_firmware` checkout by `reflash.sh`, not a full firmware tree.
- Repo path `~/dots` is fixed; see README.md for the full layout.
