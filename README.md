# open-univer

Open-source framework for making custom firmware for Noise Engineering's
[Univer Inter](https://noiseengineering.us/products/univer-inter/) module. Rules and skills for common agentic
systems are provided.

# What is Univer Inter?

<img src="images/univer.webp" alt="Univer Inter panel" height="400">

[Univer Inter](https://noiseengineering.us/products/univer-inter/) is a 6HP eurorack MIDI-to-CV converter with
USB and TRS MIDI and eight outputs. It is built on an STM32F072C8: a Cortex-M0 at 48 MHz with 64 KB flash,
16 KB RAM and no FPU.

# TL;DR

Prompt for agent: `I'd like to make a Univer Inter firmware using https://github.com/noiseeng/open-univer`

Detailed instructions in [HUMANS.md](HUMANS.md).

* Install Node 24 or newer [Download Node](https://nodejs.org/en/download)
* Fork this repository
* Clone your fork
* Run `npm i` to setup the Node environment
* Run `npm run setup` to download needed tools (like GCC)
* Run `npm run build` to compile
* Put the module in its DFU bootloader ([how](HUMANS.md#flash-over-usb)) and run `npm run flash` to update the firmware over USB
* Run `npm run debug` to flash a test build and see its log (via USB)
* Windows: If USB doesn't work you may need to install [Zadig](https://github.com/pbatard/libwdi/releases/download/v1.5.1/zadig-2.9.exe) to access STM's USB DFU.

Have fun creating!


# What is open-univer?

open-univer is a very narrow extract of Noise Engineering's internal embedded
development library *lacerti* that we started work on in 2019 when we moved to
using STM MCUs. It provides a minimal bare-metal hardware access layer and a
small example firmware: a monophonic MIDI to CV converter. A minimal set of scripts for building,
running, and debugging is also provided. These work on all major OS without
the user needing to install system software other than [node](https://nodejs.org/en/download) and largely without the need for a jtag probe (logging is handled over USB).

The goal is to reduce the barrier to entry and complexity for user development of software for [Univer Inter](https://noiseengineering.us/products/univer-inter/).
A lot was simplified for this repository to make things easier for a single user making a single firmware. We have seen a massive increase in the use of LLMs to help write firmware for our platforms so we have also provided a set of instructions meant to be used by various agents.

# What isn't this?

This does not contain Univer Inter's own firmware, its configuration tool support or its expander protocol.

This is not a fully featured library for ARM development.

This is not indicative of how Noise Engineering develops firmware internally apart from the hardware interface layer.

# Hardware requirements

* A computer running Windows, MacOS, or Linux
* A [Univer Inter](https://noiseengineering.us/products/univer-inter/) module, in a powered eurorack case
* A USB cable from the module to your computer, for `npm run flash` and `npm run debug`

A module running its original firmware, or one that `npm run flash` can't find, must be put in its bootloader by
hand: unplug it from the case, then hold the small white button on the back while connecting USB. The full steps
are in [HUMANS.md](HUMANS.md#flash-over-usb).

<img src="images/univer-back.webp" alt="Back of Univer Inter with the bootloader button marked" height="400">

No debug probe is needed. `npm run debug` flashes and prints the firmware's log
over USB, which allows basic debugging without a debug probe. A crash prints no report over USB; see
[HUMANS.md](HUMANS.md#debug-and-print).

* Optional: a SEGGER J-Link (with software installed) or an ST-Link debug probe


# Going back to official firmware

Official firmware is free and can be put back at any time from the [Noise Engineering firmware page](https://noiseengineering.us/portal/firmware/).
Put the module in its bootloader first ([how](HUMANS.md#flash-over-usb)).

A firmware built here replaces the one the module shipped with, and its saved configuration. Going back does not
restore that configuration.

# Warnings

 * Physically modifying a Univer Inter voids the warranty.
 * Modifying any option bytes in the F072 also voids the warranty as this can break firmware updates.
 * We love the hacker ethos but we are not responsible for your mistakes.

# About Lacerti

Lacerti is a bare-metal, zero-dependency, header-only library for embedded
development targeting modern C++ and extensively using templates and other
modern C++ features to simplify development and improve performance. We do not
have plans to open source the entirety of this library at this time.

### Design Principles

* Single TU firmware compilation (LTO without LTO)
* Header only
* Maximize constexpr
* Typesafe arrays (like std::array)
* Hardware is configured at compile time so the compiler can detect common misconfigurations
  * for example `using usart1_rx_a10 = gpio_bit<adr_f072::GPIOA, 10, 1>;` defines a type to represent PA10 configured for usart1 rx usage. If misused it can generate a compile error.
* No external code: Lacerti does not use HAL, CMSIS, libc, libm
* Lacerti does use C++ headers that don't require external TUs eg algorithm
* internally we support stm32 f042,f072,h750,h747,mp1 and have some support for nordic nrf52.

open-univer violates a few of these goals in trivial ways because it
simplifies development for simple use cases. For example, Lacerti does not use
libm or libc, but it's easier most of the time to use them, so open-univer
does.


# Contributions and Community

* Contributions are accepted only as issues reported via github.
* At this point we do not accept third party code submissions.
* [Our Discord](https://discord.gg/hGNaCRZhn) has a channel #firmware-makers that is a good place for discussion.


# License (MIT) 

Copyright (c) 2019-2026 Noise Engineering

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
