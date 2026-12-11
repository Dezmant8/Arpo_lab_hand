#include "CEcoLab1.h"

#include "IdEcoCalculatorA.h"
#include "IdEcoCalculatorB.h"
#include "IdEcoCalculatorD.h"
#include "IdEcoCalculatorE.h"

#define INSTANCE(me, field) ((CEcoLab1_1F6192CF*)((char*)(me) - offsetof(CEcoLab1_1F6192CF, field)))

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CF_QueryInterface(IEcoSortAndSearchPtr_t me, const UGUID* riid, void** ppv) {
    CEcoLab1_1F6192CF* pCMe = (CEcoLab1_1F6192CF*)me;

    if (ppv != 0) *ppv = 0;
    if (me == 0 || riid == 0 || ppv == 0) {
        return ERR_ECO_POINTER;
    }

    return pCMe->m_pIUnkOuter->pVTbl->QueryInterface(pCMe->m_pIUnkOuter, riid, ppv);
}

static uint32_t ECOCALLMETHOD CEcoLab1_1F6192CF_AddRef(IEcoSortAndSearchPtr_t me) {
    CEcoLab1_1F6192CF* pCMe = (CEcoLab1_1F6192CF*)me;

    if (me == 0) {
        return 0;
    }

    return pCMe->m_pIUnkOuter->pVTbl->AddRef(pCMe->m_pIUnkOuter);
}

static uint32_t ECOCALLMETHOD CEcoLab1_1F6192CF_Release(IEcoSortAndSearchPtr_t me) {
    CEcoLab1_1F6192CF* pCMe = (CEcoLab1_1F6192CF*)me;

    if (me == 0) {
        return 0;
    }

    return pCMe->m_pIUnkOuter->pVTbl->Release(pCMe->m_pIUnkOuter);
}

static void ECOCALLMETHOD CEcoLab1_1F6192CF_Sort(IEcoSortAndSearchPtr_t me, void* base,
    size_t count, size_t width, EcoCompare compare)
{
    CEcoLab1_1F6192CF* pCMe = (CEcoLab1_1F6192CF*)me;
    if (me == 0) return;
    me->pVTbl->AddRef(me);
    sort_state_run(&pCMe->state, pCMe->m_pIMem, base, count, width, compare);
    me->pVTbl->Release(me);
}

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CF_SetExecutor(IEcoSortAndSearchPtr_t me,
    uint32_t lanes, EcoSortExecute execute, void* context)
{
    CEcoLab1_1F6192CF* pCMe = (CEcoLab1_1F6192CF*)me;

    if (me == 0) {
        return ERR_ECO_POINTER;
    }
    return sort_state_set_executor(&pCMe->state, lanes, execute, context);
}

static IEcoSortAndSearchVTbl g_x1CB139B4B8384908BFB9F4289CFACDE1VTbl_1F6192CF = {
    CEcoLab1_1F6192CF_QueryInterface,
    CEcoLab1_1F6192CF_AddRef,
    CEcoLab1_1F6192CF_Release,
    CEcoLab1_1F6192CF_Sort,
    CEcoLab1_1F6192CF_SetExecutor
};

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CF_IEcoCalculatorX_QueryInterface(IEcoCalculatorXPtr_t me, const UGUID* riid, void** ppv) {
    CEcoLab1_1F6192CF* pCMe;

    if (ppv != 0) *ppv = 0;
    if (me == 0 || riid == 0 || ppv == 0) {
        return ERR_ECO_POINTER;
    }

    pCMe = INSTANCE(me, m_pVTblIX);
    return pCMe->m_pIUnkOuter->pVTbl->QueryInterface(pCMe->m_pIUnkOuter, riid, ppv);
}

static uint32_t ECOCALLMETHOD CEcoLab1_1F6192CF_IEcoCalculatorX_AddRef(IEcoCalculatorXPtr_t me) {
    CEcoLab1_1F6192CF* pCMe;

    if (me == 0) {
        return 0;
    }

    pCMe = INSTANCE(me, m_pVTblIX);
    return pCMe->m_pIUnkOuter->pVTbl->AddRef(pCMe->m_pIUnkOuter);
}

static uint32_t ECOCALLMETHOD CEcoLab1_1F6192CF_IEcoCalculatorX_Release(IEcoCalculatorXPtr_t me) {
    CEcoLab1_1F6192CF* pCMe;

    if (me == 0) {
        return 0;
    }

    pCMe = INSTANCE(me, m_pVTblIX);
    return pCMe->m_pIUnkOuter->pVTbl->Release(pCMe->m_pIUnkOuter);
}

static int32_t ECOCALLMETHOD CEcoLab1_1F6192CF_Addition(IEcoCalculatorXPtr_t me,
    int16_t a, int16_t b)
{
    CEcoLab1_1F6192CF* pCMe;

    if (me == 0) {
        return 0;
    }
    pCMe = INSTANCE(me, m_pVTblIX);
    return pCMe->m_pIX->pVTbl->Addition(pCMe->m_pIX, a, b);
}

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CF_Subtraction(IEcoCalculatorXPtr_t me,
    int16_t a, int16_t b)
{
    CEcoLab1_1F6192CF* pCMe;

    if (me == 0) {
        return 0;
    }
    pCMe = INSTANCE(me, m_pVTblIX);
    return pCMe->m_pIX->pVTbl->Subtraction(pCMe->m_pIX, a, b);
}

static IEcoCalculatorXVTbl g_x9322111622484742AE0682819447843DVTbl_1F6192CF = {
    CEcoLab1_1F6192CF_IEcoCalculatorX_QueryInterface,
    CEcoLab1_1F6192CF_IEcoCalculatorX_AddRef,
    CEcoLab1_1F6192CF_IEcoCalculatorX_Release,
    CEcoLab1_1F6192CF_Addition,
    CEcoLab1_1F6192CF_Subtraction
};

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CF_IEcoCalculatorY_QueryInterface(IEcoCalculatorYPtr_t me, const UGUID* riid, void** ppv) {
    CEcoLab1_1F6192CF* pCMe;

    if (ppv != 0) *ppv = 0;
    if (me == 0 || riid == 0 || ppv == 0) {
        return ERR_ECO_POINTER;
    }

    pCMe = INSTANCE(me, m_pVTblIY);
    return pCMe->m_pIUnkOuter->pVTbl->QueryInterface(pCMe->m_pIUnkOuter, riid, ppv);
}

static uint32_t ECOCALLMETHOD CEcoLab1_1F6192CF_IEcoCalculatorY_AddRef(IEcoCalculatorYPtr_t me) {
    CEcoLab1_1F6192CF* pCMe;

    if (me == 0) {
        return 0;
    }

    pCMe = INSTANCE(me, m_pVTblIY);
    return pCMe->m_pIUnkOuter->pVTbl->AddRef(pCMe->m_pIUnkOuter);
}

static uint32_t ECOCALLMETHOD CEcoLab1_1F6192CF_IEcoCalculatorY_Release(IEcoCalculatorYPtr_t me) {
    CEcoLab1_1F6192CF* pCMe;

    if (me == 0) {
        return 0;
    }

    pCMe = INSTANCE(me, m_pVTblIY);
    return pCMe->m_pIUnkOuter->pVTbl->Release(pCMe->m_pIUnkOuter);
}

static int32_t ECOCALLMETHOD CEcoLab1_1F6192CF_Multiplication(IEcoCalculatorYPtr_t me,
    int16_t a, int16_t b)
{
    CEcoLab1_1F6192CF* pCMe;

    if (me == 0) {
        return 0;
    }
    pCMe = INSTANCE(me, m_pVTblIY);
    return pCMe->m_pIY->pVTbl->Multiplication(pCMe->m_pIY, a, b);
}

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CF_Division(IEcoCalculatorYPtr_t me,
    int16_t a, int16_t b)
{
    CEcoLab1_1F6192CF* pCMe;

    if (me == 0) {
        return 0;
    }
    pCMe = INSTANCE(me, m_pVTblIY);
    return pCMe->m_pIY->pVTbl->Division(pCMe->m_pIY, a, b);
}

static IEcoCalculatorYVTbl g_xBD6414C29096423EA90C04D77AFD1CADVTbl_1F6192CF = {
    CEcoLab1_1F6192CF_IEcoCalculatorY_QueryInterface,
    CEcoLab1_1F6192CF_IEcoCalculatorY_AddRef,
    CEcoLab1_1F6192CF_IEcoCalculatorY_Release,
    CEcoLab1_1F6192CF_Multiplication,
    CEcoLab1_1F6192CF_Division
};

static uint32_t ECOCALLMETHOD CEcoLab1_1F6192CF_NondelegatingAddRef(IEcoUnknown* me)
{
    CEcoLab1_1F6192CF* pCMe;
    if (me == 0) return 0;
    pCMe = INSTANCE(me, m_pVTblINondelegatingUnk);
    return pCMe->m_cRef ? ++pCMe->m_cRef : 0;
}

static uint32_t ECOCALLMETHOD CEcoLab1_1F6192CF_NondelegatingRelease(IEcoUnknown* me)
{
    CEcoLab1_1F6192CF* pCMe;
    uint32_t remaining;
    if (me == 0) return 0;
    pCMe = INSTANCE(me, m_pVTblINondelegatingUnk);
    if (pCMe->m_cRef == 0) return 0;
    remaining = --pCMe->m_cRef;
    if (remaining == 0) pCMe->Delete(pCMe);
    return remaining;
}

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CF_NondelegatingQueryInterface(IEcoUnknown* me, const UGUID* riid, void** ppv)
{
    CEcoLab1_1F6192CF* pCMe;

    if (ppv == 0) return ERR_ECO_POINTER;
    *ppv = 0;
    if (me == 0 || riid == 0) return ERR_ECO_POINTER;
    pCMe = INSTANCE(me, m_pVTblINondelegatingUnk);
    if (pCMe->m_cRef == 0) return ERR_ECO_FAIL;
    if (IsEqualUGUID(riid, &IID_IEcoUnknown)) {
        *ppv = me;
        CEcoLab1_1F6192CF_NondelegatingAddRef(me);
        return ERR_ECO_SUCCESS;
    }
    if (IsEqualUGUID(riid, &IID_IEcoSortAndSearch)) *ppv = (IEcoSortAndSearch*)&pCMe->m_pVTblIEcoSortAndSearch;
    else if (IsEqualUGUID(riid, &IID_IEcoCalculatorX) && pCMe->m_pIUnkInner != 0)
        return pCMe->m_pIUnkInner->pVTbl->QueryInterface(pCMe->m_pIUnkInner, riid, ppv);
    else if (IsEqualUGUID(riid, &IID_IEcoCalculatorX) && pCMe->m_pIX != 0)
        *ppv = (IEcoCalculatorX*)&pCMe->m_pVTblIX;
    else if (IsEqualUGUID(riid, &IID_IEcoCalculatorY) && pCMe->m_pIY != 0)
        *ppv = (IEcoCalculatorY*)&pCMe->m_pVTblIY;
    else return ERR_ECO_NOINTERFACE;
    pCMe->m_pIUnkOuter->pVTbl->AddRef(pCMe->m_pIUnkOuter);
    return ERR_ECO_SUCCESS;
}

static IEcoUnknownVTbl g_x000000000000000000000000000000AAVTblUnk_1F6192CF = {
    CEcoLab1_1F6192CF_NondelegatingQueryInterface,
    CEcoLab1_1F6192CF_NondelegatingAddRef,
    CEcoLab1_1F6192CF_NondelegatingRelease
};

static int16_t ECOCALLMETHOD createCEcoLab1_1F6192CF(CEcoLab1_1F6192CFPtr_t pCMe, IEcoUnknownPtr_t pIUnkSystem, IEcoUnknownPtr_t pIUnkOuter)
{
    if (pCMe == 0 || pIUnkSystem == 0) return ERR_ECO_POINTER;
    pCMe->m_pIUnkOuter = pIUnkOuter != 0 ? pIUnkOuter : (IEcoUnknown*)&pCMe->m_pVTblINondelegatingUnk;
    return ERR_ECO_SUCCESS;
}

static int16_t initCalculators(CEcoLab1_1F6192CF* pCMe, IEcoInterfaceBus1* pIBus)
{
    int16_t result;

    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoCalculatorB, pCMe->m_pIUnkOuter,
        &IID_IEcoUnknown, (void**)&pCMe->m_pIUnkInner);
    if (result == ERR_ECO_COMPONENT_NOTFOUND) {
        result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoCalculatorA, 0,
            &IID_IEcoCalculatorX, (void**)&pCMe->m_pIX);
    }
    if (result != ERR_ECO_SUCCESS) {
        return result;
    }

    if (pCMe->m_pIUnkInner == 0 && pCMe->m_pIX == 0) return ERR_ECO_FAIL;

    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoCalculatorD, 0,
        &IID_IEcoCalculatorY, (void**)&pCMe->m_pIY);
    if (result == ERR_ECO_COMPONENT_NOTFOUND) {
        result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoCalculatorE, 0,
            &IID_IEcoCalculatorY, (void**)&pCMe->m_pIY);
    }
    if (result == ERR_ECO_COMPONENT_NOTFOUND) {
        if (pCMe->m_pIX != 0) {
            result = pCMe->m_pIX->pVTbl->QueryInterface(pCMe->m_pIX,
                &IID_IEcoCalculatorY, (void**)&pCMe->m_pIY);
        }
        else {
            result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoCalculatorA, 0,
                &IID_IEcoCalculatorY, (void**)&pCMe->m_pIY);
        }
    }
    if (result == ERR_ECO_SUCCESS && pCMe->m_pIY == 0) return ERR_ECO_FAIL;
    return result;
}

static int16_t ECOCALLMETHOD initCEcoLab1_1F6192CF(CEcoLab1_1F6192CFPtr_t pCMe, IEcoUnknownPtr_t pIUnkSystem)
{
    IEcoInterfaceBus1* pIBus = 0;
    int16_t result;

    if (pCMe == 0 || pIUnkSystem == 0) return ERR_ECO_POINTER;
    result = pIUnkSystem->pVTbl->QueryInterface(pIUnkSystem, &IID_IEcoInterfaceBus1, (void**)&pIBus);
    if (result != 0) return result;
    if (pIBus == 0) return ERR_ECO_NOBUS;
    sort_state_initialize(&pCMe->state);
    result = initCalculators(pCMe, pIBus);
    pIBus->pVTbl->Release(pIBus);
    return result;
}

static void ECOCALLMETHOD deleteCEcoLab1_1F6192CF(CEcoLab1_1F6192CFPtr_t pCMe)
{
    IEcoMemoryAllocator1* pIMem = pCMe->m_pIMem;
    IEcoSystem1* pISys = pCMe->m_pISys;
    if (pCMe->m_pIY != 0) pCMe->m_pIY->pVTbl->Release(pCMe->m_pIY);
    if (pCMe->m_pIX != 0) pCMe->m_pIX->pVTbl->Release(pCMe->m_pIX);
    if (pCMe->m_pIUnkInner != 0) pCMe->m_pIUnkInner->pVTbl->Release(pCMe->m_pIUnkInner);
    pIMem->pVTbl->Free(pIMem, pCMe);
    pISys->pVTbl->Release(pISys);
    pIMem->pVTbl->Release(pIMem);
}

/* Eco Wizard factory copies this prototype for each new instance. */
const CEcoLab1_1F6192CF g_xCEcoLab1_1F6192CF = {
    &g_x1CB139B4B8384908BFB9F4289CFACDE1VTbl_1F6192CF,
    &g_x000000000000000000000000000000AAVTblUnk_1F6192CF,
    &g_x9322111622484742AE0682819447843DVTbl_1F6192CF,
    &g_xBD6414C29096423EA90C04D77AFD1CADVTbl_1F6192CF,
    initCEcoLab1_1F6192CF,
    createCEcoLab1_1F6192CF,
    deleteCEcoLab1_1F6192CF,
    1, 0, 0, 0, 0, 0, 0, {0}
};
