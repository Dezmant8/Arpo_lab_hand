#include "CEcoLab1.h"

#define INSTANCE(me, field) ((CEcoLab1_1F6192CF*)((char*)(me) - offsetof(CEcoLab1_1F6192CF, field)))

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CF_QueryInterface(IEcoSortAndSearchPtr_t me, const UGUID* riid, void** ppv) {
    CEcoLab1_1F6192CF* pCMe = (CEcoLab1_1F6192CF*)me;
    IEcoUnknown* pIUnk;

    if (ppv != 0) *ppv = 0;
    if (me == 0 || riid == 0 || ppv == 0) {
        return ERR_ECO_POINTER;
    }

    pIUnk = (IEcoUnknown*)&pCMe->m_pVTblINondelegatingUnk;
    return pIUnk->pVTbl->QueryInterface(pIUnk, riid, ppv);
}

static uint32_t ECOCALLMETHOD CEcoLab1_1F6192CF_AddRef(IEcoSortAndSearchPtr_t me) {
    CEcoLab1_1F6192CF* pCMe = (CEcoLab1_1F6192CF*)me;
    IEcoUnknown* pIUnk;

    if (me == 0) {
        return 0;
    }

    pIUnk = (IEcoUnknown*)&pCMe->m_pVTblINondelegatingUnk;
    return pIUnk->pVTbl->AddRef(pIUnk);
}

static uint32_t ECOCALLMETHOD CEcoLab1_1F6192CF_Release(IEcoSortAndSearchPtr_t me) {
    CEcoLab1_1F6192CF* pCMe = (CEcoLab1_1F6192CF*)me;
    IEcoUnknown* pIUnk;

    if (me == 0) {
        return 0;
    }

    pIUnk = (IEcoUnknown*)&pCMe->m_pVTblINondelegatingUnk;
    return pIUnk->pVTbl->Release(pIUnk);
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
    else return ERR_ECO_NOINTERFACE;
    CEcoLab1_1F6192CF_NondelegatingAddRef(me);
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
    if (pIUnkOuter != 0) return ERR_ECO_NOAGGREGATION;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD initCEcoLab1_1F6192CF(CEcoLab1_1F6192CFPtr_t pCMe, IEcoUnknownPtr_t pIUnkSystem)
{
    if (pCMe == 0 || pIUnkSystem == 0) return ERR_ECO_POINTER;
    sort_state_initialize(&pCMe->state);
    return ERR_ECO_SUCCESS;
}

static void ECOCALLMETHOD deleteCEcoLab1_1F6192CF(CEcoLab1_1F6192CFPtr_t pCMe)
{
    IEcoMemoryAllocator1* pIMem = pCMe->m_pIMem;
    IEcoSystem1* pISys = pCMe->m_pISys;
    pIMem->pVTbl->Free(pIMem, pCMe);
    pISys->pVTbl->Release(pISys);
    pIMem->pVTbl->Release(pIMem);
}

/* Eco Wizard factory copies this prototype for each new instance. */
const CEcoLab1_1F6192CF g_xCEcoLab1_1F6192CF = {
    &g_x1CB139B4B8384908BFB9F4289CFACDE1VTbl_1F6192CF,
    &g_x000000000000000000000000000000AAVTblUnk_1F6192CF,
    initCEcoLab1_1F6192CF,
    createCEcoLab1_1F6192CF,
    deleteCEcoLab1_1F6192CF,
    1, 0, 0, {0}
};
