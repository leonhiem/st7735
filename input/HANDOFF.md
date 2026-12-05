# Handoff to babywarmer (plan2040) — no face, APGAR pause/reset, AUTO/MAN

## 2026-12-05: the setpoint fields, as on the st7796 (ignored here)

`warmer_display_state_t` gets `setpoint_x10` (`uint16_t`) and
`setpoint_editing` (`bool`), after `apgar_reset`, the same as
`../st7796`'s `display.h`. The babywarmer builds with either panel
(a build-time choice) and fills one struct for both. This panel has no
room for a setpoint, so `display.c` doesn't read them: nothing on the
screen changes. Additive: zero (the default) is fine. Host test: all
passed.

## 2026-12-01: no face, APGAR pause/reset, AUTO/MAN

The answer to `../plan2040/apps/babywarmer/TFT-CHANGES-WANTED.md`
(2026-12-01). The previous handoff (APGAR clock, text console, cue icons)
is done: picoos took all of it on 2026-08-28/29, and plan2040's
`apps/babywarmer/tft/` holds `4940778`.

`display_init()` and `display_update(&state, now_ms)` keep their
signatures. The struct changes as follows:

## Changes to `warmer_display_state_t`

- **`baby`** accepts a new value, **`BABY_NONE`** (`= 4`, added at the end,
  so `BABY_COLD` .. `BABY_HOT` keep `0`..`3`). It shows no face: the
  face's 80x80 box is background, and the thermometer cue next to it
  is hidden too (a label for nothing, otherwise; decided 2026-12-01).
  The horizontal divider stays. Going back to a face draws the face and
  the thermometer as usual.
- **`apgar_start` is gone.** This change is **not additive**: any code
  that sets `apgar_start` stops compiling, so the babywarmer side has to
  move to the new fields when it copies the files.
- **`apgar_press`** (`bool`, rising edge): stopped at 00:00 → running;
  running → paused; paused → running from the frozen time (the pause
  doesn't count).
- **`apgar_reset`** (`bool`, rising edge): any state → stopped at 00:00.
  The next press starts the clock again.

Both fields use the same edge pattern as `apgar_start` and `text.seq`:
set the field true for at least one `display_update()` call, then false.
Holding a field true does nothing more. If both rise in the same call,
the press is applied first and then the reset, so the clock ends up
stopped.

How the three states look on screen:
- **Stopped:** steady `00:00`.
- **Running:** as before, including the yellow flash around 1/5/10 min.
- **Paused:** the frozen `MM:SS` blinks on the shared 500 ms blink timer
  (shown/blank). There is no checkpoint flash, even when paused inside a
  window.

The clock keeps its state (running or paused) through text mode, as it
did before.

## Mode icon: the words AUTO / MAN (requested 2026-12-01, after the above)

The bottom-left slot (`mode`) now shows the word **"AUTO"** or
**"MAN"**, both in white (MAN was orange in `cdb6cf9`/`f51c4c8`, made
white on request 2026-12-02), instead of the gear or hand symbol. "MANUAL" in
full doesn't fit the 28px slot at a readable size, so it's shortened to
"MAN". The font is the APGAR digits' font (DejaVu Sans Mono Bold).
**There is no API change**: `mode` is still `MODE_AUTO` / `MODE_MANUAL`,
so `/dev/aut` and `/dev/man` need nothing new. Copying the files is
all it takes.

## Files to copy over

The list is the same as last time. Only these changed: `baby.c/h`,
`apgar_timer.c/h`, `display.c/h`, `README.md`, and for AUTO/MAN
`icons.c` and `icon_bitmaps.h`. In `icon_bitmaps.h` the arrays
`icon_gear_*` / `icon_hand_*` became `icon_auto_*` / `icon_man_*`; the
other icons are byte-identical. No new files were added.

## Tested

- `input/` demo firmware builds warning-free with the SDK toolchain
  (`gcc-arm-none-eabi-10.3-2021.10`). The demo now has an 11th step: a
  manual-mode screen with `BABY_NONE`. Entering that step presses the
  APGAR button (pause) and leaving it presses again (continue).
- A host test that runs `display.c` against a framebuffer-backed fake
  `st7735` and checks pixels passes. It covered BABY_NONE (box blank,
  thermometer hidden, divider intact, face and thermometer back
  afterwards); stopped/running/paused/continue;
  continuing from the frozen time; pause blinking with no yellow, even
  inside the 1-min window; pause surviving a trip through text mode;
  reset from paused and from running; press + reset in one call; a held
  press. Run it with `make -C tests/host check`. That's in this repo,
  outside `input/`, so it is not part of the copy.
- AUTO/MAN: the host test checks that the slot matches the new
  bitmaps exactly, both ways and after text mode, and that both words
  are white with no other colour.
  The firmware builds clean.
- **Not yet checked on the real panel.**

## Gotchas (unchanged)

- `APGAR_FAST_DEMO` is ON by default only in this repo's bench
  `CMakeLists.txt`. The code defaults to real minutes when it's
  undefined, which is how plan2040 builds it.
