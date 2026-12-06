/* Eco.Lab4 / MySimpleEcoOS, adapted from the teaching project by V. Bashev.
 * This client uses the SDK bus, heap, mailbox and video services on raspi3b. */
#include "IEcoSystem1.h"
#include "IdEcoInterfaceBus1.h"
#include "IEcoInterfaceBus1MemExt.h"
#include "IdEcoMemoryManager1.h"
#include "IdEcoIPCCMailbox1.h"
#include "DefEcoIPCCMailbox1BCM283x.h"
#include "IdEcoVFB1.h"
#include "IEcoVBIOS1Video.h"
#include "IdEcoUart1Lab.h"

extern char_t __heap_start__;

static int16_t StartHeap(IEcoInterfaceBus1* bus, IEcoMemoryManager1** heap) {
    IEcoInterfaceBus1MemExt* extension = 0;
    IEcoMemoryManager1* manager = 0;
    int16_t result;

    result = bus->pVTbl->RegisterComponent(bus, &CID_EcoMemoryManager1,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_0000000000000000000000004D656D31);
    if (result != 0) return result;
    result = bus->pVTbl->QueryInterface(bus, &IID_IEcoInterfaceBus1MemExt, (void**)&extension);
    if (result != 0 || extension == 0) return ERR_ECO_NOINTERFACE;
    result = extension->pVTbl->set_Manager(extension, &CID_EcoMemoryManager1);
    if (result == 0) result = extension->pVTbl->set_ExpandPool(extension, 1);
    extension->pVTbl->Release(extension);
    if (result != 0) return result;
    result = bus->pVTbl->QueryComponent(bus, &CID_EcoMemoryManager1, 0,
        &IID_IEcoMemoryManager1, (void**)&manager);
    if (result != 0 || manager == 0) return ERR_ECO_GET_MEMORY_ALLOCATOR;
    result = manager->pVTbl->Init(manager, &__heap_start__, 0x080000);
    if (result == 0) {
        *heap = manager;
    } else {
        manager->pVTbl->Release(manager);
    }
    return result;
}

static int16_t GetClock(IEcoInterfaceBus1* bus, uint32_t* hz) {
    IEcoIPCCMailbox1* mailbox = 0;
    uint32_t reply[5] = {0};
    int16_t result;

    result = bus->pVTbl->RegisterComponent(bus, &CID_EcoIPCCMailbox1,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_F10BC39A4F2143CF8A1E104650A2C302);
    if (result != 0) return result;
    result = bus->pVTbl->QueryComponent(bus, &CID_EcoIPCCMailbox1, 0,
        &IID_IEcoIPCCMailbox1, (void**)&mailbox);
    if (result != 0 || mailbox == 0) return ERR_ECO_FAIL;
    result = mailbox->pVTbl->ProcessingByArgs(mailbox, ECO_MB_CHANNEL_PROPERTY_ARM,
        reply, 5, ECO_MB_CHANNEL_PROPERTY_GET_CLOCK_RATE, 8u, 4u, CLK_UART_ID, 0u);
    mailbox->pVTbl->Release(mailbox);
    if (result != 0 || reply[2] != 0x80000008u || reply[3] != CLK_UART_ID || reply[4] == 0) {
        return ERR_ECO_FAIL;
    }
    *hz = reply[4];
    return 0;
}

static int16_t ShowMessage(IEcoInterfaceBus1* bus) {
    IEcoVFB1* framebuffer = 0;
    IEcoVBIOS1Video* video = 0;
    ECO_VFB_1_SCREEN_MODE mode = {0};
    static char_t title[] = "Eco OS | Lab 4 | Raspberry Pi 3B";
    static char_t status[] = "UART0 PL011   115200 baud   8N1";
    static char_t echo[] = "Component tests passed. Type in the serial terminal.";
    int16_t result;

    result = bus->pVTbl->RegisterComponent(bus, &CID_EcoVFB1,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_939B1DCDB6404F7D9C072291AF252188);
    if (result != 0) return result;
    result = bus->pVTbl->QueryComponent(bus, &CID_EcoVFB1, 0, &IID_IEcoVFB1, (void**)&framebuffer);
    if (result != 0 || framebuffer == 0) return ERR_ECO_FAIL;
    result = framebuffer->pVTbl->get_Mode(framebuffer, &mode);
    if (result == 0) result = framebuffer->pVTbl->Create(framebuffer, 0, 0, mode.Width, mode.Height);
    if (result == 0) result = framebuffer->pVTbl->QueryInterface(framebuffer,
        &IID_IEcoVBIOS1Video, (void**)&video);
    if (result == 0 && video == 0) result = ERR_ECO_NOINTERFACE;
    if (result == 0) {
        result = video->pVTbl->WriteString(video, 0, 0, 0, 0,
            CHARACTER_ATTRIBUTE_FORE_COLOR_GREEN, title, sizeof(title) - 1);
        if (result == 0) result = video->pVTbl->WriteString(video, 0, 0, 0, 2,
            CHARACTER_ATTRIBUTE_FORE_COLOR_WHITTE, status, sizeof(status) - 1);
        if (result == 0) result = video->pVTbl->WriteString(video, 0, 0, 0, 4,
            CHARACTER_ATTRIBUTE_FORE_COLOR_WHITTE, echo, sizeof(echo) - 1);
        video->pVTbl->Release(video);
    }
    framebuffer->pVTbl->Release(framebuffer);
    return result;
}

static int16_t SendByte(IEcoUart1* uart, uint8_t value) {
    int16_t status;
    do {
        status = uart->pVTbl->TryWrite(uart, value);
    } while (status == ECO_UART_AGAIN);
    return status;
}

static int16_t Echo(IEcoUart1* uart) {
    const char_t* banner = "UART ready\r\n";
    uint8_t value = 0;
    int16_t result;

    while (*banner != 0) {
        result = SendByte(uart, (uint8_t)*banner++);
        if (result != 0) return result;
    }
    for (;;) {
        result = uart->pVTbl->TryRead(uart, &value);
        if (result == ECO_UART_AGAIN) continue;
        if (result != 0) return result;
        result = SendByte(uart, value);
        if (result != 0) return result;
    }
}

/* Hold only IEcoUnknown, reacquire UART, and release the last reference. */
static int16_t UartLifetime(IEcoInterfaceBus1* bus, uint32_t clockHz) {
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

static int16_t UartCases(IEcoUart1* uart, uint32_t clockHz) {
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

int16_t EcoMain(IEcoUnknown* bootArgument) {
    IEcoInterfaceBus1* bus = 0;
    IEcoUart1* uart = 0;
    IEcoMemoryManager1* heap = 0;
    IEcoComponentFactory* busFactory = GetIEcoComponentFactoryPtr_00000000000000000000000042757331;
    uint32_t clockHz = 0;
    int16_t result;

    (void)bootArgument;
    result = busFactory->pVTbl->Alloc(busFactory, 0, 0, &IID_IEcoInterfaceBus1, (void**)&bus);
    if (result == 0 && bus != 0) {
        result = StartHeap(bus, &heap);
        if (result == 0) result = GetClock(bus, &clockHz);
        if (result == 0) result = bus->pVTbl->RegisterComponent(bus, &CID_EcoUart1Lab,
            (IEcoUnknown*)GetIEcoComponentFactoryPtr_ABEAF60061DB4BD99069992F52B8C41D);
        if (result == 0) result = UartLifetime(bus, clockHz);
        if (result == 0) result = bus->pVTbl->QueryComponent(bus, &CID_EcoUart1Lab, 0,
            &IID_IEcoUart1, (void**)&uart);
        if (result == 0 && uart != 0) {
            result = UartCases(uart, clockHz);
            if (result == 0) result = ShowMessage(bus);
            if (result == 0) result = Echo(uart);
            uart->pVTbl->Release(uart);
        }
        if (heap != 0) heap->pVTbl->Release(heap);
        bus->pVTbl->Release(bus);
    }
    /* The bare-metal entry has no caller to return to. */
    for (;;) {}
}
