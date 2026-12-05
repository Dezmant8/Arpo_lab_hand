/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   CEcoUart1Lab_52B8C41D
 * </сводка>
 *
 * <описание>
 *   Данный исходный код описывает реализацию интерфейсов CEcoUart1Lab_52B8C41D
 * </описание>
 *
 * <автор>
 *   Copyright (c) 2018 Vladimir Bashev. All rights reserved.
 * </автор>
 *
 */

#include "CEcoUart1Lab.h"
#include "Pl011.h"

/*
 *
 * <сводка>
 *   Функция QueryInterface
 * </сводка>
 *
 * <описание>
 *   Функция QueryInterface для интерфейса IEcoUart1Lab
 * </описание>
 *
 */
static int16_t ECOCALLMETHOD CEcoUart1Lab_52B8C41D_QueryInterface(/* in */ IEcoUart1Ptr_t me, /* in */ const UGUID* riid, /* out */ voidptr_t* ppv) {
    CEcoUart1Lab_52B8C41D* pCMe = (CEcoUart1Lab_52B8C41D*)me;

    /* Проверка указателей */
    if (ppv != 0) {
        *ppv = 0;
    }
    if (me == 0 || riid == 0 || ppv == 0) {
        return ERR_ECO_POINTER;
    }

    if (!IsEqualUGUID(riid, &IID_IEcoUart1) && !IsEqualUGUID(riid, &IID_IEcoUnknown)) {
        return ERR_ECO_NOINTERFACE;
    }
    *ppv = &pCMe->m_pVTblIUart;
    pCMe->m_pVTblIUart->AddRef(me);
    return ERR_ECO_SUCCESS;
}

/*
 *
 * <сводка>
 *   Функция AddRef
 * </сводка>
 *
 * <описание>
 *   Функция AddRef для интерфейса IEcoUart1Lab
 * </описание>
 *
 */
static uint32_t ECOCALLMETHOD CEcoUart1Lab_52B8C41D_AddRef(/* in */ IEcoUart1Ptr_t me) {
    CEcoUart1Lab_52B8C41D* pCMe = (CEcoUart1Lab_52B8C41D*)me;

    /* Проверка указателя */
    if (me == 0 ) {
        return -1; /* ERR_ECO_POINTER */
    }

    return atomicincrement_int32_t(&pCMe->m_cRef);
}

/*
 *
 * <сводка>
 *   Функция Release
 * </сводка>
 *
 * <описание>
 *   Функция Release для интерфейса IEcoUart1Lab
 * </описание>
 *
 */
static uint32_t ECOCALLMETHOD CEcoUart1Lab_52B8C41D_Release(/* in */ IEcoUart1Ptr_t me) {
    CEcoUart1Lab_52B8C41D* pCMe = (CEcoUart1Lab_52B8C41D*)me;

    uint32_t remaining;

    /* Проверка указателя */
    if (me == 0 ) {
        return -1; /* ERR_ECO_POINTER */
    }

    /* Уменьшение счетчика ссылок на компонент */
    remaining = atomicdecrement_int32_t(&pCMe->m_cRef);

    /* В случае обнуления счетчика, следующему клиенту нужно заново настроить UART */
    if (remaining == 0) {
        pCMe->m_ready = 0;
        return 0;
    }
    return remaining;
}

static int16_t ECOCALLMETHOD UartConfigure(IEcoUart1Ptr_t me, uint32_t clockHz, uint32_t baud) {
    CEcoUart1Lab_52B8C41D* self = (CEcoUart1Lab_52B8C41D*)me;
    int16_t status;

    if (self == 0) {
        return ERR_ECO_POINTER;
    }
    status = Pl011Configure(RASPI3_UART0, clockHz, baud);
    if (status == ERR_ECO_SUCCESS) {
        self->m_ready = 1;
    }
    return status;
}

static int16_t ECOCALLMETHOD UartTryWrite(IEcoUart1Ptr_t me, uint8_t value) {
    CEcoUart1Lab_52B8C41D* self = (CEcoUart1Lab_52B8C41D*)me;
    if (self == 0) {
        return ERR_ECO_POINTER;
    }
    if (!self->m_ready) {
        return ERR_ECO_FAIL;
    }
    return Pl011TryWrite(RASPI3_UART0, value);
}

static int16_t ECOCALLMETHOD UartTryRead(IEcoUart1Ptr_t me, uint8_t* value) {
    CEcoUart1Lab_52B8C41D* self = (CEcoUart1Lab_52B8C41D*)me;
    if (self == 0 || value == 0) {
        return ERR_ECO_POINTER;
    }
    if (!self->m_ready) {
        return ERR_ECO_FAIL;
    }
    return Pl011TryRead(RASPI3_UART0, value);
}

int16_t ECOCALLMETHOD initCEcoUart1Lab_52B8C41D(void* me, void* system) {
    if (me == 0 || system == 0) {
        return ERR_ECO_POINTER;
    }
    return ERR_ECO_SUCCESS;
}

/* Create Virtual Table IEcoUart1Lab */
IEcoUart1VTbl g_xF4B28F64767E4FD485B89CB738931F64VTbl_52B8C41D = {
    CEcoUart1Lab_52B8C41D_QueryInterface,
    CEcoUart1Lab_52B8C41D_AddRef,
    CEcoUart1Lab_52B8C41D_Release,
    UartConfigure,
    UartTryWrite,
    UartTryRead
};


/* BCM2837 has a single UART0. The teaching MemoryManager1Lab uses the
 * same static instance pattern. The factory grants a reference per client. */
static CEcoUart1Lab_52B8C41D uart0 = {
    &g_xF4B28F64767E4FD485B89CB738931F64VTbl_52B8C41D, 0, 0
};

int16_t ECOCALLMETHOD createCEcoUart1Lab_52B8C41D(void* system, void* outer, void** result) {
    IEcoUart1* uart = (IEcoUart1*)&uart0;

    if (result == 0) {
        return ERR_ECO_POINTER;
    }
    *result = 0;
    if (system == 0) {
        return ERR_ECO_POINTER;
    }
    if (outer != 0) {
        return ERR_ECO_NOAGGREGATION;
    }
    uart->pVTbl->AddRef(uart);
    *result = uart;
    return ERR_ECO_SUCCESS;
}
