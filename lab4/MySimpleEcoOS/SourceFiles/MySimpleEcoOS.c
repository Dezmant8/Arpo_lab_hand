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

static int16_t StartHeap(IEcoInterfaceBus1* pIBus, IEcoMemoryManager1** ppIMemMgr) {
    IEcoInterfaceBus1MemExt* pIMemExt = 0;
    IEcoMemoryManager1* pIMemMgr = 0;
    int16_t result;

    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoMemoryManager1,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_0000000000000000000000004D656D31);
    if (result != 0) return result;
    result = pIBus->pVTbl->QueryInterface(pIBus, &IID_IEcoInterfaceBus1MemExt, (void**)&pIMemExt);
    if (result != 0 || pIMemExt == 0) return ERR_ECO_NOINTERFACE;
    result = pIMemExt->pVTbl->set_Manager(pIMemExt, &CID_EcoMemoryManager1);
    if (result == 0) result = pIMemExt->pVTbl->set_ExpandPool(pIMemExt, 1);
    pIMemExt->pVTbl->Release(pIMemExt);
    if (result != 0) return result;
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoMemoryManager1, 0,
        &IID_IEcoMemoryManager1, (void**)&pIMemMgr);
    if (result != 0 || pIMemMgr == 0) return ERR_ECO_GET_MEMORY_ALLOCATOR;
    result = pIMemMgr->pVTbl->Init(pIMemMgr, &__heap_start__, 0x080000);
    if (result == 0) {
        *ppIMemMgr = pIMemMgr;
    } else {
        pIMemMgr->pVTbl->Release(pIMemMgr);
    }
    return result;
}

static int16_t GetClock(IEcoInterfaceBus1* pIBus, uint32_t* hz) {
    IEcoIPCCMailbox1* pIMailbox = 0;
    uint32_t buffer[5] = {0};
    int16_t result;

    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoIPCCMailbox1,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_F10BC39A4F2143CF8A1E104650A2C302);
    if (result != 0) return result;
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoIPCCMailbox1, 0,
        &IID_IEcoIPCCMailbox1, (void**)&pIMailbox);
    if (result != 0 || pIMailbox == 0) return ERR_ECO_FAIL;
    result = pIMailbox->pVTbl->ProcessingByArgs(pIMailbox, ECO_MB_CHANNEL_PROPERTY_ARM,
        buffer, 5, ECO_MB_CHANNEL_PROPERTY_GET_CLOCK_RATE, 8u, 4u, CLK_UART_ID, 0u);
    pIMailbox->pVTbl->Release(pIMailbox);
    if (result != 0 || buffer[2] != 0x80000008u || buffer[3] != CLK_UART_ID || buffer[4] == 0) {
        return ERR_ECO_FAIL;
    }
    *hz = buffer[4];
    return 0;
}

static int16_t ShowMessage(IEcoInterfaceBus1* pIBus) {
    IEcoVFB1* pIVFB = 0;
    IEcoVBIOS1Video* pIVideo = 0;
    ECO_VFB_1_SCREEN_MODE xScreenMode = {0};
    static char_t title[] = "Eco OS | Lab 4 | Raspberry Pi 3B";
    static char_t status[] = "UART0 PL011   115200 baud   8N1";
    static char_t echo[] = "Component tests passed. Type in the serial terminal.";
    int16_t result;

    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoVFB1,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_939B1DCDB6404F7D9C072291AF252188);
    if (result != 0) return result;
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoVFB1, 0, &IID_IEcoVFB1, (void**)&pIVFB);
    if (result != 0 || pIVFB == 0) return ERR_ECO_FAIL;
    result = pIVFB->pVTbl->get_Mode(pIVFB, &xScreenMode);
    if (result == 0) result = pIVFB->pVTbl->Create(pIVFB, 0, 0, xScreenMode.Width, xScreenMode.Height);
    if (result == 0) result = pIVFB->pVTbl->QueryInterface(pIVFB,
        &IID_IEcoVBIOS1Video, (void**)&pIVideo);
    if (result == 0 && pIVideo == 0) result = ERR_ECO_NOINTERFACE;
    if (result == 0) {
        result = pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 0, 0,
            CHARACTER_ATTRIBUTE_FORE_COLOR_GREEN, title, sizeof(title) - 1);
        if (result == 0) result = pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 0, 2,
            CHARACTER_ATTRIBUTE_FORE_COLOR_WHITTE, status, sizeof(status) - 1);
        if (result == 0) result = pIVideo->pVTbl->WriteString(pIVideo, 0, 0, 0, 4,
            CHARACTER_ATTRIBUTE_FORE_COLOR_WHITTE, echo, sizeof(echo) - 1);
        pIVideo->pVTbl->Release(pIVideo);
    }
    pIVFB->pVTbl->Release(pIVFB);
    return result;
}

static int16_t SendByte(IEcoUart1* pIUart, uint8_t value) {
    int16_t result;
    do {
        result = pIUart->pVTbl->TryWrite(pIUart, value);
    } while (result == ECO_UART_AGAIN);
    return result;
}

static int16_t Echo(IEcoUart1* pIUart) {
    const char_t* banner = "UART ready\r\n";
    uint8_t value = 0;
    int16_t result;

    while (*banner != 0) {
        result = SendByte(pIUart, (uint8_t)*banner++);
        if (result != 0) return result;
    }
    for (;;) {
        result = pIUart->pVTbl->TryRead(pIUart, &value);
        if (result == ECO_UART_AGAIN) continue;
        if (result != 0) return result;
        result = SendByte(pIUart, value);
        if (result != 0) return result;
    }
}

/* Hold only IEcoUnknown, reacquire UART, and release the last reference. */
static int16_t UartLifetime(IEcoInterfaceBus1* pIBus, uint32_t clockHz) {
    IEcoComponentFactory* factory = GetIEcoComponentFactoryPtr_ABEAF60061DB4BD99069992F52B8C41D;
    IEcoUart1* pIUart = 0;
    IEcoUnknown* pIUnk = 0;
    void* output = pIBus;
    int16_t result;

    result = factory->pVTbl->Alloc(factory, (IEcoUnknown*)pIBus, (IEcoUnknown*)pIBus,
        &IID_IEcoUnknown, &output);
    if (result != ERR_ECO_NOAGGREGATION || output != 0) return ERR_ECO_FAIL;
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoUart1Lab, 0,
        &IID_IEcoUart1, (void**)&pIUart);
    if (result != 0 || pIUart == 0) return ERR_ECO_FAIL;
    result = pIUart->pVTbl->QueryInterface(pIUart, &IID_IEcoUnknown, (void**)&pIUnk);
    pIUart->pVTbl->Release(pIUart);
    if (result != 0 || pIUnk == 0) return ERR_ECO_FAIL;
    pIUart = 0;
    result = pIUnk->pVTbl->QueryInterface(pIUnk, &IID_IEcoUart1, (void**)&pIUart);
    pIUnk->pVTbl->Release(pIUnk);
    if (result != 0 || pIUart == 0) return ERR_ECO_FAIL;
    result = pIUart->pVTbl->Configure(pIUart, clockHz, 115200);
    if (result != 0) return result;
    /* Both clients own the same hardware port and contribute one reference. */
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoUart1Lab, 0,
        &IID_IEcoUnknown, (void**)&pIUnk);
    if (result != 0 || pIUnk == 0) return ERR_ECO_FAIL;
    if ((void*)pIUnk != (void*)pIUart) return ERR_ECO_FAIL;
    if (pIUnk->pVTbl->Release(pIUnk) != 1) return ERR_ECO_FAIL;
    return pIUart->pVTbl->Release(pIUart) == 0 ? 0 : ERR_ECO_FAIL;
}

static int16_t UartCases(IEcoUart1* pIUart, uint32_t clockHz) {
    IEcoUnknown* pIUnk = 0;
    IEcoUart1* again = 0;
    void* other = pIUart;
    uint8_t value = 0x5a;
    int16_t result;

    result = pIUart->pVTbl->QueryInterface(pIUart, &IID_IEcoUnknown, (void**)&pIUnk);
    if (result != 0 || pIUnk == 0) return ERR_ECO_FAIL;
    result = pIUnk->pVTbl->QueryInterface(pIUnk, &IID_IEcoUart1, (void**)&again);
    pIUnk->pVTbl->Release(pIUnk);
    if (result != 0 || again == 0) return ERR_ECO_FAIL;
    result = again == pIUart ? 0 : ERR_ECO_FAIL;
    again->pVTbl->Release(again);
    if (result != 0) return result;
    if (pIUart->pVTbl->QueryInterface(pIUart, &IID_IEcoComponentFactory, &other) !=
        ERR_ECO_NOINTERFACE || other != 0) return ERR_ECO_FAIL;
    if (pIUart->pVTbl->TryWrite(pIUart, 0) != ERR_ECO_FAIL) return ERR_ECO_FAIL;
    if (pIUart->pVTbl->TryRead(pIUart, &value) != ERR_ECO_FAIL) return ERR_ECO_FAIL;
    if (pIUart->pVTbl->Configure(pIUart, clockHz, 0) != ERR_ECO_INVALIDARG) return ERR_ECO_FAIL;
    if (pIUart->pVTbl->Configure(pIUart, 0, 115200) != ERR_ECO_INVALIDARG) return ERR_ECO_FAIL;
    if (pIUart->pVTbl->Configure(pIUart, clockHz, 115200) != 0) return ERR_ECO_FAIL;
    if (pIUart->pVTbl->TryRead(pIUart, 0) != ERR_ECO_POINTER) return ERR_ECO_FAIL;
    return 0;
}

int16_t EcoMain(IEcoUnknown* pIUnk) {
    IEcoInterfaceBus1* pIBus = 0;
    IEcoUart1* pIUart = 0;
    IEcoMemoryManager1* pIMemMgr = 0;
    uint32_t clockHz = 0;
    int16_t result;

    (void)pIUnk;
    result = GetIEcoComponentFactoryPtr_00000000000000000000000042757331->pVTbl->Alloc(GetIEcoComponentFactoryPtr_00000000000000000000000042757331, 0, 0, &IID_IEcoInterfaceBus1, (void **)&pIBus);
    if (result == 0 && pIBus != 0) {
        result = StartHeap(pIBus, &pIMemMgr);
        if (result == 0) result = GetClock(pIBus, &clockHz);
        if (result == 0) result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoUart1Lab,
            (IEcoUnknown*)GetIEcoComponentFactoryPtr_ABEAF60061DB4BD99069992F52B8C41D);
        if (result == 0) result = UartLifetime(pIBus, clockHz);
        if (result == 0) result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoUart1Lab, 0,
            &IID_IEcoUart1, (void**)&pIUart);
        if (result == 0 && pIUart != 0) {
            result = UartCases(pIUart, clockHz);
            if (result == 0) result = ShowMessage(pIBus);
            if (result == 0) result = Echo(pIUart);
            pIUart->pVTbl->Release(pIUart);
        }
        if (pIMemMgr != 0) pIMemMgr->pVTbl->Release(pIMemMgr);
        pIBus->pVTbl->Release(pIBus);
    }
    /* The bare-metal entry has no caller to return to. */
    for (;;) {}
}
