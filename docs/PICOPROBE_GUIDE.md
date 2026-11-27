# Picoprobe Guide

Connect a Raspberry Pi Pico running Debug Probe firmware to the
CY8CKIT-049-42xx over SWD. The demo echoes UART input and accepts two
commands through the probe's USB serial port. Keep the target at 3.3 V.

## SWD wiring

| PSoC target signal | Pico Debug Probe pin |
| --- | --- |
| SWDIO | GP3 |
| SWDCLK | GP2 |
| XRES / nRESET | GP1 |
| GND | GND |
| VDD (3.3 V) | 3V3 |
| P4[1] (UART TX) | GP5 (UART RX) |
| P4[0] (UART RX) | GP4 (UART TX) |

Check the target's pin labels before wiring. Do not connect its VDD to the
Pico's VSYS: a 5 V target would drive SWD and UART above the Pico's 3.3 V I/O
level. Leave the board's own USB plug disconnected while powering it from
the Pico; that USB supply would also put 5 V on the target. The probe's USB
connection provides the serial port used below.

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
cmake -DPICO_BOARD=pico ..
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
arm-none-eabi-gdb build/minimal.elf
```

GDB uses this ELF for symbols and for `load`. If GDB is already open without
it, first run `file build/minimal.elf` at the GDB prompt (from the repository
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

## Use the UART console

The demo uses **115200 baud, 8N1**. Wire both UART signals as shown above:
P4[1] to GP5 for output, and GP4 to P4[0] for input. It echoes each received
character. Type `hello` to print `Happy looping Hello World :D`, or type
`blink` to stop or restart LED blinking. The LED starts blinking and turns
off when blinking is disabled. Commands are lowercase and trigger as soon
as their fifth character arrives; Enter is optional.

Find the probe's USB serial device on Linux:

```sh
ls -l /dev/serial/by-id/
```

Use the path for the Debug Probe's UART interface in either command below.
For example, if it appears as `/dev/ttyACM0`:

```sh
picocom -b 115200 --databits 8 --parity n --stopbits 1 /dev/ttyACM0
# or
minicom -b 115200 -8 -o -D /dev/ttyACM0
```

Disable hardware flow control in minicom if it is enabled. Exit picocom with
Ctrl-A, Ctrl-X; exit minicom with Ctrl-A, X. If opening the port fails with
`Permission denied`, grant your user serial-port access (usually the
`dialout` group).
