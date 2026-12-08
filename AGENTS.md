# Agent rules for open-univer

## Commands

- `npm run setup` once; `npm run build` after every change. The build uses `-Wall -Wextra -Werror`, so a
  warning is a failure.
- `npm run flash [-- <name>]` writes `build/ship/<name>/<name>.bin` over USB DFU. It does not build.
- `npm run debug [-- <name>] [test|debug|ship] [--probe usb|jlink|stlink]` builds (default `test`), loads it
  and prints its log; `bug_print` output appears there. `HUMANS.md` covers the options.
- A module running its original firmware must be in the STM32 ROM bootloader before `flash` or `debug` can
  find it over USB (steps in `HUMANS.md`). `npm run flash -- --list` shows what is visible.
- `.claude/skills/univer-flash` and `.claude/skills/univer-debug` cover these commands and their failure modes;
  read the matching one before building, flashing or debugging.
- `.claude/skills/univer-crash` covers a crash, lockup or reboot loop. Read it before touching a module that has
  stopped.
- `.claude/skills/univer-new-firmware` covers starting a firmware from the example. Read it before writing one.

## Writing a firmware

- The app is `src/ui_open_example.h`; `src/open_univer_main.cpp` instantiates `ui_open_brd<app>`. Everything under
  `src/lacerti/` and the other `src/` directories is board support: do not edit it.
- The target is a Cortex-M0 at 48 MHz: no FPU, no hardware divide, 64 KB flash, 16 KB RAM. Use integer or
  fixed-point arithmetic. No heap, no `throw`, no RTTI.

## The app contract

`ui_open_brd<app_t>` (`src/lacerti/prd/ui/ui_open_brd.h`) uses these members of the app; the types are
in `ui_open_types.h`:

- `save_t` and a public `save_t save`: the settings. `save_t` has `is_valid()` and `defaults()`, and its size
  is a multiple of 4. The board loads it before `init` and writes it to flash 2 s after it last changed. The
  app never calls flash.
- `init(const ui_open_inp&, ui_open_out&, ui_open_ports&)` once.
- `step(...)` with the same arguments, every main-loop pass. It must return quickly and never wait.

`ui_open_inp`: `clk` is a free-running timer at `CLK_HZ`; `usb_active` is true once a USB host has configured
the module.

`ui_open_out`: `dac[8]` are the eight output jacks in panel order as `uint16_t` codes, 1024 per semitone
(`note_to_dac(note)`); `led` is a `numerus::color`. It persists between steps.

`ui_open_ports`: four byte streams, each with an `inp` queue the app pops and an `out` queue it pushes. `usb`
and `midi` carry MIDI bytes (the board converts USB MIDI packets). `left` and `right` are the expander UARTs at
1 Mbaud, raw bytes. Bytes that arrive while an `inp` queue is full are dropped, so drain every port each step.
Check `out.is_ready(n)` before pushing.

## The example

Monophonic, last-note priority, MIDI channel 1 from USB or the MIDI input: output 1 is pitch (note 36 is 0 V),
2 is gate, 3 is velocity, 4 is the mod wheel. The LED is white while a note is held, green with USB connected
and red without.
