/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   MySimpleEcoOS
 * </сводка>
 *
 * <описание>
 *   Данный исходный файл является точкой входа
 * </описание>
 *
 * <автор>
 *   Copyright (c) 2018 Vladimir Bashev. All rights reserved.
 * </автор>
 *
 */


/* Eco OS */
#include "IEcoSystem1.h"
#include "IdEcoMemoryManager1.h"
#include "IdEcoInterfaceBus1.h"
#include "IEcoInterfaceBus1MemExt.h"
#include "IdEcoIPCCMailbox1.h"
#include "IdEcoVFB1.h"
#include "IEcoVBIOS1Video.h"
#include "DefEcoIPCCMailbox1BCM283x.h"
#include "IdEcoUart1Lab.h"

extern char_t __heap_start__;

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

/* Test results use the template's framebuffer. UART stays available for echo. */
static IEcoVBIOS1Video* g_pIVideo = 0;
static uint16_t g_iPassed = 0;
static uint16_t g_iFailed = 0;

static uint8_t WriteText(uint8_t column, uint8_t row, uint8_t color, char_t* text) {
    uint16_t count = 0;
    while (text[count] != 0) {
        ++count;
    }
    g_pIVideo->pVTbl->WriteString(g_pIVideo, 0, 0, column, row, color, text, count);
    return (uint8_t)(column + count);
}

static void Check(char_t* name, bool_t passed) {
    uint8_t row = (uint8_t)(2 + g_iPassed + g_iFailed);
    if (passed) {
        WriteText(0, row, CHARACTER_ATTRIBUTE_FORE_COLOR_LIGHT_GREEN, "[OK]");
        ++g_iPassed;
    }
    else {
        WriteText(0, row, CHARACTER_ATTRIBUTE_FORE_COLOR_LIGHT_RED, "[FAIL]");
        ++g_iFailed;
    }
    WriteText(7, row, CHARACTER_ATTRIBUTE_FORE_COLOR_WHITTE, name);
}

static void WriteCount(uint8_t column, uint8_t row, char_t* label, uint16_t count) {
    char_t digits[6];
    uint16_t pos = sizeof(digits) - 1;
    digits[pos] = 0;
    do {
        digits[--pos] = (char_t)('0' + count % 10);
        count /= 10;
    } while (count != 0);
    column = WriteText(column, row, CHARACTER_ATTRIBUTE_FORE_COLOR_WHITTE, label);
    WriteText(column, row, CHARACTER_ATTRIBUTE_FORE_COLOR_WHITTE, digits + pos);
}

/* Release the first UART reference before reacquiring it through IEcoUnknown. */
static void UartLifetime(IEcoInterfaceBus1* pIBus, uint32_t clockHz) {
    IEcoComponentFactory* factory = GetIEcoComponentFactoryPtr_ABEAF60061DB4BD99069992F52B8C41D;
    IEcoUart1* pIUart = 0;
    IEcoUnknown* pIUnk = 0;
    void* output = pIBus;
    int16_t result;
    bool_t passed;

    result = factory->pVTbl->Alloc(factory, (IEcoUnknown*)pIBus, (IEcoUnknown*)pIBus,
        &IID_IEcoUnknown, &output);
    Check("Factory rejects aggregation", result == ERR_ECO_NOAGGREGATION && output == 0);
    if (result == 0 && output != 0) {
        ((IEcoUnknown*)output)->pVTbl->Release((IEcoUnknown*)output);
    }
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoUart1Lab, 0,
        &IID_IEcoUart1, (void**)&pIUart);
    Check("Open UART via Eco bus", result == 0 && pIUart != 0);

    passed = pIUart != 0 &&
        pIUart->pVTbl->QueryInterface(pIUart, &IID_IEcoUnknown, (void**)&pIUnk) == 0 && pIUnk != 0;
    Check("UART exposes IEcoUnknown", passed);
    if (pIUart != 0) {
        pIUart->pVTbl->Release(pIUart);
        pIUart = 0;
    }
    passed = pIUnk != 0 &&
        pIUnk->pVTbl->QueryInterface(pIUnk, &IID_IEcoUart1, (void**)&pIUart) == 0 && pIUart != 0;
    Check("IEcoUnknown retains the UART instance", passed);
    if (pIUnk != 0) {
        pIUnk->pVTbl->Release(pIUnk);
        pIUnk = 0;
    }
    Check("Configure retained UART at 115200 baud",
        pIUart != 0 && pIUart->pVTbl->Configure(pIUart, clockHz, 115200) == 0);

    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoUart1Lab, 0,
        &IID_IEcoUnknown, (void**)&pIUnk);
    Check("Two clients share one UART", result == 0 && pIUnk != 0 && (void*)pIUnk == (void*)pIUart);
    Check("Release one client leaves one reference", pIUnk != 0 && pIUnk->pVTbl->Release(pIUnk) == 1);
    Check("Release last client leaves zero references", pIUart != 0 && pIUart->pVTbl->Release(pIUart) == 0);
}

static void UartCases(IEcoUart1* pIUart, uint32_t clockHz) {
    void* other = pIUart;
    uint8_t value = 0x5a;
    int16_t result = ERR_ECO_POINTER;

    if (pIUart != 0) {
        result = pIUart->pVTbl->QueryInterface(pIUart, &IID_IEcoComponentFactory, &other);
    }
    Check("Unknown interface is rejected", result == ERR_ECO_NOINTERFACE && other == 0);
    if (result == 0 && other != 0) {
        ((IEcoUnknown*)other)->pVTbl->Release((IEcoUnknown*)other);
    }
    Check("Write before Configure is rejected",
        pIUart != 0 && pIUart->pVTbl->TryWrite(pIUart, 0) == ERR_ECO_FAIL);
    Check("Read before Configure is rejected",
        pIUart != 0 && pIUart->pVTbl->TryRead(pIUart, &value) == ERR_ECO_FAIL);
    Check("Zero baud rate is rejected",
        pIUart != 0 && pIUart->pVTbl->Configure(pIUart, clockHz, 0) == ERR_ECO_INVALIDARG);
    Check("Zero input clock is rejected",
        pIUart != 0 && pIUart->pVTbl->Configure(pIUart, 0, 115200) == ERR_ECO_INVALIDARG);
    Check("Configure reopened UART at 115200 baud",
        pIUart != 0 && pIUart->pVTbl->Configure(pIUart, clockHz, 115200) == 0);
    Check("Null receive buffer is rejected",
        pIUart != 0 && pIUart->pVTbl->TryRead(pIUart, 0) == ERR_ECO_POINTER);
}

/*
 *
 * <сводка>
 *   Функция EcoMain
 * </сводка>
 *
 * <описание>
 *   Функция EcoMain - точка входа
 * </описание>
 *
 */
int16_t EcoMain(IEcoUnknown* pIUnk) {
    int16_t result = -1;
    /* Указатель на интерфейс работы с системной интерфейсной шиной */
    IEcoInterfaceBus1* pIBus = 0;
    /* Указатель на интерфейс работы с памятью */
    IEcoMemoryManager1* pIMemMgr = 0;
    IEcoInterfaceBus1MemExt* pIMemExt = 0;
    /* Указатель на интерфейс для работы c буфером кадров видеоустройства */
    IEcoVFB1* pIVFB = 0;
    ECO_VFB_1_SCREEN_MODE xScreenMode = {0};
    IEcoIPCCMailbox1* pIMailbox = 0;
    IEcoUart1* pIUart = 0;
    uint32_t buffer[5] = { 0 };
    uint32_t clockHz = 0;
    uint8_t summaryRow;

    (void)pIUnk;
    /* Создание экземпляра интерфейсной шины */
    result = GetIEcoComponentFactoryPtr_00000000000000000000000042757331->pVTbl->Alloc(GetIEcoComponentFactoryPtr_00000000000000000000000042757331, 0, 0, &IID_IEcoInterfaceBus1, (void **)&pIBus);
    /* Проверка */
    if (result != 0 || pIBus == 0) {
        /* Освобождение в случае ошибки */
        goto Release;
    }

    /* Регистрация статического компонента для работы с памятью */
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoMemoryManager1, (IEcoUnknown*)GetIEcoComponentFactoryPtr_0000000000000000000000004D656D31);
    /* Проверка */
    if (result != 0) {
        /* Освобождение в случае ошибки */
        goto Release;
    }

    /* Регистрация статического компонента для работы с ящиком прошивки */
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoIPCCMailbox1, (IEcoUnknown*)GetIEcoComponentFactoryPtr_F10BC39A4F2143CF8A1E104650A2C302);
    if (result != 0) {
        goto Release;
    }

    /* Запрос расширения интерфейсной шины */
    result = pIBus->pVTbl->QueryInterface(pIBus, &IID_IEcoInterfaceBus1MemExt, (void**)&pIMemExt);
    if (result != 0 || pIMemExt == 0) {
        goto Release;
    }
    result = pIMemExt->pVTbl->set_Manager(pIMemExt, &CID_EcoMemoryManager1);
    if (result == 0) {
        result = pIMemExt->pVTbl->set_ExpandPool(pIMemExt, 1);
    }
    pIMemExt->pVTbl->Release(pIMemExt);
    if (result != 0) {
        goto Release;
    }

    /* Получение интерфейса управления памятью */
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoMemoryManager1, 0, &IID_IEcoMemoryManager1, (void**) &pIMemMgr);
    if (result != 0 || pIMemMgr == 0) {
        goto Release;
    }
    /* Выделение области памяти 512 КБ */
    result = pIMemMgr->pVTbl->Init(pIMemMgr, &__heap_start__, 0x080000);
    if (result != 0) {
        goto Release;
    }

    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoVFB1, (IEcoUnknown*)GetIEcoComponentFactoryPtr_939B1DCDB6404F7D9C072291AF252188);
    if (result != 0) {
        goto Release;
    }
    /* Получение интерфейса для работы с видео сервисами VBF */
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoVFB1, 0, &IID_IEcoVFB1, (void**) &pIVFB);
    /* Проверка */
    if (result != 0 || pIVFB == 0) {
        /* Освобождение в случае ошибки */
        goto Release;
    }

    /* Получение информации о текущем режиме экрана */
    result = pIVFB->pVTbl->get_Mode(pIVFB, &xScreenMode);
    if (result == 0) {
        result = pIVFB->pVTbl->Create(pIVFB, 0, 0, xScreenMode.Width, xScreenMode.Height);
    }
    if (result == 0) {
        result = pIVFB->pVTbl->QueryInterface(pIVFB, &IID_IEcoVBIOS1Video, (void**) &g_pIVideo);
    }
    if (result != 0 || g_pIVideo == 0) {
        goto Release;
    }
    WriteText(0, 0, CHARACTER_ATTRIBUTE_FORE_COLOR_LIGHT_GREEN, "Eco OS | Lab 4 | Raspberry Pi 3B | UART0 PL011");

    /* Получение частоты UART через почтовый ящик прошивки */
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoIPCCMailbox1, 0, &IID_IEcoIPCCMailbox1, (void**) &pIMailbox);
    if (result == 0 && pIMailbox != 0) {
        result = pIMailbox->pVTbl->ProcessingByArgs(pIMailbox, ECO_MB_CHANNEL_PROPERTY_ARM,
            &buffer[0], 5, ECO_MB_CHANNEL_PROPERTY_GET_CLOCK_RATE, 8u, 4u, CLK_UART_ID, 0u);
        pIMailbox->pVTbl->Release(pIMailbox);
        if (result == 0 && buffer[2] == 0x80000008u && buffer[3] == CLK_UART_ID) {
            clockHz = buffer[4];
        }
    }
    Check("Read UART clock from firmware", clockHz != 0);

    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoUart1Lab,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_ABEAF60061DB4BD99069992F52B8C41D);
    Check("Register UART component on Eco bus", result == 0);
    UartLifetime(pIBus, clockHz);
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoUart1Lab, 0, &IID_IEcoUart1, (void**) &pIUart);
    Check("Reopen UART after last Release", result == 0 && pIUart != 0);
    UartCases(pIUart, clockHz);

    summaryRow = (uint8_t)(3 + g_iPassed + g_iFailed);
    WriteCount(0, summaryRow, "Total: ", g_iPassed + g_iFailed);
    WriteCount(14, summaryRow, "Passed: ", g_iPassed);
    WriteCount(29, summaryRow, "Failed: ", g_iFailed);
    if (g_iFailed == 0) {
        WriteText(0, summaryRow + 2, CHARACTER_ATTRIBUTE_FORE_COLOR_WHITTE,
            "UART ready - type in the serial terminal (115200, 8N1).");
        Echo(pIUart);
    }

Release:
    if (g_pIVideo != 0) {
        g_pIVideo->pVTbl->Release(g_pIVideo);
    }
    if (pIVFB != 0) {
        pIVFB->pVTbl->Release(pIVFB);
    }
    if (pIUart != 0) {
        pIUart->pVTbl->Release(pIUart);
    }
    if (pIMemMgr != 0) {
        pIMemMgr->pVTbl->Release(pIMemMgr);
    }
    if (pIBus != 0) {
        pIBus->pVTbl->Release(pIBus);
    }
    /* The bare-metal entry has no caller to return to. */
    for (;;) {}
}
