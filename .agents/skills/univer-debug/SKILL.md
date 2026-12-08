---
name: univer-debug
description: Build a Univer Inter firmware, load it and stream its log with `npm run debug`, over USB (no probe needed) or through a J-Link or ST-Link debug probe. Use when asked to run, debug or test a firmware on hardware, or to see bug_print output (e.g. "run it on the module", "show me the log", "the J-Link won't connect"). To write a ship build with no log, use `univer-flash`; for a crash, lockup or reboot loop, use `univer-crash`.
---

# univer-debug

```sh
npm run debug                              # build test, flash over USB, stream the log over USB
npm run debug -- <name> [test|debug|ship]  # name needed when build.json lists several firmwares
npm run debug -- --probe jlink             # load and stream through a SEGGER J-Link
npm run debug -- --probe stlink            # ST-Link through the OpenOCD in tools/
npm run debug -- --no-build                # load what is already built
npm run debug -- --no-rtt                  # load and exit
npm run find-jlink                         # show which J-Link install is used
```

The config defaults to `test`. Ctrl-c stops the log. USB MIDI keeps working while it streams.

## Configs

- `test`: `-O3`, asserts and log on. Use it for anything you measure.
- `debug`: `-Os`, asserts and log on, plus the `DEBUG` defines.
- `ship`: no log and no asserts, so nothing is streamed.

`bug_print` compiles to nothing in `ship`. It takes flash: the link fails when the image passes 64 KB.

## Probes

- **USB** (default): flashes over USB DFU like `univer-flash`, so a module with its original firmware must
  be in its bootloader first.
- **J-Link** (`--probe jlink`): install the software from https://www.segger.com/downloads/jlink/ to its
  default location. `npm run find-jlink` prints what was found and where it searched.
- **ST-Link** (`--probe stlink`): uses `tools/openocd`, no install needed. The log is served on port 9090.
- A probe connects over SWD to the STM32F072C8. Only one program can hold it.
- **Disconnect USB while reading the log with a probe.** The firmware can't tell that a probe is attached,
  so part of the log would go to USB and never reach the probe.

## Failure modes

- `no DFU device with internal flash at 0x8000000 found` / `no DFU bootloader ... appeared` — put the module
  in its bootloader (`univer-flash`).
- `waiting for a module running a debug or test firmware over USB...` — no module with the USB log is
  connected. Check the cable, and that the firmware is a `test` or `debug` build.
- `no output yet; ...` — nothing has been printed yet, or a probe is taking the log.
- The log goes silent and stays silent — the firmware crashed (`univer-crash`).
- `no J-Link install found; searched: ...` — install J-Link to one of the searched directories.
- `J-Link exited <n>` / `OpenOCD exited <n>` — probe unplugged, module unpowered, or another program holds
  the probe.
- `no _SEGGER_RTT symbol in <elf>` — a `ship` build has no log; use `test` or `debug`.
- `<elf> not found; run without --no-build` — nothing built for that name and config yet.
- `gcc <version> is not installed: run npm run setup` — run it.
