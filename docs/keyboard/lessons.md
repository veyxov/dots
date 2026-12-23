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
| Adaptive or "magic" keys | Remove awkward pairs | Break real words that contain the pair | Only rules that help more than they break, and none after letters where the typed pair is likelier (`yeah`, `rahmat`) |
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

Simulated typing at 80 wpm with hold times fitted to the Aalto data, wrong keys per 1,000:

| | English | Tajik | Arrow right after a word works |
|---|---|---|---|
| T and Space 175 ms, no guard | 11.3 | 6.9 | 95% |
| T 175 + idle 170, Space 200 + idle 120 | 2.4 | 1.4 | 61% |
| T 175 + idle 120, Space 200 + idle 120 | 3.0 | 1.9 | 94% |
| **The same, plus keys with no job on the layer end the wait (`tap-hold-tap-keys`)** | 2.6 | 1.1 | 94% |

The simulation gives the direction. The real rate depends on how long this user holds T and Space, which nobody has logged.

## Keyboard drops

The virtual keyboard driver drops Kanata when either side is silent for 5 seconds. Kanata reconnects within about a second, and the watchdog restarts it if it stays stuck.

Memory shortage is the likely cause. In a 25-minute sample on 2026-12-23 there were 5 drops in 2 bursts, all within 15 seconds of the heaviest memory decompression (the worst 23% of the sample). The Mac was awake with 24 GB of RAM and about 6 GB of swap in use, and the 8 GB Colima virtual machine was among the largest processes.

Both keyboard daemons run as `Interactive`, as in the driver's own plist, because macOS throttles launch daemons that set no `ProcessType`. Drops still happen with it, so the remaining fix is to free memory. Driver v8 also waits 10 seconds instead of 5.

Count drops per hour with `rg -I 'client closed' /var/log/karabiner/virtual_hid_device_service*.log | cut -c2-14 | sort | uniq -c`.

## Still open

- Kanata 1.13 needs the v8 virtual keyboard driver, and the installed one is 6.2. Upgrade both together. Kanata is pinned in Homebrew until then.
- The Imperial44 needs flashing to get these changes.
- Chord windows of 30 to 35 ms are only worth it if Enter or word delete gets missed often.
- Mouse clicks. Direct keys for the few controls clicked all day would help more than better hints.
