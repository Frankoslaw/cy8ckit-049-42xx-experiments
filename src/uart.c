#include "device.h"
#include "uart.h"

/* P4[1] is the board's UART TX pin. The reset clock is 24 MHz. */
#define TX_MASK (1UL << 1)
#define DRIVE_STRONG 6UL
#define CLOCK_HZ 24000000UL
#define BAUD 9600UL

static void send_bit(uint32_t high)
{
    if (high)
        PRT4_DR |= TX_MASK;
    else
        PRT4_DR &= ~TX_MASK;

    SysTick->VAL = 0;
    while ((SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk) == 0U) { }
}

static void send_byte(uint8_t value)
{
    send_bit(0); /* Start bit. */
    for (unsigned bit = 0; bit < 8; ++bit) {
        send_bit(value & 1U);
        value >>= 1;
    }
    send_bit(1); /* Stop bit. */
}

void uart_init(void)
{
    PRT4_DR |= TX_MASK; /* UART idle is high. */
    HSIOM_PORT_SEL4 &= ~(0xFUL << 4); /* P4[1] as GPIO. */
    PRT4_PC = (PRT4_PC & ~(7UL << 3)) | (DRIVE_STRONG << 3);

    SysTick->LOAD = (CLOCK_HZ / BAUD) - 1U;
    SysTick->VAL = 0;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk;
}

void uart_write(const char *text)
{
    while (*text)
        send_byte((uint8_t)*text++);
}
