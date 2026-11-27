# CY8CKIT-049-42xx Blink

Bare-metal LED blink for the CY8CKIT-049-42xx (CY8C4245AXI-483). It uses
CMSIS-Core and direct GPIO register access, with no generated Cypress project.
The blue LED on P1[6] has been tested blinking on the board over SWD.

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

Follow the [Picoprobe guide](docs/PICOPROBE_GUIDE.md) for wiring, OpenOCD,
and GDB. Start GDB with `build/blink.elf` so its `load` command has the
image to program.

**Flashing replaces the factory UART bootloader.** This image starts at flash
address zero. The board's USB plug connects to a USB-to-UART chip, not an SWD
programmer; its factory bootloader accepts `.cyacd` images rather than this
ELF, HEX, or BIN. Keeping the factory bootloader requires a different linker
layout, bootloadable metadata, and `.cyacd` packaging.

The busy-loop delay depends on the device clock. Use a configured timer or
SysTick when timing matters.

## Documentation

- [Picoprobe guide](docs/PICOPROBE_GUIDE.md): wiring, flashing, and debugging
- [Bootstrap guide](docs/BOOTSTRAP_GUIDE.md): firmware layout and build
- [Sources and licenses](docs/PROVENANCE.md)
