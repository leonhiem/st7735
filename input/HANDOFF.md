# Handoff to babywarmer (plan2040) — no face, APGAR pause/reset

The answer to `../plan2040/apps/babywarmer/TFT-CHANGES-WANTED.md`
(2026-12-01). The previous handoff (APGAR clock, text console, cue icons)
is done: picoos took all of it on 2026-08-28/29, and plan2040's
`apps/babywarmer/tft/` holds `4940778`.

`display_init()` and `display_update(&state, now_ms)` keep their
signatures. The struct changes as follows:

## Changes to `warmer_display_state_t`

- **`baby`** accepts a new value, **`BABY_NONE`** (`= 4`, added at the end,
  so `BABY_COLD` .. `BABY_HOT` keep `0`..`3`). It shows no face: the
  face's 80x80 box is background. The thermometer cue and the horizontal
  divider (both inside that box) stay as they are. Going back to a face
  draws it as usual.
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

## Files to copy over

The list is the same as last time. Only these changed: `baby.c/h`,
`apgar_timer.c/h`, `display.c/h`, `README.md`. No new files were added
and no bitmaps changed.

## Tested

- `input/` demo firmware builds warning-free with the SDK toolchain
  (`gcc-arm-none-eabi-10.3-2021.10`). The demo now has an 11th step: a
  manual-mode screen with `BABY_NONE`. Entering that step presses the
  APGAR button (pause) and leaving it presses again (continue).
- A host test that runs `display.c` against a framebuffer-backed fake
  `st7735` and checks pixels passes. It covered BABY_NONE (box blank,
  cues intact, face back afterwards); stopped/running/paused/continue;
  continuing from the frozen time; pause blinking with no yellow, even
  inside the 1-min window; pause surviving a trip through text mode;
  reset from paused and from running; press + reset in one call; a held
  press. Run it with `make -C tests/host check`. That's in this repo,
  outside `input/`, so it is not part of the copy.
- **Not yet checked on the real panel.**

## Gotchas (unchanged)

- `APGAR_FAST_DEMO` is ON by default only in this repo's bench
  `CMakeLists.txt`. The code defaults to real minutes when it's
  undefined, which is how plan2040 builds it.
