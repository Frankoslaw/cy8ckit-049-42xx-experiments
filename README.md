# CY8CKIT-049-42xx Minimal Demo

Bare-metal demo for the CY8CKIT-049-42xx (CY8C4245AXI-483). It uses
CMSIS-Core, the PSoC SCB0 UART, and direct GPIO register access, with no
generated Cypress project. The LED blink has been tested on the board over SWD.

At 115200 baud, 8N1, UART RX is P4[0] and TX is P4[1]. Received characters
are echoed. Typing `hello` sends `Happy looping Hello World :D` once. Typing
`blink` toggles LED blinking; the LED starts in blinking mode and turns off
when blinking is disabled. Commands match the last five received characters,
so Enter is not required. Matching is case-sensitive.

## Build

Install GNU Make and the Arm GNU toolchain (`arm-none-eabi-gcc`, `objcopy`,
and `size`), then run:

```sh
make
```

The outputs are `build/minimal.elf`, `build/minimal.hex`, and `build/minimal.bin`.
Set `TOOLCHAIN=/path/to/arm-none-eabi-` if the tools are not on `PATH`.
Use `make clean` to remove build outputs.

## Flash and debug

Follow the [Picoprobe guide](docs/PICOPROBE_GUIDE.md) for SWD and UART
wiring, OpenOCD, GDB, and serial-terminal commands. Start GDB with
`build/minimal.elf` so its `load` command has the image to program.

**Flashing replaces the factory UART bootloader.** This image starts at flash
address zero. The board's USB plug connects to a USB-to-UART chip, not an SWD
programmer; its factory bootloader accepts `.cyacd` images rather than this
ELF, HEX, or BIN. Keeping the factory bootloader requires a different linker
layout, bootloadable metadata, and `.cyacd` packaging.

SCB0 derives its UART clock from the PSoC's 24 MHz reset clock. SysTick
times LED blinking at roughly one transition every half second. If you
change the system clock, update the UART divider and LED period together.

## Documentation

- [Picoprobe guide](docs/PICOPROBE_GUIDE.md): wiring, flashing, and debugging
- [Bootstrap guide](docs/BOOTSTRAP_GUIDE.md): firmware layout and build
- [Sources and licenses](docs/PROVENANCE.md)
