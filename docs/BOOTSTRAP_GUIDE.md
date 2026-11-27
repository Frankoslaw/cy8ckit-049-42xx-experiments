# Bootstrap Guide

This guide walks through the bare-metal firmware for the CY8CKIT-049-42xx
with a CY8C4245AXI-483. The image starts at flash address `0x00000000`.
Read the [bootloader note](../README.md#flash-and-debug) before flashing.

## 1. Hardware values

| Item | Value |
| --- | --- |
| CPU | Cortex-M0 |
| Flash | 32 KiB at `0x00000000` |
| SRAM | 4 KiB at `0x20000000` |
| Blue LED | P1[6], active high |
| UART RX / TX | P4[0] / P4[1], 115200 baud, 8N1 |
| Port 1 data register | `0x40040100` |
| Port 1 configuration register | `0x40040108` |
| P1[6] drive mode | Bits 20:18; `6` selects strong drive |

The device and board references are in [Sources and licenses](PROVENANCE.md).
Check these values against the exact chip and board when adapting the repo.

## 2. CMSIS and device definitions

The four CMSIS-Core headers under `vendor/cmsis` supply Cortex-M0 types and
intrinsics. In `src/device.h`, core settings and `IRQn_Type` precede
`core_cm0.h`; the file also defines the GPIO registers used by this demo.
Its interrupt list is intentionally partial. Use the matching Infineon
device pack for drivers or external interrupts. The core revision and
interrupt-priority macros are CMSIS defaults; check them against that pack
before relying on those details.

## 3. Memory and reset

`linker.ld` places the vector table and code in flash and `.data` and `.bss`
in RAM. The reset handler in `src/startup.c` copies `.data`, clears `.bss`,
and calls `main()`. The vector table starts with the initial stack pointer
and reset address. The linker assertion leaves at least 512 bytes above
`.bss` for the stack; it does not measure actual stack usage.

This startup has no C library runtime, C++ constructors, vendor clock setup,
or application IRQ handlers. The flash-at-zero layout does not work with the
factory UART bootloader.

## 4. Blink, UART, and build

`src/uart.c` configures SCB0 with a 16x oversampled clock from the 24 MHz
reset clock. It polls the RX and TX FIFOs for 115200 baud, 8N1 communication.
`src/main.c` echoes input and checks its last five bytes for `hello` or
`blink`. `hello` sends the demo line once; `blink` toggles the LED's blinking
mode. SysTick provides the LED interval without blocking UART input.

`Makefile` builds a Cortex-M0 ELF and converts it to HEX and BIN:

```sh
make
arm-none-eabi-size build/minimal.elf
arm-none-eabi-objdump -s -j .vectors build/minimal.elf
```

The first vector word should be `0x20001000`, the top of SRAM. The second
should be the Thumb address of `Reset_Handler`. The image must fit in
32 KiB of flash. See the [Picoprobe guide](PICOPROBE_GUIDE.md) to run it.
