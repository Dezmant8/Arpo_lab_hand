#include <stddef.h>
#include "IEcoInterfaceBus1.h"
#include "IEcoLab1Events.h"
#include "CEcoLab1ConnectionPoint.h"
#include "CEcoLab1EnumConnections.h"

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CFConnectionPoint_QueryInterface(struct IEcoConnectionPoint* me, const UGUID* riid, void** ppv) {
    CEcoLab1_1F6192CFConnectionPoint* pCMe = (CEcoLab1_1F6192CFConnectionPoint*)me;

    if (ppv == 0) return ERR_ECO_POINTER;
    *ppv = 0;
    if (me == 0 || riid == 0) return ERR_ECO_POINTER;
    if (pCMe->m_pICPC == 0) return ERR_ECO_FAIL;

    if ( IsEqualUGUID(riid, &IID_IEcoConnectionPoint) ) {
        *ppv = &pCMe->m_pVTblICP;
        pCMe->m_pVTblICP->AddRef((IEcoConnectionPoint*)pCMe);
    }
    else if ( IsEqualUGUID(riid, &IID_IEcoUnknown) ) {
        *ppv = &pCMe->identity;
        pCMe->m_pVTblICP->AddRef((IEcoConnectionPoint*)pCMe);
    }
    else {
        return ERR_ECO_NOINTERFACE;
    }

    return ERR_ECO_SUCCESS;
}

static uint32_t ECOCALLMETHOD CEcoLab1_1F6192CFConnectionPoint_AddRef(struct IEcoConnectionPoint* me) {
    CEcoLab1_1F6192CFConnectionPoint* pCMe = (CEcoLab1_1F6192CFConnectionPoint*)me;

    if (me == 0 || pCMe->m_pICPC == 0) {
        return 0;
    }
    return pCMe->m_pICPC->pVTbl->AddRef(pCMe->m_pICPC);
}

static uint32_t ECOCALLMETHOD CEcoLab1_1F6192CFConnectionPoint_Release(struct IEcoConnectionPoint* me) {
    CEcoLab1_1F6192CFConnectionPoint* pCMe = (CEcoLab1_1F6192CFConnectionPoint*)me;

    if (me == 0 || pCMe->m_pICPC == 0) {
        return 0;
    }
    return pCMe->m_pICPC->pVTbl->Release(pCMe->m_pICPC);
}

static IEcoConnectionPoint* interface_from_unknown(IEcoUnknown* me)
{
    return me ? (IEcoConnectionPoint*)((char*)me - offsetof(CEcoLab1_1F6192CFConnectionPoint, identity)) : 0;
}

static int16_t ECOCALLMETHOD unknown_query(IEcoUnknown* me, const UGUID* riid, void** ppv)
{
    return CEcoLab1_1F6192CFConnectionPoint_QueryInterface(interface_from_unknown(me), riid, ppv);
}

static uint32_t ECOCALLMETHOD unknown_addref(IEcoUnknown* me)
{
    return CEcoLab1_1F6192CFConnectionPoint_AddRef(interface_from_unknown(me));
}

static uint32_t ECOCALLMETHOD unknown_release(IEcoUnknown* me)
{
    return CEcoLab1_1F6192CFConnectionPoint_Release(interface_from_unknown(me));
}

static IEcoUnknownVTbl unknown_table = {unknown_query, unknown_addref, unknown_release};

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CFConnectionPoint_GetConnectionInterface(struct IEcoConnectionPoint* me, UGUID* pIID) {
    CEcoLab1_1F6192CFConnectionPoint* pCMe = (CEcoLab1_1F6192CFConnectionPoint*)me;

    if (me == 0 || pIID == 0) {
        return ERR_ECO_POINTER;
    }
    *pIID = *pCMe->m_piid;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CFConnectionPoint_GetConnectionPointContainer(struct IEcoConnectionPoint* me, struct IEcoConnectionPointContainer** ppICPC) {
    CEcoLab1_1F6192CFConnectionPoint* pCMe = (CEcoLab1_1F6192CFConnectionPoint*)me;

    if (ppICPC != 0) *ppICPC = 0;
    if (me == 0 || ppICPC == 0) {
        return ERR_ECO_POINTER;
    }
    if (pCMe->m_pICPC == 0) return ERR_ECO_FAIL;
    pCMe->m_pICPC->pVTbl->AddRef(pCMe->m_pICPC);
    *ppICPC = pCMe->m_pICPC;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CFConnectionPoint_Advise(struct IEcoConnectionPoint* me, struct IEcoUnknown* pUnkSink, uint32_t* pcCookie) {
    CEcoLab1_1F6192CFConnectionPoint* pCMe = (CEcoLab1_1F6192CFConnectionPoint*)me;
    EcoConnectionData* pCD;
    IEcoLab1Events* pIEvents = 0;
    uint32_t count;
    int16_t result;

    if (pcCookie == 0) return ERR_ECO_POINTER;
    *pcCookie = 0;
    if (me == 0 || pUnkSink == 0) return ERR_ECO_POINTER;
    if (pCMe->m_pICPC == 0) return ERR_ECO_FAIL;

    pCD = (EcoConnectionData*)pCMe->m_pIMem->pVTbl->Alloc(pCMe->m_pIMem, sizeof(EcoConnectionData));
    if (pCD == 0) return ERR_ECO_OUTOFMEMORY;
    me->pVTbl->AddRef(me);
    pCD->pUnk = 0;
    result = pUnkSink->pVTbl->QueryInterface(pUnkSink, pCMe->m_piid, (void**)&pIEvents);
    if (result == 0 && pIEvents != 0) {
        result = pIEvents->pVTbl->QueryInterface(pIEvents, &IID_IEcoUnknown, (void**)&pCD->pUnk);
        pIEvents->pVTbl->Release(pIEvents);
    }
    if (result == 0 && pCD->pUnk == 0) result = ERR_ECO_NOINTERFACE;
    if (result == 0 && pCMe->m_cNextCookie == 0xFFFFFFFFUL) result = ERR_ECO_FAIL;
    if (result == 0) {
        count = pCMe->m_pSinkList->pVTbl->Count(pCMe->m_pSinkList);
        pCD->cCookie = ++pCMe->m_cNextCookie;
        pCMe->m_pSinkList->pVTbl->Add(pCMe->m_pSinkList, pCD);
        if (pCMe->m_pSinkList->pVTbl->Count(pCMe->m_pSinkList) != count) {
            *pcCookie = pCD->cCookie;
        }
        else {
            result = ERR_ECO_OUTOFMEMORY;
        }
    }
    if (result != 0) {
        if (pCD->pUnk != 0) pCD->pUnk->pVTbl->Release(pCD->pUnk);
        pCMe->m_pIMem->pVTbl->Free(pCMe->m_pIMem, pCD);
    }
    me->pVTbl->Release(me);
    return result;
}

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CFConnectionPoint_Unadvise(struct IEcoConnectionPoint* me, uint32_t cCookie) {
    CEcoLab1_1F6192CFConnectionPoint* pCMe = (CEcoLab1_1F6192CFConnectionPoint*)me;
    EcoConnectionData* pCD = 0;
    IEcoUnknown* pSink = 0;
    uint32_t indx = 0;
    uint32_t count = 0;

    if (me == 0) return ERR_ECO_POINTER;
    if (pCMe->m_pICPC == 0) return ERR_ECO_FAIL;
    if (cCookie == 0) return ERR_ECO_INVALIDARG;

    count = pCMe->m_pSinkList->pVTbl->Count(pCMe->m_pSinkList);
    for (indx = 0; indx < count; indx++) {
        pCD = (EcoConnectionData*)pCMe->m_pSinkList->pVTbl->Item(pCMe->m_pSinkList, indx);
        if (pCD->cCookie == cCookie) {
            pSink = pCD->pUnk;
            pCMe->m_pSinkList->pVTbl->RemoveAt(pCMe->m_pSinkList, indx);
            pCMe->m_pIMem->pVTbl->Free(pCMe->m_pIMem, pCD);
            pSink->pVTbl->Release(pSink);
            return ERR_ECO_SUCCESS;
        }
    }
    return ERR_ECO_VALUE_NOT_FOUND;
}

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CFConnectionPoint_EnumConnections(struct IEcoConnectionPoint* me, struct IEcoEnumConnections** ppEnum) {
    CEcoLab1_1F6192CFConnectionPoint* pCMe = (CEcoLab1_1F6192CFConnectionPoint*)me;
    CEcoLab1_1F6192CFEnumConnections* pCObj;
    uint32_t cookie;
    IEcoUnknown* pIUnkSystem = 0;
    int16_t result;

    if (ppEnum == 0) return ERR_ECO_POINTER;
    *ppEnum = 0;
    if (me == 0) return ERR_ECO_POINTER;
    if (pCMe->m_pICPC == 0) return ERR_ECO_FAIL;
    pCObj = (CEcoLab1_1F6192CFEnumConnections*)pCMe->m_pIMem->pVTbl->Alloc(pCMe->m_pIMem, sizeof(CEcoLab1_1F6192CFEnumConnections));
    if (pCObj == 0) return ERR_ECO_OUTOFMEMORY;
    pCMe->m_pIMem->pVTbl->Copy(pCMe->m_pIMem, pCObj, (void*)&g_xCEcoLab1_1F6192CFEnumConnections, sizeof(*pCObj));
    pCObj->m_pIMem = pCMe->m_pIMem;
    pCObj->m_pIMem->pVTbl->AddRef(pCObj->m_pIMem);
    result = pCMe->m_pISys->pVTbl->QueryInterface(pCMe->m_pISys, &IID_IEcoUnknown, (void**)&pIUnkSystem);
    if (result == 0 && pIUnkSystem == 0) result = ERR_ECO_NOSYSTEM;
    if (result == 0) result = pCObj->Create(pCObj, pIUnkSystem);
    if (result == 0) {
        /* A sink may change subscriptions in AddRef while Init copies the list. */
        me->pVTbl->AddRef(me);
        cookie = pCMe->m_cNextCookie;
        result = pCObj->Init(pCObj, pIUnkSystem, pCMe->m_pSinkList);
        if (result == 0 && cookie != pCMe->m_cNextCookie) result = ERR_ECO_FAIL;
        me->pVTbl->Release(me);
    }
    if (pIUnkSystem != 0) pIUnkSystem->pVTbl->Release(pIUnkSystem);
    if (result != 0) {
        pCObj->Delete(pCObj);
        return result;
    }
    *ppEnum = (IEcoEnumConnections*)pCObj;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD initCEcoLab1_1F6192CFConnectionPoint(CEcoLab1_1F6192CFConnectionPointPtr_t pCMe, IEcoUnknownPtr_t pIUnkSystem, IEcoConnectionPointContainer* pICPC, const UGUID* riid) {
    IEcoInterfaceBus1* pIBus = 0;
    int16_t result;
    if (pCMe == 0 || pIUnkSystem == 0 || pICPC == 0 || riid == 0) return ERR_ECO_POINTER;
    result = pIUnkSystem->pVTbl->QueryInterface(pIUnkSystem, &GID_IEcoSystem, (void**)&pCMe->m_pISys);
    if (result != 0) return result;
    if (pCMe->m_pISys == 0) return ERR_ECO_NOSYSTEM;
    pCMe->m_pICPC = pICPC;
    pCMe->m_piid = riid;

    result = pCMe->m_pISys->pVTbl->QueryInterface(pCMe->m_pISys, &IID_IEcoInterfaceBus1, (void**)&pIBus);
    if (result != 0) return result;
    if (pIBus == 0) return ERR_ECO_NOBUS;
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoList1, 0, &IID_IEcoList1, (void**)&pCMe->m_pSinkList);
    pIBus->pVTbl->Release(pIBus);
    if (result != 0) return result;
    if (pCMe->m_pSinkList == 0) return ERR_ECO_COMPONENT_NOTFOUND;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD createCEcoLab1_1F6192CFConnectionPoint(CEcoLab1_1F6192CFConnectionPointPtr_t pCMe, IEcoUnknown* pIUnkSystem) {
    if (pCMe == 0 || pIUnkSystem == 0) return ERR_ECO_POINTER;
    return ERR_ECO_SUCCESS;
}

static void ECOCALLMETHOD deleteCEcoLab1_1F6192CFConnectionPoint(CEcoLab1_1F6192CFConnectionPointPtr_t pCMe) {
    IEcoMemoryAllocator1* pIMem = pCMe->m_pIMem;
    EcoConnectionData* pCD;
    uint32_t count;
    uint32_t index;

    pCMe->m_pICPC = 0;
    if (pCMe->m_pSinkList != 0) {
        count = pCMe->m_pSinkList->pVTbl->Count(pCMe->m_pSinkList);
        for (index = 0; index < count; index++) {
            pCD = (EcoConnectionData*)pCMe->m_pSinkList->pVTbl->Item(pCMe->m_pSinkList, index);
            pCD->pUnk->pVTbl->Release(pCD->pUnk);
            pIMem->pVTbl->Free(pIMem, pCD);
        }
        pCMe->m_pSinkList->pVTbl->Clear(pCMe->m_pSinkList);
        pCMe->m_pSinkList->pVTbl->Release(pCMe->m_pSinkList);
    }
    if (pCMe->m_pISys != 0) pCMe->m_pISys->pVTbl->Release(pCMe->m_pISys);
    pIMem->pVTbl->Free(pIMem, pCMe);
    pIMem->pVTbl->Release(pIMem);
}

IEcoConnectionPointVTbl g_x0000000300000000C000000000000046VTblCP_1F6192CF = {
    CEcoLab1_1F6192CFConnectionPoint_QueryInterface,
    CEcoLab1_1F6192CFConnectionPoint_AddRef,
    CEcoLab1_1F6192CFConnectionPoint_Release,
    CEcoLab1_1F6192CFConnectionPoint_GetConnectionInterface,
    CEcoLab1_1F6192CFConnectionPoint_GetConnectionPointContainer,
    CEcoLab1_1F6192CFConnectionPoint_Advise,
    CEcoLab1_1F6192CFConnectionPoint_Unadvise,
    CEcoLab1_1F6192CFConnectionPoint_EnumConnections
};

const CEcoLab1_1F6192CFConnectionPoint g_xCEcoLab1_1F6192CFConnectionPoint = {
    &g_x0000000300000000C000000000000046VTblCP_1F6192CF,
    initCEcoLab1_1F6192CFConnectionPoint,
    createCEcoLab1_1F6192CFConnectionPoint,
    deleteCEcoLab1_1F6192CFConnectionPoint,
    0, 0, 0, 0, 0, 0,
    {&unknown_table}
};
