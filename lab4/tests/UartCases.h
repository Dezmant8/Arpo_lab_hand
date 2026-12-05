#ifndef UART_CASES_H
#define UART_CASES_H
#include "IEcoUart1.h"
#include "IEcoInterfaceBus1.h"

int16_t UartLifetime(IEcoInterfaceBus1* bus, uint32_t clockHz);
int16_t UartCases(IEcoUart1* uart, uint32_t clockHz);
#endif
