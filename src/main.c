#include "device.h"
#include "uart.h"

#define LED_MASK (1UL << 6)
#define LED_PERIOD_CYCLES 12000000UL /* Half a second at 24 MHz. */
#define SYSTICK_MASK 0xFFFFFFUL

static void led_init(void)
{
    PRT1_DR &= ~LED_MASK;
    PRT1_PC = (PRT1_PC & ~(7UL << 18)) | (6UL << 18);
}

static void remember(char recent[5], char byte)
{
    for (unsigned i = 0; i < 4; ++i)
        recent[i] = recent[i + 1];
    recent[4] = byte;
}

static int matches(const char recent[5], const char *word)
{
    for (unsigned i = 0; i < 5; ++i) {
        if (recent[i] != word[i])
            return 0;
    }
    return 1;
}

int main(void)
{
    static char recent[5];
    int blinking = 1;
    uint32_t elapsed = 0;

    led_init();
    uart_init();

    SysTick->LOAD = SYSTICK_MASK;
    SysTick->VAL = 0;
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_ENABLE_Msk;
    uint32_t previous = SysTick->VAL;

    for (;;) {
        uint32_t now = SysTick->VAL;
        uint32_t delta = (previous - now) & SYSTICK_MASK;
        previous = now;

        if (blinking) {
            elapsed += delta;
            if (elapsed >= LED_PERIOD_CYCLES) {
                elapsed -= LED_PERIOD_CYCLES;
                PRT1_DR ^= LED_MASK;
            }
        }

        int received = uart_read();
        if (received < 0)
            continue;

        char byte = (char)received;
        uart_write_byte((uint8_t)byte); /* Echo each received character. */
        if (byte == '\r')
            uart_write_byte('\n');

        remember(recent, byte);
        if (matches(recent, "hello")) {
            uart_write("\r\nHappy looping Hello World :D\r\n");
        } else if (matches(recent, "blink")) {
            blinking = !blinking;
            elapsed = 0;
            if (!blinking)
                PRT1_DR &= ~LED_MASK;
        }
    }
}
