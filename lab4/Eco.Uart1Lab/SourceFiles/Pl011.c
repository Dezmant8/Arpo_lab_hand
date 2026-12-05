#include "Pl011.h"

/* Register offsets from BCM2835 ARM Peripherals, section 13.4. */
enum {
    DATA = 0x00 / 4,
    ERROR_CLEAR = 0x04 / 4,
    FLAGS = 0x18 / 4,
    INTEGER_DIVISOR = 0x24 / 4,
    FRACTIONAL_DIVISOR = 0x28 / 4,
    LINE_CONTROL = 0x2c / 4,
    CONTROL = 0x30 / 4,
    INTERRUPT_MASK = 0x38 / 4,
    INTERRUPT_CLEAR = 0x44 / 4
};

enum {
    BUSY = 1u << 3,
    RX_EMPTY = 1u << 4,
    TX_FULL = 1u << 5,
    FIFO_ENABLE = 1u << 4,
    EIGHT_DATA_BITS = 3u << 5,
    UART_ENABLE = 1u,
    TX_ENABLE = 1u << 8,
    RX_ENABLE = 1u << 9,
    RX_ERRORS = 0xf00u
};

typedef char Pl011RegisterMustBe32Bits[sizeof(uint32_t) == 4 ? 1 : -1];

int16_t Pl011Configure(volatile uint32_t* port, uint32_t clockHz, uint32_t baud)
{
    uint64_t divisor64;
    uint64_t clocksPerBit;

    if (port == 0 || baud == 0) {
        return PL011_INVALID;
    }
    clocksPerBit = (uint64_t)baud * 16u;
    if (clockHz < clocksPerBit || clockHz > clocksPerBit * 65535u) {
        return PL011_INVALID;
    }
    /* IBRD:FBRD is a 16.6 fixed-point divisor. Round once before splitting. */
    divisor64 = ((uint64_t)clockHz * 4u + baud / 2u) / baud;

    port[CONTROL] = 0;
    while ((port[FLAGS] & BUSY) != 0) {
        /* Finish the current character before changing line control. */
    }
    port[LINE_CONTROL] = 0;
    port[INTERRUPT_MASK] = 0;
    port[INTERRUPT_CLEAR] = 0x7ffu;
    port[ERROR_CLEAR] = 0;
    port[INTEGER_DIVISOR] = (uint32_t)(divisor64 >> 6);
    port[FRACTIONAL_DIVISOR] = (uint32_t)(divisor64 & 63u);
    port[LINE_CONTROL] = EIGHT_DATA_BITS | FIFO_ENABLE;
    port[CONTROL] = UART_ENABLE | TX_ENABLE | RX_ENABLE;
    return PL011_OK;
}

int16_t Pl011TryWrite(volatile uint32_t* port, uint8_t value)
{
    if (port == 0) {
        return PL011_INVALID;
    }
    if ((port[FLAGS] & TX_FULL) != 0) {
        return PL011_WOULD_BLOCK;
    }
    port[DATA] = value;
    return PL011_OK;
}

int16_t Pl011TryRead(volatile uint32_t* port, uint8_t* value)
{
    uint32_t word;

    if (port == 0 || value == 0) {
        return PL011_INVALID;
    }
    if ((port[FLAGS] & RX_EMPTY) != 0) {
        return PL011_WOULD_BLOCK;
    }
    /* A read pops one FIFO entry, including the error flags for that byte. */
    word = port[DATA];
    if ((word & RX_ERRORS) != 0) {
        port[ERROR_CLEAR] = 0;
        return PL011_RECEIVE_ERROR;
    }
    *value = (uint8_t)word;
    return PL011_OK;
}
