-- Hyprland >= 0.57 reads only hyprland.lua. Check after edits: hyprctl reload && hyprctl configerrors

hl.monitor({ output = "eDP-1", disabled = true })
hl.monitor({ output = "DP-2", mode = "3840x2160@100", position = "0x0", scale = 2 })

hl.config({
    general = {
        gaps_in     = 0,
        gaps_out    = 0,
        border_size = 0,
        layout      = "scrolling",
    },
    decoration = {
        dim_inactive = true,
        dim_strength = 0.35,
        shadow       = { enabled = false },
    },
    misc = {
        force_default_wallpaper = 0,
        disable_hyprland_logo   = true,
    },
    input = {
        kb_layout  = "us,rus",
        kb_options = "grp:shifts_toggle",
    },
})

hl.animation({ leaf = "workspaces", enabled = false })

local mod = "SUPER"
local function run(keys, cmd, flags) hl.bind(keys, hl.dsp.exec_cmd(cmd), flags) end

-- Windows and workspaces
hl.bind(mod .. " + F5",        hl.dsp.window.resize({ x = -50, y = 0, relative = true }))
hl.bind(mod .. " + F24",       hl.dsp.focus({ workspace = "previous" }))
hl.bind(mod .. " + T",         hl.dsp.focus({ urgent_or_last = true }))
hl.bind(mod .. " + SHIFT + T", hl.dsp.window.move({ workspace = "special:scratch" }))
hl.bind(mod .. " + D",         hl.dsp.workspace.toggle_special("scratch"))
hl.bind(mod .. " + F",         hl.dsp.window.fullscreen({ mode = "fullscreen" }))
-- Tell the client it is fullscreen without resizing the window
hl.bind(mod .. " + SHIFT + F", hl.dsp.window.fullscreen_state({ internal = 0, client = 2 }))
hl.bind(mod .. " + N",         hl.dsp.window.cycle_next())
hl.bind(mod .. " + C",         hl.dsp.window.close())
hl.bind(mod .. " + V",         hl.dsp.window.float({ action = "toggle" }))

for i = 1, 5 do
    hl.bind(mod .. " + " .. i,         hl.dsp.focus({ workspace = i }))
    hl.bind(mod .. " + SHIFT + " .. i, hl.dsp.window.move({ workspace = i }))
end

hl.bind(mod .. " + mouse_down", hl.dsp.focus({ workspace = "e+1" }))
hl.bind(mod .. " + mouse_up",   hl.dsp.focus({ workspace = "e-1" }))
hl.bind(mod .. " + mouse:272",  hl.dsp.window.drag(),   { mouse = true })
hl.bind(mod .. " + mouse:273",  hl.dsp.window.resize(), { mouse = true })

-- Apps
run(mod .. " + CTRL + right", "kitty")
run(mod .. " + L", "hyprlock")
run(mod .. " + R", "albert toggle")
run(mod .. " + P", "cliphist list | fuzzel --dmenu | cliphist decode | wl-copy")
run(mod .. " + S", "grim -t ppm - | satty --initial-tool crop --filename -")
run(mod .. " + X", "wl-kbptr -o modes=tile,bisect,click")
run(mod .. " + K", "wl-kbptr -o modes=floating,click")
run(mod .. " + M",         "~/dots/archive/linux/sony/sony_focus_mode.sh")
run(mod .. " + SHIFT + M", "~/dots/archive/linux/sony/sony_focus_mode_off.sh")

-- Media keys work on the lock screen; only volume and brightness repeat when held
local held, locked = { locked = true, repeating = true }, { locked = true }
run("XF86AudioRaiseVolume",  "wpctl set-volume @DEFAULT_AUDIO_SINK@ 5%+", held)
run("XF86AudioLowerVolume",  "wpctl set-volume @DEFAULT_AUDIO_SINK@ 5%-", held)
run("XF86MonBrightnessUp",   "brightnessctl s 10%+", held)
run("XF86MonBrightnessDown", "brightnessctl s 10%-", held)
run("XF86AudioMute",    "wpctl set-mute @DEFAULT_AUDIO_SINK@ toggle",   locked)
run("XF86AudioMicMute", "wpctl set-mute @DEFAULT_AUDIO_SOURCE@ toggle", locked)
run("XF86AudioPlay",  "playerctl play-pause", locked)
run("XF86AudioPause", "playerctl pause",      locked)
run("XF86AudioStop",  "playerctl stop",       locked)
run("XF86AudioNext",  "playerctl next",       locked)
run("XF86AudioPrev",  "playerctl previous",   locked)

hl.on("hyprland.start", function()
    for _, cmd in ipairs({
        "playerctld daemon", "hypridle", "waybar", "mako", "stretchly",
        "wl-paste --watch cliphist store", "~/.local/bin/setwall",
        "aw-qt", "aw-awatcher", "albert",
    }) do
        hl.exec_cmd(cmd)
    end
    hl.exec_cmd("firefox", { workspace = "1 silent" })
    hl.exec_cmd("kitty",   { workspace = "2 silent" })
    hl.exec_cmd("AyuGram", { workspace = "4 silent" })
end)

hl.window_rule({ match = { class = "^(albert)$" }, no_blur = true })
hl.window_rule({ match = { class = "^(kitty)$" },  no_blur = true })
