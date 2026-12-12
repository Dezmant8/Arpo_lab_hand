#include "CEcoLab1.h"

#define INSTANCE(me, field) ((CEcoLab1_1F6192CF*)((char*)(me) - offsetof(CEcoLab1_1F6192CF, field)))

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CF_QueryInterface(IEcoSortAndSearchPtr_t me, const UGUID* riid, void** ppv) {
    CEcoLab1_1F6192CF* pCMe = (CEcoLab1_1F6192CF*)me;

    if (ppv != 0) *ppv = 0;
    if (me == 0 || riid == 0 || ppv == 0) {
        return ERR_ECO_POINTER;
    }

    if (pCMe->m_cRef == 0) return ERR_ECO_FAIL;
    if ( IsEqualUGUID(riid, &IID_IEcoSortAndSearch) ) {
        *ppv = &pCMe->m_pVTblIEcoSortAndSearch;
        pCMe->m_pVTblIEcoSortAndSearch->AddRef((IEcoSortAndSearch*)pCMe);
    }
    else if ( IsEqualUGUID(riid, &IID_IEcoUnknown) ) {
        *ppv = &pCMe->m_pVTblINondelegatingUnk;
        pCMe->m_pVTblIEcoSortAndSearch->AddRef((IEcoSortAndSearch*)pCMe);
    }
    else {
        return ERR_ECO_NOINTERFACE;
    }
    return ERR_ECO_SUCCESS;
}

static uint32_t ECOCALLMETHOD CEcoLab1_1F6192CF_AddRef(IEcoSortAndSearchPtr_t me) {
    CEcoLab1_1F6192CF* pCMe = (CEcoLab1_1F6192CF*)me;

    if (me == 0 || pCMe->m_cRef == 0) {
        return 0;
    }

    return ++pCMe->m_cRef;
}

static uint32_t ECOCALLMETHOD CEcoLab1_1F6192CF_Release(IEcoSortAndSearchPtr_t me) {
    CEcoLab1_1F6192CF* pCMe = (CEcoLab1_1F6192CF*)me;

    if (me == 0 || pCMe->m_cRef == 0) {
        return 0;
    }

    --pCMe->m_cRef;

    if ( pCMe->m_cRef == 0 ) {
        pCMe->Delete(pCMe);
        return 0;
    }
    return pCMe->m_cRef;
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

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CF_NondelegatingQueryInterface(IEcoUnknown* me, const UGUID* riid, void** ppv)
{
    CEcoLab1_1F6192CF* pCMe = me ? INSTANCE(me, m_pVTblINondelegatingUnk) : 0;
    return CEcoLab1_1F6192CF_QueryInterface((IEcoSortAndSearch*)pCMe, riid, ppv);
}

static uint32_t ECOCALLMETHOD CEcoLab1_1F6192CF_NondelegatingAddRef(IEcoUnknown* me)
{
    CEcoLab1_1F6192CF* pCMe = me ? INSTANCE(me, m_pVTblINondelegatingUnk) : 0;
    return CEcoLab1_1F6192CF_AddRef((IEcoSortAndSearch*)pCMe);
}

static uint32_t ECOCALLMETHOD CEcoLab1_1F6192CF_NondelegatingRelease(IEcoUnknown* me)
{
    CEcoLab1_1F6192CF* pCMe = me ? INSTANCE(me, m_pVTblINondelegatingUnk) : 0;
    return CEcoLab1_1F6192CF_Release((IEcoSortAndSearch*)pCMe);
}

static int16_t ECOCALLMETHOD createCEcoLab1_1F6192CF(CEcoLab1_1F6192CFPtr_t pCMe, IEcoUnknownPtr_t pIUnkSystem, IEcoUnknownPtr_t pIUnkOuter)
{
    if (pCMe == 0 || pIUnkSystem == 0) return ERR_ECO_POINTER;
    if (pIUnkOuter != 0) return ERR_ECO_NOAGGREGATION;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD initCEcoLab1_1F6192CF(CEcoLab1_1F6192CFPtr_t me, IEcoUnknownPtr_t pIUnkSystem) {
    CEcoLab1_1F6192CF* pCMe = (CEcoLab1_1F6192CF*)me;

    if (me == 0 || pIUnkSystem == 0) return ERR_ECO_POINTER;
    sort_state_initialize(&pCMe->state);
    return ERR_ECO_SUCCESS;
}

static void ECOCALLMETHOD deleteCEcoLab1_1F6192CF( CEcoLab1_1F6192CFPtr_t pCMe) {
    IEcoMemoryAllocator1* pIMem = 0;

    if (pCMe != 0 ) {
        pIMem = pCMe->m_pIMem;

        if ( pCMe->m_pISys != 0 ) {
            pCMe->m_pISys->pVTbl->Release(pCMe->m_pISys);
        }
        pIMem->pVTbl->Free(pIMem, pCMe);
        pIMem->pVTbl->Release(pIMem);
    }
}

static IEcoSortAndSearchVTbl g_x1CB139B4B8384908BFB9F4289CFACDE1VTbl_1F6192CF = {
    CEcoLab1_1F6192CF_QueryInterface,
    CEcoLab1_1F6192CF_AddRef,
    CEcoLab1_1F6192CF_Release,
    CEcoLab1_1F6192CF_Sort,
    CEcoLab1_1F6192CF_SetExecutor
};

static IEcoUnknownVTbl g_x000000000000000000000000000000AAVTblUnk_1F6192CF = {
    CEcoLab1_1F6192CF_NondelegatingQueryInterface,
    CEcoLab1_1F6192CF_NondelegatingAddRef,
    CEcoLab1_1F6192CF_NondelegatingRelease
};

/* Eco Wizard factory copies this prototype for each new instance. */
const CEcoLab1_1F6192CF g_xCEcoLab1_1F6192CF = {
    &g_x1CB139B4B8384908BFB9F4289CFACDE1VTbl_1F6192CF,
    initCEcoLab1_1F6192CF,
    createCEcoLab1_1F6192CF,
    deleteCEcoLab1_1F6192CF,
    1, 0, 0,
    &g_x000000000000000000000000000000AAVTblUnk_1F6192CF,
    {0}
};
