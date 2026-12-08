---
name: univer-new-firmware
description: Start a new Univer Inter firmware from the example by copying the entry and the app, registering it in build.json and filling in what the board calls (save, init, step). Use when asked to make, start, add or write a new firmware or MIDI-to-CV converter for Univer Inter (e.g. "make a poly converter", "new firmware called clocks", "what does the board call on my app"). To build and flash it, use `univer-flash`; to run it with its log, `univer-debug`.
---

# univer-new-firmware

## Create it

1. Copy `src/open_univer_main.cpp` to `src/open_<name>_main.cpp` and `src/ui_open_example.h` to
   `src/ui_<name>.h`.
2. Rename the app struct to `ui_<name>` in both, and fix the include and the `brd_t` alias in the `.cpp`.
   Leave the `irq_*` functions: the vector table needs every one.
3. Add `{ "name": "<name>", "sources": ["src/open_<name>_main.cpp"] }` to `firmwares` in `build.json`.
4. `npm run build -- <name>`. Once `build.json` lists more than one firmware, `flash` and `debug` need the
   name.

Change only those two files; everything else under `src/` is board support.

## What the board uses

`AGENTS.md` (The app contract) lists the members and the input, output and port types; read it,
`ui_open_types.h` and `ui_open_brd.h` in `src/lacerti/prd/ui/` rather than guessing a range.

- `save_t` needs `is_valid()` and `defaults()`, and a size that is a multiple of 4. Put a magic value in it,
  and change it when the layout changes so that old settings are rejected.
- Put only what must survive power-off in `save`: each change is written to flash 2 s after it settles.
- `ui_open_out` persists, so set only what changes.
- `step` runs every main-loop pass, not at a fixed rate. Take time from `in.clk` (`CLK_HZ`, 48 MHz) with
  unsigned subtraction; it wraps about every 89 s.
- Drain every port's `inp` each step, and check `out.is_ready(n)` before pushing.

## Target rules

Cortex-M0 at 48 MHz, 64 KB flash, 16 KB RAM:

- No FPU and no hardware divide: integer or fixed point. Prefer shifts and multiplies to `/` and `%` by a
  variable.
- No heap, `throw` or RTTI. Fixed sizes are `std::array` members. Frames over 4096 bytes fail the build.
- 32-bit accesses must be aligned; an unaligned one faults.
- Never wait in `step`.
