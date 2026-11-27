# Sources and Licenses

## Licenses

| Files | License |
| --- | --- |
| `vendor/cmsis/core_cm0.h`, `cmsis_compiler.h`, `cmsis_gcc.h`, `cmsis_version.h` | Apache-2.0. Header notices are preserved; license text is in `vendor/cmsis/LICENSE-2.0.txt`. |
| Project code, build files, and documentation | No project license selected. |
| Generated firmware binaries | May contain inlined CMSIS code; retain the Arm notices and license when distributing them. |

## Sources

- **CMSIS-Core headers:** Copied from a local CMSIS checkout. `cmsis_version.h` identifies CMSIS-Core 5.4; no exact upstream release tag is recorded. [Arm CMSIS source](https://github.com/ARM-software/CMSIS_5/tree/develop/CMSIS/Core/Include).
- **CPU, memory, and reset clock:** [CY8C4245AXI-483 specifications](https://www.infineon.com/part/CY8C4245AXI-483) and [PSoC 4100/4200 architecture TRM](https://www.infineon.com/assets/row/public/documents/cross-divisions/57/infineon-psoc-4100-4200-family-psoc-4-architecture-trm-additionaltechnicalinformation-en.pdf).
- **LED and board wiring:** [CY8CKIT-049-42xx schematic](https://www.infineon.com/assets/row/public/documents/30/60/infineon-cy8ckit-049-42xx-schematic-pcbdesigndata-en.pdf) and [kit guide](https://www.infineon.com/assets/row/public/documents/30/44/infineon-cy8ckit-049-4xxx-psoc-4-prototyping-kit-guide-usermanual-en.pdf).
- **GPIO, HSIOM, clock, and SCB0 UART registers:** [PSoC 4100/4200 register TRM](https://www.infineon.com/assets/row/public/documents/30/57/infineon-psoc4100-4200-registers-trm-additionaltechnicalinformation-en.pdf) and [architecture TRM](https://www.infineon.com/assets/row/public/documents/cross-divisions/57/infineon-psoc-4100-4200-family-psoc-4-architecture-trm-additionaltechnicalinformation-en.pdf).
- **CMSIS layout and linker syntax:** [Arm device header and startup documentation](https://arm-software.github.io/CMSIS_5/5.9.0/Core/html/device_h_pg.html) and [GNU ld manual](https://sourceware.org/binutils/docs/ld.html).
- **Probe SWD and UART pins:** [Raspberry Pi Debug Probe](https://github.com/raspberrypi/debugprobe/blob/master/include/board_pico_config.h).
