# Picoprobe Guide

Connect a Raspberry Pi Pico running Debug Probe firmware to the
CY8CKIT-049-42xx over SWD. The blink demo has been tested with this setup.
Keep the target I/O at 3.3 V while it is connected to the Pico.

## SWD wiring

| PSoC target signal | Pico Debug Probe pin |
| --- | --- |
| SWDIO | GP3 |
| SWDCLK | GP2 |
| XRES / nRESET | GP1 |
| GND | GND |
| VDD (3.3 V) | 3V3 |

Check the target's pin labels before wiring. Do not connect its VDD to the
Pico's VSYS: a 5 V target would drive SWD above the Pico's 3.3 V I/O level,
causing communication failures or possible damage.

## Debug Probe firmware for a different Pico board

For a Pico-compatible board with a different pin layout, build
[Raspberry Pi Debug Probe firmware](https://github.com/raspberrypi/debugprobe)
from source and edit `include/board_pico_config.h`. The standard assignment
above includes reset on GP1.

```sh
git clone https://github.com/raspberrypi/debugprobe
cd debugprobe
git submodule update --init --recursive
# Edit include/board_pico_config.h if your board needs different pins.
mkdir build
cd build
cmake ..
make
```

## Flash and debug

From this repository, start OpenOCD in one terminal:

```sh
openocd -f interface/cmsis-dap.cfg -f target/psoc4.cfg
```

In a second terminal, build the demo and start GDB with **the ELF file**:

```sh
make
arm-none-eabi-gdb build/blink.elf
```

GDB uses this ELF for symbols and for `load`. If GDB is already open without
it, first run `file build/blink.elf` at the GDB prompt (from the repository
directory), or give `file` an absolute path.

**`load` writes at flash address zero and replaces the factory UART
bootloader.** See the [README](../README.md#flash-and-debug) for the
bootloader details.

At the GDB prompt:

```gdb
target extended-remote localhost:3333
monitor reset halt
load
monitor reset halt
break main
continue
```

GDB stops at `main`. Enter `continue` again to run the demo; the blue LED
on P1[6] should blink. Press Ctrl-C in GDB to halt the target. Use
`info registers` to inspect the CPU while halted.
