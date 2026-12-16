if status is-interactive
    set -g fish_key_bindings fish_vi_key_bindings
    set -g fish_greeting

    zoxide init fish | source

    fzf_configure_bindings --directory=ctrl-e

    alias d="z"
    alias n="nvim"

    alias nd="zi"
    alias fl="cd ~/dots && lazygit"

    alias g="lazygit"
    alias s="ls"
    alias ssh="kitten ssh"
end

set -gx DOTNET_ROOT /usr/share/dotnet
fish_add_path -aP $DOTNET_ROOT ~/.dotnet/tools ~/.local/roslyn/lib/net10.0 ~/.local/roslyn/content/LanguageServer/linux-x64

# vi cursor shapes; force skips fish's terminal-support detection
set -g fish_vi_force_cursor 1
set -g fish_cursor_default block
set -g fish_cursor_insert line blink
set -g fish_cursor_replace_one underscore

function y
    set tmp (mktemp -t "yazi-cwd.XXXXXX")
    command yazi $argv --cwd-file="$tmp"
    if read -z cwd < "$tmp"; and [ "$cwd" != "$PWD" ]; and test -d "$cwd"
        builtin cd -- "$cwd"
    end
    command rm -f -- "$tmp"
end
