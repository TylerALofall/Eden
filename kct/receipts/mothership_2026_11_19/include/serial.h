#ifndef SHAKTI_SERIAL_H
#define SHAKTI_SERIAL_H

#include <stddef.h>
#include <stdint.h>

/* Standard x86 PC COM1 I/O port base */
#define SHAKTI_COM1_PORT 0x3F8U

/* Maximum spin iterations waiting for UART TX holding register empty */
#define SHAKTI_SERIAL_TX_SPIN_LIMIT 100000U

/*
 * Initializes COM1 (115200 baud, 8N1, FIFO enabled, IRQs disabled).
 * Returns 1 if UART scratch/loopback check passes, 0 if UART appears absent/faulty.
 */
int shakti_serial_init(void);

/*
 * Writes a single byte to COM1 with a bounded spin timeout.
 * Returns 1 if transmitted, 0 if TX timeout expired.
 */
int shakti_serial_putc(char c);

/*
 * Writes up to max_len bytes from a NUL-terminated string to COM1.
 * Converts bare '\n' into "\r\n" for terminal/screen-reader compatibility.
 * Returns 1 if all bytes transmitted before max_len/timeout, 0 otherwise.
 */
int shakti_serial_write_bounded(const char *s, size_t max_len);

#endif /* SHAKTI_SERIAL_H */
