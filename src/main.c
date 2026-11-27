#include "device.h"

#define LED_PIN 6U
#define LED_MASK (1UL << LED_PIN)
#define DRIVE_STRONG 6UL

static void delay(void)
{
    /* Clock-dependent delay; sufficient for a first compile/blink example. */
    for (volatile uint32_t i = 0; i < 400000U; ++i)
        __NOP();
}

int main(void)
{
    /* CY8CKIT-049-42xx blue LED is on P1[6], active high. */
    PRT1_DR &= ~LED_MASK;
    PRT1_PC = (PRT1_PC & ~(7UL << (3U * LED_PIN)))
            | (DRIVE_STRONG << (3U * LED_PIN));

    for (;;) {
        PRT1_DR ^= LED_MASK;
        delay();
    }
}
