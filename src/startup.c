#include "device.h"

extern uint32_t __stack_top;
extern uint32_t __data_start, __data_end, __data_load;
extern uint32_t __bss_start, __bss_end;

int main(void);

void Default_Handler(void)
{
    for (;;) { __WFI(); }
}

void Reset_Handler(void)
{
    uint32_t *src = &__data_load;
    for (uint32_t *dst = &__data_start; dst < &__data_end; )
        *dst++ = *src++;

    for (uint32_t *dst = &__bss_start; dst < &__bss_end; )
        *dst++ = 0;

    (void)main();
    Default_Handler();
}

/* 16 core vectors followed by the 32 external IRQ slots of PSoC 4200. */
__attribute__((used, section(".vectors")))
const uintptr_t vectors[48] = {
    [0] = (uintptr_t)&__stack_top,
    [1] = (uintptr_t)Reset_Handler,
    [2] = (uintptr_t)Default_Handler, /* NMI */
    [3] = (uintptr_t)Default_Handler, /* HardFault */
    [11] = (uintptr_t)Default_Handler, /* SVCall */
    [14] = (uintptr_t)Default_Handler, /* PendSV */
    [15] = (uintptr_t)Default_Handler, /* SysTick */
    [16 ... 47] = (uintptr_t)Default_Handler,
};
