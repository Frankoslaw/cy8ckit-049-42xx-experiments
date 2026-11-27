#include "device.h"
#include "uart.h"

#define LED_PIN 6U
#define LED_MASK (1UL << LED_PIN)
#define DRIVE_STRONG 6UL

static void delay(void)
{
    /* Visible pause between LED changes and UART lines. */
    for (volatile uint32_t i = 0; i < 400000U; ++i)
        __NOP();
}

int main(void)
{
    /* CY8CKIT-049-42xx blue LED is on P1[6], active high. */
    PRT1_DR &= ~LED_MASK;
    PRT1_PC = (PRT1_PC & ~(7UL << (3U * LED_PIN)))
            | (DRIVE_STRONG << (3U * LED_PIN));
    uart_init();

    for (;;) {
        PRT1_DR ^= LED_MASK;
        uart_write("Happy looping Hello World :D\r\n");
        delay();
    }
}
