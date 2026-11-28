#include "serial.h"

/*
 * Standard 16550A UART register offsets from COM1 base (0x3F8).
 */
#define UART_REG_DATA   0U /* RBR (read) / THR (write) when DLAB=0, DLL when DLAB=1 */
#define UART_REG_IER    1U /* Interrupt Enable Register when DLAB=0, DLM when DLAB=1 */
#define UART_REG_FCR    2U /* FIFO Control Register (write) */
#define UART_REG_LCR    3U /* Line Control Register */
#define UART_REG_MCR    4U /* Modem Control Register */
#define UART_REG_LSR    5U /* Line Status Register */
#define UART_REG_SCR    7U /* Scratch Register */

#define UART_LSR_THRE   0x20U /* Transmit Holding Register Empty */
#define UART_LSR_DR     0x01U /* Data Ready */

static inline void outb(uint16_t port, uint8_t val)
{
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

static inline uint8_t inb(uint16_t port)
{
    uint8_t ret;
    __asm__ volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

int shakti_serial_init(void)
{
    uint32_t spin;

    /* 1. Disable all UART interrupts */
    outb((uint16_t)(SHAKTI_COM1_PORT + UART_REG_IER), 0x00U);

    /* 2. Enable DLAB (bit 7) to set baud rate divisor to 1 (115200 baud) */
    outb((uint16_t)(SHAKTI_COM1_PORT + UART_REG_LCR), 0x80U);
    outb((uint16_t)(SHAKTI_COM1_PORT + UART_REG_DATA), 0x01U); /* Divisor low byte */
    outb((uint16_t)(SHAKTI_COM1_PORT + UART_REG_IER),  0x00U); /* Divisor high byte */

    /* 3. Clear DLAB, configure 8 bits, no parity, 1 stop bit (8N1 = 0x03) */
    outb((uint16_t)(SHAKTI_COM1_PORT + UART_REG_LCR), 0x03U);

    /* 4. Enable FIFO, clear TX/RX queues, 14-byte threshold (0xC7) */
    outb((uint16_t)(SHAKTI_COM1_PORT + UART_REG_FCR), 0xC7U);

    /* 5. Test UART in loopback mode (MCR = 0x1E) with bounded wait */
    outb((uint16_t)(SHAKTI_COM1_PORT + UART_REG_MCR), 0x1EU);
    outb((uint16_t)(SHAKTI_COM1_PORT + UART_REG_DATA), 0xAEU);

    spin = 0U;
    while (((inb((uint16_t)(SHAKTI_COM1_PORT + UART_REG_LSR)) & UART_LSR_DR) == 0U) &&
           (spin < SHAKTI_SERIAL_TX_SPIN_LIMIT)) {
        spin++;
    }
    if (spin >= SHAKTI_SERIAL_TX_SPIN_LIMIT ||
        inb((uint16_t)(SHAKTI_COM1_PORT + UART_REG_DATA)) != 0xAEU) {
        return 0;
    }

    /* 6. Set normal operation: DTR + RTS + OUT1 + OUT2 (0x0F) */
    outb((uint16_t)(SHAKTI_COM1_PORT + UART_REG_MCR), 0x0FU);
    return 1;
}

int shakti_serial_putc(char c)
{
    uint32_t spin = 0U;
    while ((inb((uint16_t)(SHAKTI_COM1_PORT + UART_REG_LSR)) & UART_LSR_THRE) == 0U) {
        spin++;
        if (spin >= SHAKTI_SERIAL_TX_SPIN_LIMIT) {
            return 0;
        }
    }
    outb((uint16_t)(SHAKTI_COM1_PORT + UART_REG_DATA), (uint8_t)c);
    return 1;
}

int shakti_serial_write_bounded(const char *s, size_t max_len)
{
    size_t i;
    if (s == NULL) {
        return 0;
    }
    for (i = 0U; i < max_len; i++) {
        if (s[i] == '\0') {
            return 1;
        }
        if (s[i] == '\n' && (i == 0U || s[i - 1U] != '\r')) {
            if (!shakti_serial_putc('\r')) {
                return 0;
            }
        }
        if (!shakti_serial_putc(s[i])) {
            return 0;
        }
    }
    /* Return 1 only if NUL terminator was reached at max_len */
    return (s[max_len] == '\0') ? 1 : 0;
}
