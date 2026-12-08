---
name: univer-flash
description: Build a Univer Inter firmware and write it to a module over USB with `npm run build` then `npm run flash`, including putting the module in its DFU bootloader. Use when asked to build, compile, flash, install, update or "put on the module" a ship firmware with no debug probe attached (e.g. "build it", "flash example", "why won't flash find my module"). To run a test or debug build and read bug_print output, use `univer-debug`.
---

# univer-flash

```sh
npm run setup                    # once; downloads gcc and OpenOCD into tools/
npm run build                    # every firmware in build.json, ship config
npm run build -- --config test   # test config: asserts and log on
npm run flash                    # writes build/ship/<name>/<name>.bin over USB DFU
npm run flash -- <name>          # needed when build.json lists more than one firmware
npm run flash -- --list          # show the DFU devices that are visible
```

## Rules

- **Run `npm run build` after every change and before every flash.** `flash` does not build.
- **`flash` only writes the `ship` image.** A `test` or `debug` build goes on with `npm run debug`
  (`univer-debug`).
- A module running its original firmware has to be put in its bootloader by hand (below). One running a
  firmware from this repository is asked to restart into it; if that fails, use the button.
- The build uses `-Wall -Wextra -Werror`: a warning is a failure. Fix it rather than adding a `-Wno-` flag.
- The image holds the settings area, zero-filled: flashing resets the saved settings.
- Tools come only from `tools/`, never `PATH`. If `tools/` is missing or `tools.json` changed, run
  `npm run setup`.

## Bootloader (DFU) mode

1. Power off the case and unplug the module from it.
2. Hold the small white button on the back of the module (`images/univer-back.webp`).
3. Still holding it, connect the module to the computer over USB, then release it.
4. `npm run flash -- --list` shows the STM32 ROM bootloader, `0483:df11`.

When flashing is done, unplug USB and put the module back in the case.

## Failure modes

- `the "usb" module is not installed` — run `npm install` in the repo root.
- `<bin> not found; run "npm run build -- ..." first` — build the config first.
- `name a firmware; build.json lists a, b` — pass the firmware name.
- `no DFU device with internal flash at 0x8000000 found` — put the module in its bootloader (above).
- `no DFU bootloader ... appeared within 15s after detach` — the firmware was asked to restart into the
  bootloader and it never appeared. Use the button.
- `device reported dfuERROR` / `would not return to dfuIDLE` — unplug and enter the bootloader again.
- Windows, `--list` shows nothing: install WinUSB with Zadig
  (https://github.com/pbatard/libwdi/releases/download/v1.5.1/zadig-2.9.exe). Options, List All Devices,
  select "STM32 BOOTLOADER", choose WinUSB, Install Driver. The running firmware needs it once too.
