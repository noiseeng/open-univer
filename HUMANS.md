Detailed Usage
===

## Setup

```sh
npm i
npm run setup
```

`npm i` installs the build scripts' npm dependencies.
`npm run setup` downloads gcc 13.3.1 and OpenOCD for your OS into `tools/`.

## Build

```sh
npm run build
npm run build -- --config test
npm run build -- --config debug example
```

With no name every firmware in `build.json` is built. There are three configs:

* `ship` (default): optimized for speed, no asserts, no logging.
* `test`: optimized for speed, with asserts and log printing.
* `debug`: optimized for size, with asserts, log printing and the `DEBUG` defines.

The image is `build/<config>/<name>/<name>.bin`, with the `.elf` and `.map` next to it.

## Flash over USB

```sh
npm run flash
npm run flash -- --list
```

`flash` writes the `ship` image over USB DFU and verifies it. A module running a firmware built from this
repository is switched into its bootloader for you. A module running its original firmware, or one that has
crashed, must be put in the STM32 ROM bootloader (`0483:df11`) by hand first. `--list` shows which DFU devices
are visible.

1. Power off your case and unplug the module.
2. Hold down the small white button on the back of the module.
3. While holding it, connect the module to your computer via USB, then release the button.
4. Run `npm run flash`.
5. Unplug USB and put the module back in your case.

<img src="images/univer-back.webp" alt="Back of Univer Inter with the bootloader button marked" height="400">

On Windows the bootloader needs the WinUSB driver the first time. With the module in its bootloader, run
[Zadig](https://github.com/pbatard/libwdi/releases/download/v1.5.1/zadig-2.9.exe), choose "List All Devices" in
the Options menu, select "STM32 BOOTLOADER" in the dropdown, select "WinUSB" to the right of the arrow, then
click "Install Driver/Replace Driver". A running firmware from this repository needs it once too.

With more than one firmware in `build.json` name the one you want: `npm run flash -- <name>`.

Flashing resets the saved settings.

To go back to the original firmware, use the same bootloader steps with the
[Noise Engineering firmware page](https://noiseengineering.us/portal/firmware/).

## Debug and print

```sh
npm run debug
npm run debug -- test --probe stlink
npm run debug -- example debug --no-build
```

`debug` builds the `test` config (or the one you name), loads it and streams the log, which is where
`bug_print` output goes. Ctrl-c stops it. USB MIDI keeps working while the log streams.

* `--probe usb` (the default) needs only the USB cable.
* `--probe jlink` uses a SEGGER J-Link. Install its software from SEGGER to its default location;
  `npm run find-jlink` shows which install will be used.
* `--probe stlink` uses an ST-Link through the OpenOCD `setup` downloaded.
* `--no-build` loads what is already built.
* `--no-rtt` loads and exits. `ship` builds have no log, so this is implied.

A crash or failed assert stops the core, so the USB log goes silent and prints no report. Put the module in
its ROM bootloader to flash it again, or attach a probe to see where it stopped.

Disconnect the USB cable while reading the log with a probe: the firmware can't tell that a probe is attached,
so with both connected part of the log goes to USB and never reaches the probe.

## Making your own firmware

Edit `src/ui_open_example.h`. To keep several firmwares, copy `src/open_univer_main.cpp` and
`src/ui_open_example.h`, rename the app struct, and add
`{ "name": "<name>", "sources": ["src/<your main>.cpp"] }` to `firmwares` in `build.json`.

There is no heap and no FPU: use fixed-size arrays and integer or fixed-point arithmetic. `AGENTS.md` describes
what the board calls on your app and the inputs, outputs and ports it passes.
