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
    else if ( IsEqualUGUID(riid, &IID_IEcoConnectionPointContainer) ) {
        *ppv = &pCMe->m_pVTblICPC;
        pCMe->m_pVTblICPC->AddRef((IEcoConnectionPointContainer*)&pCMe->m_pVTblICPC);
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
    int16_t result;

    if (me == 0) return;
    if (pCMe->sorting || pCMe->m_cRef == 0) return;
    me->pVTbl->AddRef(me);
    pCMe->sorting = 1;
    result = pCMe->Fire_OnSortBegin(pCMe, count);
    if (result == 0) {
        result = sort_state_run(pCMe, base, count, width, compare);
        pCMe->Fire_OnSortEnd(pCMe, result);
    }
    pCMe->sorting = 0;
    me->pVTbl->Release(me);
}

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CF_SetExecutor(IEcoSortAndSearchPtr_t me,
    uint32_t lanes, EcoSortExecute execute, void* context)
{
    CEcoLab1_1F6192CF* pCMe = (CEcoLab1_1F6192CF*)me;

    if (me == 0) {
        return ERR_ECO_POINTER;
    }
    if (pCMe->sorting) return ERR_ECO_FAIL;
    return sort_state_set_executor(&pCMe->state, lanes, execute, context);
}

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CF_IEcoConnectionPointContainer_QueryInterface(struct IEcoConnectionPointContainer* me, const UGUID* riid, void** ppv) {
    CEcoLab1_1F6192CF* pCMe;

    if (ppv != 0) *ppv = 0;
    if (me == 0 || riid == 0 || ppv == 0) {
        return ERR_ECO_POINTER;
    }

    pCMe = INSTANCE(me, m_pVTblICPC);
    return CEcoLab1_1F6192CF_QueryInterface((IEcoSortAndSearch*)pCMe, riid, ppv);
}

static uint32_t ECOCALLMETHOD CEcoLab1_1F6192CF_IEcoConnectionPointContainer_AddRef(struct IEcoConnectionPointContainer* me) {
    CEcoLab1_1F6192CF* pCMe;

    if (me == 0) {
        return 0;
    }

    pCMe = INSTANCE(me, m_pVTblICPC);
    return CEcoLab1_1F6192CF_AddRef((IEcoSortAndSearch*)pCMe);
}

static uint32_t ECOCALLMETHOD CEcoLab1_1F6192CF_IEcoConnectionPointContainer_Release(struct IEcoConnectionPointContainer* me) {
    CEcoLab1_1F6192CF* pCMe;

    if (me == 0) {
        return 0;
    }

    pCMe = INSTANCE(me, m_pVTblICPC);
    return CEcoLab1_1F6192CF_Release((IEcoSortAndSearch*)pCMe);
}

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CF_IEcoConnectionPointContainer_FindConnectionPoint(struct IEcoConnectionPointContainer* me,
    const UGUID* riid, struct IEcoConnectionPoint** ppCP)
{
    CEcoLab1_1F6192CF* pCMe = me != 0 ? INSTANCE(me, m_pVTblICPC) : 0;

    if (ppCP == 0) return ERR_ECO_POINTER;
    *ppCP = 0;
    if (pCMe == 0 || riid == 0) return ERR_ECO_POINTER;
    if (pCMe->m_cRef == 0) return ERR_ECO_FAIL;
    if (!IsEqualUGUID(riid, &IID_IEcoLab1Events)) {
        return ERR_ECO_NOINTERFACE;
    }

    if (pCMe->m_pISinkCP == 0) {
        return ERR_ECO_FAIL;
    }

    pCMe->m_pISinkCP->m_pVTblICP->AddRef((IEcoConnectionPointPtr_t)&pCMe->m_pISinkCP->m_pVTblICP);
    *ppCP = (IEcoConnectionPointPtr_t)&pCMe->m_pISinkCP->m_pVTblICP;

    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CF_IEcoConnectionPointContainer_EnumConnectionPoints(struct IEcoConnectionPointContainer* me,
    struct IEcoEnumConnectionPoints** ppEnum) {
    CEcoLab1_1F6192CF* pCMe;
    CEcoLab1_1F6192CFEnumConnectionPoints* pCObj;
    IEcoUnknown* pIUnkSystem = 0;
    int16_t result;

    if (ppEnum == 0) return ERR_ECO_POINTER;
    *ppEnum = 0;
    if (me == 0) return ERR_ECO_POINTER;
    pCMe = INSTANCE(me, m_pVTblICPC);
    if (pCMe->m_cRef == 0) return ERR_ECO_FAIL;
    pCObj = (CEcoLab1_1F6192CFEnumConnectionPoints*)pCMe->m_pIMem->pVTbl->Alloc(pCMe->m_pIMem, sizeof(CEcoLab1_1F6192CFEnumConnectionPoints));
    if (pCObj == 0) return ERR_ECO_OUTOFMEMORY;
    pCMe->m_pIMem->pVTbl->Copy(pCMe->m_pIMem, pCObj, (void*)&g_xCEcoLab1_1F6192CFEnumConnectionPoints, sizeof(*pCObj));
    pCObj->m_pIMem = pCMe->m_pIMem;
    pCObj->m_pIMem->pVTbl->AddRef(pCObj->m_pIMem);
    result = pCMe->m_pISys->pVTbl->QueryInterface(pCMe->m_pISys, &IID_IEcoUnknown, (void**)&pIUnkSystem);
    if (result == 0 && pIUnkSystem == 0) result = ERR_ECO_NOSYSTEM;
    if (result == 0) result = pCObj->Create(pCObj, pIUnkSystem);
    if (result == 0) result = pCObj->Init(pCObj, pIUnkSystem, (IEcoConnectionPointPtr_t)&pCMe->m_pISinkCP->m_pVTblICP);
    if (pIUnkSystem != 0) pIUnkSystem->pVTbl->Release(pIUnkSystem);
    if (result != 0) {
        pCObj->Delete(pCObj);
        return result;
    }
    *ppEnum = (IEcoEnumConnectionPoints*)pCObj;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CF_IEcoLab1Events_Fire_OnSortBegin(struct CEcoLab1_1F6192CF* me, size_t count)
{
    CEcoLab1_1F6192CF* pCMe = (CEcoLab1_1F6192CF*)me;
    int16_t result = ERR_ECO_SUCCESS;
    IEcoEnumConnections* pEnum = 0;
    IEcoLab1Events* pIEvents = 0;
    EcoConnectionData cd;

    if (me == 0 ) {
        return ERR_ECO_POINTER;
    }
    if (pCMe->m_pISinkCP != 0) {
        result = ((IEcoConnectionPoint*)pCMe->m_pISinkCP)->pVTbl->EnumConnections((IEcoConnectionPoint*)pCMe->m_pISinkCP, &pEnum);
        if ( (result == 0) && (pEnum != 0) ) {
            while ((result = pEnum->pVTbl->Next(pEnum, 1, &cd, 0)) == 0) {
                result = cd.pUnk->pVTbl->QueryInterface(cd.pUnk, &IID_IEcoLab1Events, (void**)&pIEvents);
                if ( (result == 0) && (pIEvents != 0) ) {
                    result = pIEvents->pVTbl->OnSortBegin(pIEvents, count);
                    pIEvents->pVTbl->Release(pIEvents);
                }
                cd.pUnk->pVTbl->Release(cd.pUnk);
                if (result != 0) {
                    pEnum->pVTbl->Release(pEnum);
                    return result;
                }
            }
            pEnum->pVTbl->Release(pEnum);
            if (result == ECO_ENUM_END) result = ERR_ECO_SUCCESS;
        }
    }
    return result;
}

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CF_IEcoLab1Events_Fire_OnSortStage(struct CEcoLab1_1F6192CF* me, uint32_t span, uint32_t stride,
    const uint32_t* order, uint32_t count)
{
    CEcoLab1_1F6192CF* pCMe = (CEcoLab1_1F6192CF*)me;
    int16_t result = ERR_ECO_SUCCESS;
    IEcoEnumConnections* pEnum = 0;
    IEcoLab1Events* pIEvents = 0;
    EcoConnectionData cd;

    if (me == 0 ) {
        return ERR_ECO_POINTER;
    }
    if (pCMe->m_pISinkCP != 0) {
        result = ((IEcoConnectionPoint*)pCMe->m_pISinkCP)->pVTbl->EnumConnections((IEcoConnectionPoint*)pCMe->m_pISinkCP, &pEnum);
        if ( (result == 0) && (pEnum != 0) ) {
            while ((result = pEnum->pVTbl->Next(pEnum, 1, &cd, 0)) == 0) {
                result = cd.pUnk->pVTbl->QueryInterface(cd.pUnk, &IID_IEcoLab1Events, (void**)&pIEvents);
                if ( (result == 0) && (pIEvents != 0) ) {
                    result = pIEvents->pVTbl->OnSortStage(pIEvents, span, stride, order, count);
                    pIEvents->pVTbl->Release(pIEvents);
                }
                cd.pUnk->pVTbl->Release(cd.pUnk);
                if (result != 0) {
                    pEnum->pVTbl->Release(pEnum);
                    return result;
                }
            }
            pEnum->pVTbl->Release(pEnum);
            if (result == ECO_ENUM_END) result = ERR_ECO_SUCCESS;
        }
    }
    return result;
}

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CF_IEcoLab1Events_Fire_OnSortEnd(struct CEcoLab1_1F6192CF* me, int16_t status)
{
    CEcoLab1_1F6192CF* pCMe = (CEcoLab1_1F6192CF*)me;
    int16_t result = ERR_ECO_SUCCESS;
    IEcoEnumConnections* pEnum = 0;
    IEcoLab1Events* pIEvents = 0;
    EcoConnectionData cd;

    if (me == 0 ) {
        return ERR_ECO_POINTER;
    }
    if (pCMe->m_pISinkCP != 0) {
        result = ((IEcoConnectionPoint*)pCMe->m_pISinkCP)->pVTbl->EnumConnections((IEcoConnectionPoint*)pCMe->m_pISinkCP, &pEnum);
        if ( (result == 0) && (pEnum != 0) ) {
            while ((result = pEnum->pVTbl->Next(pEnum, 1, &cd, 0)) == 0) {
                result = cd.pUnk->pVTbl->QueryInterface(cd.pUnk, &IID_IEcoLab1Events, (void**)&pIEvents);
                if ( (result == 0) && (pIEvents != 0) ) {
                    result = pIEvents->pVTbl->OnSortEnd(pIEvents, status);
                    pIEvents->pVTbl->Release(pIEvents);
                }
                cd.pUnk->pVTbl->Release(cd.pUnk);
                if (result != 0) {
                    pEnum->pVTbl->Release(pEnum);
                    return result;
                }
            }
            pEnum->pVTbl->Release(pEnum);
            if (result == ECO_ENUM_END) result = ERR_ECO_SUCCESS;
        }
    }
    return result;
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
    int16_t result;

    if (me == 0 || pIUnkSystem == 0) return ERR_ECO_POINTER;
    sort_state_initialize(&pCMe->state);

    pCMe->m_pISinkCP = (CEcoLab1_1F6192CFConnectionPoint*)pCMe->m_pIMem->pVTbl->Alloc(pCMe->m_pIMem, sizeof(CEcoLab1_1F6192CFConnectionPoint));
    if (pCMe->m_pISinkCP == 0) return ERR_ECO_OUTOFMEMORY;
    pCMe->m_pIMem->pVTbl->Copy(pCMe->m_pIMem, pCMe->m_pISinkCP,
        (void*)&g_xCEcoLab1_1F6192CFConnectionPoint, sizeof(CEcoLab1_1F6192CFConnectionPoint));
    pCMe->m_pISinkCP->m_pIMem = pCMe->m_pIMem;
    pCMe->m_pIMem->pVTbl->AddRef(pCMe->m_pIMem);
    result = pCMe->m_pISinkCP->Create(pCMe->m_pISinkCP, pIUnkSystem);
    if (result != 0) return result;
    return pCMe->m_pISinkCP->Init(pCMe->m_pISinkCP, pIUnkSystem,
        (IEcoConnectionPointContainerPtr_t)&pCMe->m_pVTblICPC, &IID_IEcoLab1Events);
}

static void ECOCALLMETHOD deleteCEcoLab1_1F6192CF( CEcoLab1_1F6192CFPtr_t pCMe) {
    IEcoMemoryAllocator1* pIMem = 0;

    if (pCMe != 0 ) {
        pIMem = pCMe->m_pIMem;

        if (pCMe->m_pISinkCP != 0) {
            pCMe->m_pISinkCP->Delete(pCMe->m_pISinkCP);
        }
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

static IEcoConnectionPointContainerVTbl g_x0000000500000000C000000000000046VTblCPC_1F6192CF = {
    CEcoLab1_1F6192CF_IEcoConnectionPointContainer_QueryInterface,
    CEcoLab1_1F6192CF_IEcoConnectionPointContainer_AddRef,
    CEcoLab1_1F6192CF_IEcoConnectionPointContainer_Release,
    CEcoLab1_1F6192CF_IEcoConnectionPointContainer_EnumConnectionPoints,
    CEcoLab1_1F6192CF_IEcoConnectionPointContainer_FindConnectionPoint
};

/* Eco Wizard factory copies this prototype for each new instance. */
const CEcoLab1_1F6192CF g_xCEcoLab1_1F6192CF = {
    &g_x1CB139B4B8384908BFB9F4289CFACDE1VTbl_1F6192CF,
    &g_x0000000500000000C000000000000046VTblCPC_1F6192CF,
    CEcoLab1_1F6192CF_IEcoLab1Events_Fire_OnSortBegin,
    CEcoLab1_1F6192CF_IEcoLab1Events_Fire_OnSortStage,
    CEcoLab1_1F6192CF_IEcoLab1Events_Fire_OnSortEnd,
    initCEcoLab1_1F6192CF,
    createCEcoLab1_1F6192CF,
    deleteCEcoLab1_1F6192CF,
    1, 0, 0, 0,
    &g_x000000000000000000000000000000AAVTblUnk_1F6192CF,
    {0}, 0
};
