---
name: univer-crash
description: Find out why a Univer Inter firmware crashed, locked up or keeps rebooting, by narrowing it down with bug_print or by attaching a J-Link or ST-Link without resetting the chip, reading the stacked exception frame and mapping PC/LR to source lines. Use when the module freezes, goes silent, reboots or boot-loops, or the log stops (e.g. "it crashed", "it locked up", "it keeps restarting"). To load and run a firmware, use `univer-debug`.
---

# univer-crash

## What a crash looks like

- `test` and `debug`: a fault or failed `lac_assert` / `bug_assert` traps, and the handler
  (`irq_hardfault` in `src/lacerti/mcu/stm/f072/mcu_f072_isrv.h`) traps again, so the core locks up. The USB
  log goes silent. **There is no report**: no `hardfault` line, and asserts are slim (`BUG_ASSERT_SLIM=1`),
  so they print no text.
- An interrupt with no handler ends in `irq_unused`, which does the same.
- `ship`: the handler resets the chip. One crash looks like a reboot and a repeating one like a boot loop.
  Reproduce it with `npm run debug`.
- After a lockup the module must be put in its bootloader by hand (`univer-flash`) to load a new build.

## Without a probe

The last `bug_print` that arrived is a lower bound: later lines may still have been in the buffer. Add prints
before the suspect code, rebuild and narrow it down. Usual causes: an array index out of range, a push to a
full queue (check `out.is_ready(n)` first), a large stack frame (16 KB RAM in all), an unaligned 32-bit
access (always a fault on Cortex-M0), a failed assert.

## With a probe

Never flash, run `npm run debug` or reset first: each wipes the state. Attach to the chip as it is.

J-Link (`npm run find-jlink` prints `<jlink-dir>`):

```sh
<jlink-dir>/JLinkExe -device STM32F072C8 -if SWD -speed 4000 -autoconnect 1
```

At the `J-Link>` prompt (never `r` or `loadfile`): `h`, `regs`, `mem32 0xE000ED04 1`, `mem32 <sp> 32`, `q`.

ST-Link, with the OpenOCD in `tools/openocd-<version>/` (version in `tools.json`):

```sh
tools/openocd-<version>/bin/openocd -f interface/stlink.cfg -f target/stm32f0x.cfg -c init -c halt -c reg -c "mdw 0xE000ED04 1" -c shutdown
```

Take `<sp>` from its output and run it again with `-c "mdw <sp> 32"` before `-c shutdown`.

## Reading it

- `0xE000ED04` is ICSR; bits 8:0 are the active exception, 3 is HardFault. `DEBUG_ACTIVE_ISR` in RAM holds
  the same number.
- Cortex-M0 has no fault-status or fault-address registers (no CFSR, HFSR, MMFAR or BFAR): the cause has to
  come from the instruction at the stacked PC.
- The stacked frame is `r0 r1 r2 r3 r12 lr pc xpsr`, eight words, above whatever the handler pushed. Find it
  from SP upward: a word with bit 24 set and low bits zero (xpsr), preceded by a flash address (pc) and
  another (lr).
- A stacked PC on a `udf` is a failed assert or `bug::abort()`. GCC can merge the asserts of one function
  into one `udf`, so it names the function, not which assert.

## Map to source

Use the elf of the build that is on the chip; for `lr`, look up two bytes before it:

```sh
tools/gcc-<version>/bin/arm-none-eabi-addr2line -f -C -i -e build/test/<name>/<name>.elf <pc> <lr>
tools/gcc-<version>/bin/arm-none-eabi-objdump -d -C build/test/<name>/<name>.elf > /tmp/<name>.dis
```
