#include "Pl011.h"

/* Register offsets from BCM2837 ARM Peripherals, section 13.4. */
enum {
    DR = 0x00 / 4,
    RSRECR = 0x04 / 4,
    FR = 0x18 / 4,
    IBRD = 0x24 / 4,
    FBRD = 0x28 / 4,
    LCRH = 0x2c / 4,
    CR = 0x30 / 4,
    IMSC = 0x38 / 4,
    ICR = 0x44 / 4
};

enum {
    BUSY = 1u << 3,
    RXFE = 1u << 4,
    TXFF = 1u << 5,
    FEN = 1u << 4,
    EIGHT_DATA_BITS = 3u << 5,
    UARTEN = 1u,
    TXE = 1u << 8,
    RXE = 1u << 9,
    RX_ERRORS = 0xf00u
};

typedef char Pl011RegisterMustBe32Bits[sizeof(uint32_t) == 4 ? 1 : -1];

int16_t Pl011Configure(volatile uint32_t* port, uint32_t clockHz, uint32_t baud)
{
    uint64_t divisor64;
    uint64_t clocksPerBit;

    if (port == 0 || baud == 0) {
        return ERR_ECO_INVALIDARG;
    }
    clocksPerBit = (uint64_t)baud * 16u;
    if (clockHz < clocksPerBit || clockHz > clocksPerBit * 65535u) {
        return ERR_ECO_INVALIDARG;
    }
    /* IBRD:FBRD is a 16.6 fixed-point divisor. Round once before splitting. */
    divisor64 = ((uint64_t)clockHz * 4u + baud / 2u) / baud;

    port[CR] = 0;
    while ((port[FR] & BUSY) != 0) {
        /* Finish the current character before changing line control. */
    }
    port[LCRH] = 0;
    port[IMSC] = 0;
    port[ICR] = 0x7ffu;
    port[RSRECR] = 0;
    port[IBRD] = (uint32_t)(divisor64 >> 6);
    port[FBRD] = (uint32_t)(divisor64 & 63u);
    port[LCRH] = EIGHT_DATA_BITS | FEN;
    port[CR] = UARTEN | TXE | RXE;
    return ERR_ECO_SUCCESS;
}

int16_t Pl011TryWrite(volatile uint32_t* port, uint8_t value)
{
    if (port == 0) {
        return ERR_ECO_INVALIDARG;
    }
    if ((port[FR] & TXFF) != 0) {
        return ECO_UART_AGAIN;
    }
    port[DR] = value;
    return ERR_ECO_SUCCESS;
}

int16_t Pl011TryRead(volatile uint32_t* port, uint8_t* value)
{
    uint32_t word;

    if (port == 0 || value == 0) {
        return ERR_ECO_INVALIDARG;
    }
    if ((port[FR] & RXFE) != 0) {
        return ECO_UART_AGAIN;
    }
    /* A read pops one FIFO entry, including the error flags for that byte. */
    word = port[DR];
    if ((word & RX_ERRORS) != 0) {
        port[RSRECR] = 0;
        return ERR_ECO_FAIL;
    }
    *value = (uint8_t)word;
    return ERR_ECO_SUCCESS;
}
