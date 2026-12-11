/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   CEcoUart1LabFactory
 * </сводка>
 *
 * <описание>
 *   Данный заголовок описывает реализацию фабрики для компонента
 * </описание>
 *
 * <автор>
 *   Copyright (c) 2018 Vladimir Bashev. All rights reserved.
 * </автор>
 *
 */

#include "CEcoUart1Lab.h"
#include "CEcoUart1LabFactory.h"

/*
 *
 * <сводка>
 *   Функция QueryInterface
 * </сводка>
 *
 * <описание>
 *   Функция возвращает указатель на интерфейс
 * </описание>
 *
 */
static int16_t ECOCALLMETHOD CEcoUart1Lab_52B8C41DFactory_QueryInterface(IEcoComponentFactory* me, const UGUID* riid, void** ppv) {
    if (ppv == 0) {
        return ERR_ECO_POINTER;
    }
    *ppv = 0;
    if (me == 0 || riid == 0) {
        return ERR_ECO_POINTER;
    }
    if ( IsEqualUGUID(riid, &IID_IEcoUnknown) || IsEqualUGUID(riid, &IID_IEcoComponentFactory) ) {
        *ppv = me;
    }
    else {
        *ppv = 0;
        return ERR_ECO_NOINTERFACE;
    }
    ((IEcoUnknown*)(*ppv))->pVTbl->AddRef((IEcoUnknown*)*ppv);

    return ERR_ECO_SUCCESS;
}

/*
 *
 * <сводка>
 *   Функция AddRef
 * </сводка>
 *
 * <описание>
 *   Функция увеличивает количество ссылок на интерфейс
 * </описание>
 *
 */
static uint32_t ECOCALLMETHOD CEcoUart1Lab_52B8C41DFactory_AddRef(/* in */ IEcoComponentFactory* me) {
    CEcoUart1Lab_52B8C41DFactory* pCMe = (CEcoUart1Lab_52B8C41DFactory*)me;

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
 *   Функция уменьшает количество ссылок на интерфейс
 * </описание>
 *
 */
static uint32_t ECOCALLMETHOD CEcoUart1Lab_52B8C41DFactory_Release(/* in */ IEcoComponentFactory* me) {
    CEcoUart1Lab_52B8C41DFactory* pCMe = (CEcoUart1Lab_52B8C41DFactory*)me;

    if (me == 0 ) {
        return -1; /* ERR_ECO_POINTER */
    }

    return atomicdecrement_int32_t(&pCMe->m_cRef);
}

/*
 *
 * <сводка>
 *   Функция Init
 * </сводка>
 *
 * <описание>
 *   Функция инициализирует компонент с параметрами
 * </описание>
 *
 */
static int16_t ECOCALLMETHOD CEcoUart1Lab_52B8C41DFactory_Init(/* in */ struct IEcoComponentFactory* me, /* in */ struct IEcoUnknown *pIUnkSystem, /* in */ void* pv) {
    CEcoUart1Lab_52B8C41DFactory* pCMe = (CEcoUart1Lab_52B8C41DFactory*)me;
    int16_t result = ERR_ECO_POINTER;

    if (me == 0 ) {
        return result;
    }

    /* Инициализация компонента */
    result = pCMe->m_pInitInstance(pv, pIUnkSystem);

    return result;
}

/*
 *
 * <сводка>
 *   Функция Alloc
 * </сводка>
 *
 * <описание>
 *   Функция создает компонент
 * </описание>
 *
 */
static int16_t ECOCALLMETHOD CEcoUart1Lab_52B8C41DFactory_Alloc(/* in */ struct IEcoComponentFactory* me, /* in */ struct IEcoUnknown *pISystem, /* in */ struct IEcoUnknown *pIUnknownOuter, /* in */ const UGUID* riid, /* out */ void** ppv) {
    CEcoUart1Lab_52B8C41DFactory* pCMe = (CEcoUart1Lab_52B8C41DFactory*)me;
    IEcoUnknown* pIUnk = 0;
    int16_t result = ERR_ECO_POINTER;

    if (ppv == 0) {
        return ERR_ECO_POINTER;
    }
    *ppv = 0;
    if (me == 0 || riid == 0 || pISystem == 0) {
        return ERR_ECO_POINTER;
    }
    if (pIUnknownOuter != 0) {
        /* не поддерживает агрегирование */
        return ERR_ECO_NOAGGREGATION;
    }

    /* Создание компонента */
    result = pCMe->m_pInstance(pISystem, pIUnknownOuter, (void**)&pIUnk);
    if ( result != 0 || pIUnk == 0) {
        return result;
    }

    /* Инициализация компонента */
    result = me->pVTbl->Init(me, pISystem, pIUnk);

    /* Получение указателя на интерфейс */
    if (result == 0) {
        result = pIUnk->pVTbl->QueryInterface(pIUnk, riid, ppv);
    }

    /* Уменьшение ссылки запрошенной Фабрикой компонентов */
    pIUnk->pVTbl->Release(pIUnk);

    return result;
}

/*
 *
 * <сводка>
 *   Функция get_Name
 * </сводка>
 *
 * <описание>
 *   Функция возвращает наименование компонента
 * </описание>
 *
 */
static char_t* ECOCALLMETHOD CEcoUart1Lab_52B8C41DFactory_get_Name(/* in */ struct IEcoComponentFactory* me) {
    CEcoUart1Lab_52B8C41DFactory* pCMe = (CEcoUart1Lab_52B8C41DFactory*)me;

    if (me == 0 ) {
        return 0; /* ERR_ECO_POINTER */
    }

    return pCMe->m_Name;
}

/*
 *
 * <сводка>
 *   Функция get_Version
 * </сводка>
 *
 * <описание>
 *   Функция возвращает версию компонента
 * </описание>
 *
 */
static char_t* ECOCALLMETHOD CEcoUart1Lab_52B8C41DFactory_get_Version(/* in */ struct IEcoComponentFactory* me) {
    CEcoUart1Lab_52B8C41DFactory* pCMe = (CEcoUart1Lab_52B8C41DFactory*)me;

    if (me == 0 ) {
        return 0; /* ERR_ECO_POINTER */
    }

    return pCMe->m_Version;
}

/*
 *
 * <сводка>
 *   Функция get_Manufacturer
 * </сводка>
 *
 * <описание>
 *   Функция возвращает наименование производителя компонента
 * </описание>
 *
 */
static char_t* ECOCALLMETHOD CEcoUart1Lab_52B8C41DFactory_get_Manufacturer(/* in */ struct IEcoComponentFactory* me) {
    CEcoUart1Lab_52B8C41DFactory* pCMe = (CEcoUart1Lab_52B8C41DFactory*)me;

    if (me == 0 ) {
        return 0; /* ERR_ECO_POINTER */
    }

    return pCMe->m_Manufacturer;
}

/* Create Virtual Table */
IEcoComponentFactoryVTbl g_xABEAF60061DB4BD99069992F52B8C41DFactoryVTbl = {
    CEcoUart1Lab_52B8C41DFactory_QueryInterface,
    CEcoUart1Lab_52B8C41DFactory_AddRef,
    CEcoUart1Lab_52B8C41DFactory_Release,
    CEcoUart1Lab_52B8C41DFactory_Alloc,
    CEcoUart1Lab_52B8C41DFactory_Init,
    CEcoUart1Lab_52B8C41DFactory_get_Name,
    CEcoUart1Lab_52B8C41DFactory_get_Version,
    CEcoUart1Lab_52B8C41DFactory_get_Manufacturer
};

/*
 *
 * <сводка>
 *   Функция Create
 * </сводка>
 *
 * <описание>
 *   Функция
 * </описание>
 *
 */
CEcoUart1Lab_52B8C41DFactory g_xABEAF60061DB4BD99069992F52B8C41DFactory = {
    &g_xABEAF60061DB4BD99069992F52B8C41DFactoryVTbl,
    0,
    (CreateInstance)createCEcoUart1Lab_52B8C41D,
    (InitInstance)initCEcoUart1Lab_52B8C41D,
    "EcoUart1Lab\0",
    "1.0.0.0\0",
    "CompanyName\0"
};

#ifdef ECO_DLL
ECO_EXPORT IEcoComponentFactory* ECOCALLMETHOD GetIEcoComponentFactoryPtr() {
    return (IEcoComponentFactory*)&g_xABEAF60061DB4BD99069992F52B8C41DFactory;
}
#elif ECO_LIB
IEcoComponentFactory* GetIEcoComponentFactoryPtr_ABEAF60061DB4BD99069992F52B8C41D = (IEcoComponentFactory*)&g_xABEAF60061DB4BD99069992F52B8C41DFactory;
#endif
