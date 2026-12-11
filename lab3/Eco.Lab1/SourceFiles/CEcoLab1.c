#include "CEcoLab1.h"

#include "IdEcoCalculatorA.h"
#include "IdEcoCalculatorB.h"
#include "IdEcoCalculatorD.h"
#include "IdEcoCalculatorE.h"

#define INSTANCE(me, field) ((CEcoLab1_1F6192CF*)((char*)(me) - offsetof(CEcoLab1_1F6192CF, field)))

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CF_IEcoConnectionPointContainer_QueryInterface(struct IEcoConnectionPointContainer* me, const UGUID* riid, void** ppv) {
    CEcoLab1_1F6192CF* pCMe;

    if (ppv != 0) *ppv = 0;
    if (me == 0 || riid == 0 || ppv == 0) {
        return ERR_ECO_POINTER;
    }

    pCMe = INSTANCE(me, m_pVTblICPC);
    return pCMe->m_pIUnkOuter->pVTbl->QueryInterface(pCMe->m_pIUnkOuter, riid, ppv);
}

static uint32_t ECOCALLMETHOD CEcoLab1_1F6192CF_IEcoConnectionPointContainer_AddRef(struct IEcoConnectionPointContainer* me) {
    CEcoLab1_1F6192CF* pCMe;

    if (me == 0) {
        return 0;
    }

    pCMe = INSTANCE(me, m_pVTblICPC);
    return pCMe->m_pIUnkOuter->pVTbl->AddRef(pCMe->m_pIUnkOuter);
}

static uint32_t ECOCALLMETHOD CEcoLab1_1F6192CF_IEcoConnectionPointContainer_Release(struct IEcoConnectionPointContainer* me) {
    CEcoLab1_1F6192CF* pCMe;

    if (me == 0) {
        return 0;
    }

    pCMe = INSTANCE(me, m_pVTblICPC);
    return pCMe->m_pIUnkOuter->pVTbl->Release(pCMe->m_pIUnkOuter);
}

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CF_IEcoConnectionPointContainer_FindConnectionPoint(struct IEcoConnectionPointContainer* me,
    const UGUID* riid, IEcoConnectionPoint** ppCP)
{
    CEcoLab1_1F6192CF* pCMe = me != 0 ? INSTANCE(me, m_pVTblICPC) : 0;

    if (ppCP == 0) return ERR_ECO_POINTER;
    *ppCP = 0;
    if (pCMe == 0 || riid == 0) return ERR_ECO_POINTER;
    if (pCMe->m_cRef == 0) return ERR_ECO_FAIL;
    if (!IsEqualUGUID(riid, &IID_IEcoLab1Events)) {
        return ERR_ECO_NOINTERFACE;
    }

    *ppCP = (IEcoConnectionPoint*)pCMe->m_pISinkCP;
    (*ppCP)->pVTbl->AddRef(*ppCP);

    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CF_IEcoConnectionPointContainer_EnumConnectionPoints(struct IEcoConnectionPointContainer* me,
    IEcoEnumConnectionPoints** ppEnum) {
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
    if (result == 0) result = pCObj->Init(pCObj, pIUnkSystem, (IEcoConnectionPoint*)pCMe->m_pISinkCP);
    if (pIUnkSystem != 0) pIUnkSystem->pVTbl->Release(pIUnkSystem);
    if (result != 0) {
        pCObj->Delete(pCObj);
        return result;
    }
    *ppEnum = (IEcoEnumConnectionPoints*)pCObj;
    return ERR_ECO_SUCCESS;
}

static IEcoConnectionPointContainerVTbl g_x0000000500000000C000000000000046VTblCPC_1F6192CF = {
    CEcoLab1_1F6192CF_IEcoConnectionPointContainer_QueryInterface,
    CEcoLab1_1F6192CF_IEcoConnectionPointContainer_AddRef,
    CEcoLab1_1F6192CF_IEcoConnectionPointContainer_Release,
    CEcoLab1_1F6192CF_IEcoConnectionPointContainer_EnumConnectionPoints,
    CEcoLab1_1F6192CF_IEcoConnectionPointContainer_FindConnectionPoint
};

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CF_IEcoLab1Events_Fire_OnSortBegin(CEcoLab1_1F6192CF* pCMe, size_t count)
{
    int16_t result = ERR_ECO_SUCCESS;
    IEcoEnumConnections* pEnum = 0;
    IEcoLab1Events* pIEvents = 0;
    EcoConnectionData cd;

    if (pCMe == 0) {
        return ERR_ECO_POINTER;
    }
    if (pCMe->m_pISinkCP != 0) {
        result = ((IEcoConnectionPoint*)pCMe->m_pISinkCP)->pVTbl->EnumConnections((IEcoConnectionPoint*)pCMe->m_pISinkCP, &pEnum);
        if ( (result == 0) && (pEnum != 0) ) {
            while (pEnum->pVTbl->Next(pEnum, 1, &cd, 0) == 0) {
                result = cd.pUnk->pVTbl->QueryInterface(cd.pUnk, &IID_IEcoLab1Events, (voidptr_t*)&pIEvents);
                if ( (result == 0) && (pIEvents != 0) ) {
                    pIEvents->pVTbl->OnSortBegin(pIEvents, (IEcoSortAndSearch*)&pCMe->m_pVTblIEcoSortAndSearch, count);
                    pIEvents->pVTbl->Release(pIEvents);
                }
                cd.pUnk->pVTbl->Release(cd.pUnk);
            }
            pEnum->pVTbl->Release(pEnum);
        }
    }
    return result;
}

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CF_IEcoLab1Events_Fire_OnSortStage(CEcoLab1_1F6192CF* pCMe, uint32_t span, uint32_t stride,
    const uint32_t* order, uint32_t count)
{
    int16_t result = ERR_ECO_SUCCESS;
    IEcoEnumConnections* pEnum = 0;
    IEcoLab1Events* pIEvents = 0;
    EcoConnectionData cd;

    if (pCMe == 0) {
        return ERR_ECO_POINTER;
    }
    if (pCMe->m_pISinkCP != 0) {
        result = ((IEcoConnectionPoint*)pCMe->m_pISinkCP)->pVTbl->EnumConnections((IEcoConnectionPoint*)pCMe->m_pISinkCP, &pEnum);
        if ( (result == 0) && (pEnum != 0) ) {
            while (pEnum->pVTbl->Next(pEnum, 1, &cd, 0) == 0) {
                result = cd.pUnk->pVTbl->QueryInterface(cd.pUnk, &IID_IEcoLab1Events, (voidptr_t*)&pIEvents);
                if ( (result == 0) && (pIEvents != 0) ) {
                    pIEvents->pVTbl->OnSortStage(pIEvents, (IEcoSortAndSearch*)&pCMe->m_pVTblIEcoSortAndSearch, span, stride, order, count);
                    pIEvents->pVTbl->Release(pIEvents);
                }
                cd.pUnk->pVTbl->Release(cd.pUnk);
            }
            pEnum->pVTbl->Release(pEnum);
        }
    }
    return result;
}

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CF_IEcoLab1Events_Fire_OnSortEnd(CEcoLab1_1F6192CF* pCMe, int16_t status)
{
    int16_t result = ERR_ECO_SUCCESS;
    IEcoEnumConnections* pEnum = 0;
    IEcoLab1Events* pIEvents = 0;
    EcoConnectionData cd;

    if (pCMe == 0) {
        return ERR_ECO_POINTER;
    }
    if (pCMe->m_pISinkCP != 0) {
        result = ((IEcoConnectionPoint*)pCMe->m_pISinkCP)->pVTbl->EnumConnections((IEcoConnectionPoint*)pCMe->m_pISinkCP, &pEnum);
        if ( (result == 0) && (pEnum != 0) ) {
            while (pEnum->pVTbl->Next(pEnum, 1, &cd, 0) == 0) {
                result = cd.pUnk->pVTbl->QueryInterface(cd.pUnk, &IID_IEcoLab1Events, (voidptr_t*)&pIEvents);
                if ( (result == 0) && (pIEvents != 0) ) {
                    pIEvents->pVTbl->OnSortEnd(pIEvents, (IEcoSortAndSearch*)&pCMe->m_pVTblIEcoSortAndSearch, status);
                    pIEvents->pVTbl->Release(pIEvents);
                }
                cd.pUnk->pVTbl->Release(cd.pUnk);
            }
            pEnum->pVTbl->Release(pEnum);
        }
    }
    return result;
}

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
    else if (IsEqualUGUID(riid, &IID_IEcoConnectionPointContainer)) *ppv = (IEcoConnectionPointContainer*)&pCMe->m_pVTblICPC;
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
    CEcoLab1_1F6192CFConnectionPoint* pCObj;
    int16_t result;

    if (pCMe == 0 || pIUnkSystem == 0) return ERR_ECO_POINTER;
    result = pIUnkSystem->pVTbl->QueryInterface(pIUnkSystem, &IID_IEcoInterfaceBus1, (void**)&pIBus);
    if (result != 0) return result;
    if (pIBus == 0) return ERR_ECO_NOBUS;
    sort_state_initialize(&pCMe->state);
    result = initCalculators(pCMe, pIBus);
    pIBus->pVTbl->Release(pIBus);
    if (result != ERR_ECO_SUCCESS &&
        !(result == ERR_ECO_COMPONENT_NOTFOUND && pCMe->m_pIUnkOuter == (IEcoUnknown*)&pCMe->m_pVTblINondelegatingUnk &&
          pCMe->m_pIUnkInner == 0 && pCMe->m_pIX == 0)) return result;

    pCObj = (CEcoLab1_1F6192CFConnectionPoint*)pCMe->m_pIMem->pVTbl->Alloc(pCMe->m_pIMem, sizeof(CEcoLab1_1F6192CFConnectionPoint));
    if (pCObj == 0) return ERR_ECO_OUTOFMEMORY;
    pCMe->m_pIMem->pVTbl->Copy(pCMe->m_pIMem, pCObj, (void*)&g_xCEcoLab1_1F6192CFConnectionPoint, sizeof(*pCObj));
    pCObj->m_pIMem = pCMe->m_pIMem;
    pCObj->m_pIMem->pVTbl->AddRef(pCObj->m_pIMem);
    result = pCObj->Create(pCObj, pIUnkSystem);
    if (result == 0) result = pCObj->Init(pCObj, pIUnkSystem, (IEcoConnectionPointContainer*)&pCMe->m_pVTblICPC, &IID_IEcoLab1Events);
    if (result != 0) {
        pCObj->Delete(pCObj);
        return result;
    }
    pCMe->m_pISinkCP = pCObj;
    return ERR_ECO_SUCCESS;
}

static void ECOCALLMETHOD deleteCEcoLab1_1F6192CF(CEcoLab1_1F6192CFPtr_t pCMe)
{
    IEcoMemoryAllocator1* pIMem = pCMe->m_pIMem;
    IEcoSystem1* pISys = pCMe->m_pISys;
    if (pCMe->m_pISinkCP != 0) pCMe->m_pISinkCP->Delete(pCMe->m_pISinkCP);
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
    &g_x0000000500000000C000000000000046VTblCPC_1F6192CF,
    CEcoLab1_1F6192CF_IEcoLab1Events_Fire_OnSortBegin,
    CEcoLab1_1F6192CF_IEcoLab1Events_Fire_OnSortStage,
    CEcoLab1_1F6192CF_IEcoLab1Events_Fire_OnSortEnd,
    initCEcoLab1_1F6192CF,
    createCEcoLab1_1F6192CF,
    deleteCEcoLab1_1F6192CF,
    1, 0, 0, 0, 0, 0, 0, 0, {0}, 0
};
