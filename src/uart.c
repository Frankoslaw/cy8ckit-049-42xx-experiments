#include "device.h"
#include "uart.h"

#define REG32(address) (*(volatile uint32_t *)(address))

/* CY8C4245AXI-483: SCB0 clock is peripheral clock 2. */
#define CLK_DIVIDER_0_A REG32(0x40020000UL)
#define CLK_SELECT_SCB0 REG32(0x40020208UL)

#define SCB0_CTRL REG32(0x40060000UL)
#define SCB0_UART_CTRL REG32(0x40060040UL)
#define SCB0_UART_TX_CTRL REG32(0x40060044UL)
#define SCB0_UART_RX_CTRL REG32(0x40060048UL)
#define SCB0_TX_CTRL REG32(0x40060200UL)
#define SCB0_TX_FIFO_CTRL REG32(0x40060204UL)
#define SCB0_TX_FIFO_STATUS REG32(0x40060208UL)
#define SCB0_TX_FIFO_WR REG32(0x40060240UL)
#define SCB0_RX_CTRL REG32(0x40060300UL)
#define SCB0_RX_FIFO_CTRL REG32(0x40060304UL)
#define SCB0_RX_FIFO_STATUS REG32(0x40060308UL)
#define SCB0_RX_FIFO_RD REG32(0x40060340UL)

#define ENABLED (1UL << 31)
#define FIFO_CLEAR (1UL << 16)
#define FIFO_USED_MASK 0xFUL
#define FIFO_DEPTH 8U

void uart_init(void)
{
    /* 24 MHz / 13 / 16 = 115384.6 baud (0.16% above 115200). */
    CLK_DIVIDER_0_A = ENABLED | 12U;
    CLK_SELECT_SCB0 = 1U << 4; /* Divider bank 0, output A. */

    /* P4[0] = SCB0 RX; P4[1] = SCB0 TX. */
    PRT4_DR |= 1U << 1; /* Idle high before switching the pin to SCB0. */
    PRT4_PC = (PRT4_PC & ~0x3FUL) | 1U | (6U << 3);
    HSIOM_PORT_SEL4 = (HSIOM_PORT_SEL4 & ~0xFFUL) | 0x99U;

    SCB0_CTRL = 0;
    SCB0_UART_CTRL = 0; /* Standard UART. */
    SCB0_UART_TX_CTRL = 1U; /* One stop bit, no parity. */
    SCB0_UART_RX_CTRL = 1U; /* One stop bit, no parity. */
    SCB0_TX_CTRL = ENABLED | 7U; /* Eight bits, LSB first. */
    SCB0_RX_CTRL = ENABLED | 7U;
    SCB0_TX_FIFO_CTRL = FIFO_CLEAR;
    SCB0_RX_FIFO_CTRL = FIFO_CLEAR;
    SCB0_TX_FIFO_CTRL = 0;
    SCB0_RX_FIFO_CTRL = 0;
    SCB0_CTRL = ENABLED | (2U << 24) | 15U; /* UART, 16x oversampling. */
}

int uart_read(void)
{
    if ((SCB0_RX_FIFO_STATUS & FIFO_USED_MASK) == 0U)
        return -1;
    return (int)(SCB0_RX_FIFO_RD & 0xFFU);
}

void uart_write_byte(uint8_t value)
{
    while ((SCB0_TX_FIFO_STATUS & FIFO_USED_MASK) >= FIFO_DEPTH) { }
    SCB0_TX_FIFO_WR = value;
}

void uart_write(const char *text)
{
    while (*text)
        uart_write_byte((uint8_t)*text++);
}
