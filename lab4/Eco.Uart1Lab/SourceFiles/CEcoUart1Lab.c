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
 *   Функция QueryInterface для интерфейса IEcoUart1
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

    /* Проверка и получение запрошенного интерфейса */
    if ( IsEqualUGUID(riid, &IID_IEcoUart1) ) {
        *ppv = &pCMe->m_pVTblIUart;
        pCMe->m_pVTblIUart->AddRef((IEcoUart1Ptr_t)pCMe);
    }
    else if ( IsEqualUGUID(riid, &IID_IEcoUnknown) ) {
        *ppv = &pCMe->m_pVTblIUart;
        pCMe->m_pVTblIUart->AddRef((IEcoUart1Ptr_t)pCMe);
    }
    else {
        *ppv = 0;
        return ERR_ECO_NOINTERFACE;
    }
    return ERR_ECO_SUCCESS;
}

/*
 *
 * <сводка>
 *   Функция AddRef
 * </сводка>
 *
 * <описание>
 *   Функция AddRef для интерфейса IEcoUart1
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
 *   Функция Release для интерфейса IEcoUart1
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

static int16_t ECOCALLMETHOD CEcoUart1Lab_52B8C41D_Configure(IEcoUart1Ptr_t me, uint32_t clockHz, uint32_t baud) {
    CEcoUart1Lab_52B8C41D* pCMe = (CEcoUart1Lab_52B8C41D*)me;
    int16_t result;

    if (pCMe == 0) {
        return ERR_ECO_POINTER;
    }
    result = Pl011Configure(RASPI3_UART0, clockHz, baud);
    if (result == ERR_ECO_SUCCESS) {
        pCMe->m_ready = 1;
    }
    return result;
}

static int16_t ECOCALLMETHOD CEcoUart1Lab_52B8C41D_TryWrite(IEcoUart1Ptr_t me, uint8_t value) {
    CEcoUart1Lab_52B8C41D* pCMe = (CEcoUart1Lab_52B8C41D*)me;
    if (pCMe == 0) {
        return ERR_ECO_POINTER;
    }
    if (!pCMe->m_ready) {
        return ERR_ECO_FAIL;
    }
    return Pl011TryWrite(RASPI3_UART0, value);
}

static int16_t ECOCALLMETHOD CEcoUart1Lab_52B8C41D_TryRead(IEcoUart1Ptr_t me, uint8_t* value) {
    CEcoUart1Lab_52B8C41D* pCMe = (CEcoUart1Lab_52B8C41D*)me;
    if (pCMe == 0 || value == 0) {
        return ERR_ECO_POINTER;
    }
    if (!pCMe->m_ready) {
        return ERR_ECO_FAIL;
    }
    return Pl011TryRead(RASPI3_UART0, value);
}

int16_t ECOCALLMETHOD initCEcoUart1Lab_52B8C41D(void* me, void* pIUnkSystem) {
    if (me == 0 || pIUnkSystem == 0) {
        return ERR_ECO_POINTER;
    }
    return ERR_ECO_SUCCESS;
}

/* Create Virtual Table IEcoUart1 */
IEcoUart1VTbl g_xF4B28F64767E4FD485B89CB738931F64VTbl_52B8C41D = {
    CEcoUart1Lab_52B8C41D_QueryInterface,
    CEcoUart1Lab_52B8C41D_AddRef,
    CEcoUart1Lab_52B8C41D_Release,
    CEcoUart1Lab_52B8C41D_Configure,
    CEcoUart1Lab_52B8C41D_TryWrite,
    CEcoUart1Lab_52B8C41D_TryRead
};


/* BCM2837 has a single UART0. The teaching MemoryManager1Lab uses the
 * same static instance pattern. The factory grants a reference per client. */
static CEcoUart1Lab_52B8C41D g_xCEcoUart1Lab_52B8C41D = {
    &g_xF4B28F64767E4FD485B89CB738931F64VTbl_52B8C41D, 0, 0
};

int16_t ECOCALLMETHOD createCEcoUart1Lab_52B8C41D(void* pIUnkSystem, void* pIUnkOuter, void** ppIUart) {
    IEcoUart1* pIUart = (IEcoUart1*)&g_xCEcoUart1Lab_52B8C41D;

    if (ppIUart == 0) {
        return ERR_ECO_POINTER;
    }
    *ppIUart = 0;
    if (pIUnkSystem == 0) {
        return ERR_ECO_POINTER;
    }
    if (pIUnkOuter != 0) {
        return ERR_ECO_NOAGGREGATION;
    }
    pIUart->pVTbl->AddRef(pIUart);
    *ppIUart = pIUart;
    return ERR_ECO_SUCCESS;
}
