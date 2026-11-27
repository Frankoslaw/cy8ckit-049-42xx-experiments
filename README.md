# CY8CKIT-049-42xx Blink and UART

Bare-metal demo for the CY8CKIT-049-42xx (CY8C4245AXI-483). It blinks the
blue LED on P1[6] and repeatedly sends `Happy looping Hello World :D` over
UART TX on P4[1]. It uses CMSIS-Core and direct GPIO register access, with no
generated Cypress project. The LED blink has been tested on the board over SWD.

## Build

Install GNU Make and the Arm GNU toolchain (`arm-none-eabi-gcc`, `objcopy`,
and `size`), then run:

```sh
make
```

The outputs are `build/blink.elf`, `build/blink.hex`, and `build/blink.bin`.
Set `TOOLCHAIN=/path/to/arm-none-eabi-` if the tools are not on `PATH`.
Use `make clean` to remove build outputs.

## Flash and debug

Follow the [Picoprobe guide](docs/PICOPROBE_GUIDE.md) for SWD and UART
wiring, OpenOCD, GDB, and serial-terminal commands. Start GDB with
`build/blink.elf` so its `load` command has the image to program.

**Flashing replaces the factory UART bootloader.** This image starts at flash
address zero. The board's USB plug connects to a USB-to-UART chip, not an SWD
programmer; its factory bootloader accepts `.cyacd` images rather than this
ELF, HEX, or BIN. Keeping the factory bootloader requires a different linker
layout, bootloadable metadata, and `.cyacd` packaging.

The demo sends 9600 baud, 8N1 using a SysTick-timed software UART. It relies
on the PSoC's 24 MHz reset clock. The LED busy-loop delay is also clock
dependent; use a configured timer when timing matters.

## Documentation

- [Picoprobe guide](docs/PICOPROBE_GUIDE.md): wiring, flashing, and debugging
- [Bootstrap guide](docs/BOOTSTRAP_GUIDE.md): firmware layout and build
- [Sources and licenses](docs/PROVENANCE.md)
