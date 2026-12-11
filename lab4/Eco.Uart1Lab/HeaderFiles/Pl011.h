#ifndef ECO_UART1_LAB_PL011_H
#define ECO_UART1_LAB_PL011_H

#include "IEcoUart1.h"

/* Physical address of UART0 on the emulated Raspberry Pi 3B. */
#define RASPI3_UART0 ((volatile uint32_t*)0x3f201000UL)

int16_t Pl011Configure(volatile uint32_t* port, uint32_t clockHz, uint32_t baud);
int16_t Pl011TryWrite(volatile uint32_t* port, uint8_t value);
int16_t Pl011TryRead(volatile uint32_t* port, uint8_t* value);

#endif
