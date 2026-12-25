# What other people's layouts taught us

Sources: Jonas Hietala's full T-34 series and firmware, about 35 other first-person histories, 61 letter layouts scored on English and Tajik text, 50 published small keymaps, 36 laptop configs, 33 Cyrillic layouts, and typing studies (Aalto's 168,000 typists, Feit 2016). Checked against this Mac's key counts and Kanata's simulator in December 2026.

## Strengths and weaknesses we saw

| Idea | What it gave people | What went wrong | Here |
|---|---|---|---|
| New letter layout (Gallium, Graphite, Night, Enthium, Hands Down family) | Fewer same-finger pairs | Weeks of slow typing. Errors on swapped letters last longest | Keep Hands Down. With the adaptive keys its English same-finger rate is 0.27%, the best rival has 0.39%. Tajik ranks 8th of 61 |
| Home-row mods | All mods without moving | Misfires on rolls. Many people dropped them | One-shot mods on NAV |
| One-shot Shift on a thumb (Hietala, Callum) | No holding, no pinky | A forgotten Shift hits something later | Kept. Expires, and a second tap cancels it |
| Letter combos (Hietala, Ben Vallack) | Small board, rare letters close | Common pairs misfire above about 35 ms | Only rare letters and commands, 14 to 35 ms |
| Word combos, tap dance, leader keys | Fun | Mostly removed by their authors | Not used |
| Repeat key | Doubles without same-finger taps | Plain repeat loses modifiers | Kept, with modifier cases |
| Adaptive or "magic" keys | Remove awkward pairs | Break real words that contain the pair | Only rules that help more than they break |
| Letter on a layer thumb (T/NAV) | Frees a finger | A slow press opens the layer and loses the letter | Kept, guarded by `require-prior-idle` |
| Backspace on a thumb | Relief for the pinky | Several people moved it back | Pinky stays. Word delete is a chord, repeats on REP, and is on NAV |
| Enter as an easy combo | Fast | Sends half-written messages | Enter never sits on a key that follows T in a word |
| Left-hand actions for the mouse hand | No trips back to the keyboard | | Tab thumb held = WIN, NAV+`f` = Enter |
| Keyboard mouse layers | Work without a mouse | Slower than a mouse for most who tried | Neru hints for single clicks, mouse for the rest |
| Second script | Same keys for both scripts lowers the load | One toggle key means wrong-language starts | Letters match across scripts. REP makes ӣ ӯ ғ ҷ |

## Rules we work by

1. Fix lost letters and wrong sends before moving any key. They cost more than finger travel.
2. Same-finger pairs are the only large speed penalty in the typing data (33 to 73 ms). Rolls against alternation is a 5 to 20 ms argument and never justifies a move.
3. Change one habit at a time. People who changed everything at once report 3 to 4 months.
4. An additive key on a free slot costs nothing. A moved key costs weeks.
5. Test a timing change in both directions: typed text that opens a layer, and a wanted layer that types text. A longer hold fixes the first and breaks the second.

## Timing choices

| Setting | Value | Why |
|---|---|---|
| T held for NAV | 190 ms, and never within 135 ms of another key | 200 ms saves a few letters but makes arrows slower to reach. A guard of 180 ms blocks a third of the arrows pressed straight after a word |
| Space held for symbols | 210 ms, and never within 150 ms of another key | 225 ms misses more brackets than it saves letters |
| Keys that end the wait | Keys with no job on that layer | Adding rarely used symbols or H (Right arrow) to the list loses more than it saves |
| Tab thumb held for WIN | 175 ms, guard 120 ms | A shorter guard switches workspace when Tab is rolled into a letter mid-typing |
| Enter, Shift+Enter, Esc, word delete, copy, paste, Z | 30 ms chord window | Better than 20 to 25 ms if two fingers land 8 ms or more apart. 35 ms is better still from about 12 ms, so measure before going wider |
| Language | 35 ms | The chord skips a finger, so rolls rarely hit it |
| Tab chord | 14 ms | "nd" is common, and Tab has its own thumb key |
| Letter swaps | 300 ms, 200 ms for PM, none for AH, EH, UH and NH | The H swaps saved about 10 awkward pairs a day, worth well under a second, and broke up to 4 words a day in Latin Tajik |

Expected slips per day in simulation (typing mistakes, missed chords and missed holds, weighted by KeyStats counts):

| Typing | Before | These settings |
|---|---|---|
| 80 wpm, keys held 103 ms | 143 | 53 |
| 55 to 60 wpm, keys held 125 ms | 457 | 254 |

Neither the text nor the random timing was used for tuning. Trust the direction, not the size: the totals depend on how long this user holds keys and how far apart two chord fingers land (12 ms assumed), and neither is measured. `bin/kanata-timing.html` measures both in 3 minutes.

If keys turn out to be held about 120 ms or longer, use `tap-hold-release-keys` with 250 ms for T and Space, which opens the layer only when the next key is pressed and released inside the hold. In a slower simulation it halved the slips, and in a faster one it doubled them.

## Keyboard drops

The virtual keyboard driver drops Kanata when either side is silent for 5 seconds. Kanata reconnects within about a second, and the watchdog restarts it if it stays stuck.

Memory shortage is the likely cause. On 2026-12-23 a 16 GB job pushed swap to 19 GB, and the keyboard dropped 28 times in the ten minutes around it, then not once in the next three hours. In an earlier 25-minute sample all 5 drops came within 15 seconds of the heaviest memory decompression. Keep the memory limit of the Docker VM (OrbStack) low for the same reason.

Both keyboard daemons run as `Interactive`, as in the driver's own plist, because macOS throttles launch daemons that set no `ProcessType`. Drops still happen with it, so the remaining fix is to free memory. Driver v8 also waits 10 seconds instead of 5.

Count drops per hour with `rg -I 'client closed' /var/log/karabiner/virtual_hid_device_service*.log | cut -c2-14 | sort | uniq -c`.

## Still open

- Kanata 1.13 and the virtual keyboard driver 8.0.0 belong together. Kanata stays pinned in Homebrew so that `update.sh` cannot move one without the other. macOS ties the permissions to the versioned Homebrew path, so after every Kanata upgrade add the new `/opt/homebrew/Cellar/kanata/<version>/bin/kanata` under Input Monitoring and Accessibility again.
- The Imperial44 needs flashing to get these changes.
- Mouse clicks. Direct keys for the few controls clicked all day would help more than better hints.
