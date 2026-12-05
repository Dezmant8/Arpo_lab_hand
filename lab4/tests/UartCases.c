#include "UartCases.h"
#include "IdEcoUart1Lab.h"

/* Hold only IEcoUnknown, reacquire UART, and release the last reference. */
int16_t UartLifetime(IEcoInterfaceBus1* bus, uint32_t clockHz) {
    IEcoComponentFactory* factory = GetIEcoComponentFactoryPtr_ABEAF60061DB4BD99069992F52B8C41D;
    IEcoUart1* instance = 0;
    IEcoUnknown* unknown = 0;
    void* output = bus;
    int16_t result;

    result = factory->pVTbl->Alloc(factory, (IEcoUnknown*)bus, (IEcoUnknown*)bus,
        &IID_IEcoUnknown, &output);
    if (result != ERR_ECO_NOAGGREGATION || output != 0) return ERR_ECO_FAIL;
    result = bus->pVTbl->QueryComponent(bus, &CID_EcoUart1Lab, 0,
        &IID_IEcoUart1, (void**)&instance);
    if (result != 0 || instance == 0) return ERR_ECO_FAIL;
    result = instance->pVTbl->QueryInterface(instance, &IID_IEcoUnknown, (void**)&unknown);
    instance->pVTbl->Release(instance);
    if (result != 0 || unknown == 0) return ERR_ECO_FAIL;
    instance = 0;
    result = unknown->pVTbl->QueryInterface(unknown, &IID_IEcoUart1, (void**)&instance);
    unknown->pVTbl->Release(unknown);
    if (result != 0 || instance == 0) return ERR_ECO_FAIL;
    result = instance->pVTbl->Configure(instance, clockHz, 115200);
    if (result != 0) return result;
    /* Both clients own the same hardware port and contribute one reference. */
    result = bus->pVTbl->QueryComponent(bus, &CID_EcoUart1Lab, 0,
        &IID_IEcoUnknown, (void**)&unknown);
    if (result != 0 || unknown == 0) return ERR_ECO_FAIL;
    if ((void*)unknown != (void*)instance) return ERR_ECO_FAIL;
    if (unknown->pVTbl->Release(unknown) != 1) return ERR_ECO_FAIL;
    return instance->pVTbl->Release(instance) == 0 ? 0 : ERR_ECO_FAIL;
}

int16_t UartCases(IEcoUart1* uart, uint32_t clockHz) {
    IEcoUnknown* unknown = 0;
    IEcoUart1* again = 0;
    void* other = uart;
    uint8_t value = 0x5a;
    int16_t result;

    result = uart->pVTbl->QueryInterface(uart, &IID_IEcoUnknown, (void**)&unknown);
    if (result != 0 || unknown == 0) return ERR_ECO_FAIL;
    result = unknown->pVTbl->QueryInterface(unknown, &IID_IEcoUart1, (void**)&again);
    unknown->pVTbl->Release(unknown);
    if (result != 0 || again == 0) return ERR_ECO_FAIL;
    result = again == uart ? 0 : ERR_ECO_FAIL;
    again->pVTbl->Release(again);
    if (result != 0) return result;
    if (uart->pVTbl->QueryInterface(uart, &IID_IEcoComponentFactory, &other) !=
        ERR_ECO_NOINTERFACE || other != 0) return ERR_ECO_FAIL;
    if (uart->pVTbl->TryWrite(uart, 0) != ERR_ECO_FAIL) return ERR_ECO_FAIL;
    if (uart->pVTbl->TryRead(uart, &value) != ERR_ECO_FAIL) return ERR_ECO_FAIL;
    if (uart->pVTbl->Configure(uart, clockHz, 0) != ERR_ECO_INVALIDARG) return ERR_ECO_FAIL;
    if (uart->pVTbl->Configure(uart, 0, 115200) != ERR_ECO_INVALIDARG) return ERR_ECO_FAIL;
    if (uart->pVTbl->Configure(uart, clockHz, 115200) != 0) return ERR_ECO_FAIL;
    if (uart->pVTbl->TryRead(uart, 0) != ERR_ECO_POINTER) return ERR_ECO_FAIL;
    return 0;
}
