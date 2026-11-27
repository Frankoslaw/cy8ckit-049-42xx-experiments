#ifndef DEVICE_H
#define DEVICE_H

/* CMSIS core configuration for the CY8C4245AXI-483 Cortex-M0. */
#define __CM0_REV                 0x0000U
#define __MPU_PRESENT            0U
#define __NVIC_PRIO_BITS         2U
#define __Vendor_SysTickConfig   0U

typedef enum {
    NonMaskableInt_IRQn = -14,
    HardFault_IRQn      = -13,
    SVCall_IRQn         = -5,
    PendSV_IRQn         = -2,
    SysTick_IRQn        = -1
} IRQn_Type;

#include "core_cm0.h"

#include <stdint.h>

/* PSoC 4100/4200 GPIO and HSIOM registers. */
#define PRT1_DR (*(volatile uint32_t *)0x40040100UL)
#define PRT1_PC (*(volatile uint32_t *)0x40040108UL)
#define PRT4_DR (*(volatile uint32_t *)0x40040400UL)
#define PRT4_PC (*(volatile uint32_t *)0x40040408UL)
#define HSIOM_PORT_SEL4 (*(volatile uint32_t *)0x40010010UL)

#endif
