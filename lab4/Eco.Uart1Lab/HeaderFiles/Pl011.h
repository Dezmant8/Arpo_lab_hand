#ifndef ECO_UART1_LAB_PL011_H
#define ECO_UART1_LAB_PL011_H

#include "IEcoBase1.h"

/* Physical address of UART0 on the emulated Raspberry Pi 3B. */
#define RASPI3_UART0 ((volatile uint32_t*)0x3f201000UL)

enum {
    PL011_OK = 0,
    PL011_WOULD_BLOCK = 1,
    PL011_INVALID = ERR_ECO_INVALIDARG,
    PL011_RECEIVE_ERROR = ERR_ECO_FAIL
};

int16_t Pl011Configure(volatile uint32_t* port, uint32_t clockHz, uint32_t baud);
int16_t Pl011TryWrite(volatile uint32_t* port, uint8_t value);
int16_t Pl011TryRead(volatile uint32_t* port, uint8_t* value);

#endif
