#include <stddef.h>
#include "IEcoInterfaceBus1.h"
#include "IEcoLab1Events.h"
#include "CEcoLab1EnumConnections.h"

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CFEnumConnections_QueryInterface(IEcoEnumConnectionsPtr_t me, const UGUID* riid, void** ppv) {
    CEcoLab1_1F6192CFEnumConnections* pCMe = (CEcoLab1_1F6192CFEnumConnections*)me;

    if (ppv == 0) return ERR_ECO_POINTER;
    *ppv = 0;
    if (me == 0 || riid == 0) return ERR_ECO_POINTER;
    if (pCMe->m_cRef == 0) return ERR_ECO_FAIL;
    if (IsEqualUGUID(riid, &IID_IEcoUnknown)) *ppv = &pCMe->identity;
    else if (IsEqualUGUID(riid, &IID_IEcoEnumConnections)) *ppv = me;
    else return ERR_ECO_NOINTERFACE;
    me->pVTbl->AddRef(me);
    return ERR_ECO_SUCCESS;
}

static uint32_t ECOCALLMETHOD CEcoLab1_1F6192CFEnumConnections_AddRef(IEcoEnumConnectionsPtr_t me) {
    CEcoLab1_1F6192CFEnumConnections* pCMe = (CEcoLab1_1F6192CFEnumConnections*)me;

    if (me == 0 || pCMe->m_cRef == 0) {
        return 0;
    }
    return ++pCMe->m_cRef;
}

static uint32_t ECOCALLMETHOD CEcoLab1_1F6192CFEnumConnections_Release(IEcoEnumConnectionsPtr_t me) {
    CEcoLab1_1F6192CFEnumConnections* pCMe = (CEcoLab1_1F6192CFEnumConnections*)me;

    if (me == 0 || pCMe->m_cRef == 0) return 0;
    --pCMe->m_cRef;
    if (pCMe->m_cRef == 0) {
        pCMe->Delete(pCMe);
        return 0;
    }
    return pCMe->m_cRef;
}

static IEcoEnumConnections* interface_from_unknown(IEcoUnknown* me)
{
    return me ? (IEcoEnumConnections*)((char*)me - offsetof(CEcoLab1_1F6192CFEnumConnections, identity)) : 0;
}

static int16_t ECOCALLMETHOD unknown_query(IEcoUnknown* me, const UGUID* riid, void** ppv)
{
    return CEcoLab1_1F6192CFEnumConnections_QueryInterface(interface_from_unknown(me), riid, ppv);
}

static uint32_t ECOCALLMETHOD unknown_addref(IEcoUnknown* me)
{
    return CEcoLab1_1F6192CFEnumConnections_AddRef(interface_from_unknown(me));
}

static uint32_t ECOCALLMETHOD unknown_release(IEcoUnknown* me)
{
    return CEcoLab1_1F6192CFEnumConnections_Release(interface_from_unknown(me));
}

static IEcoUnknownVTbl unknown_table = {unknown_query, unknown_addref, unknown_release};

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CFEnumConnections_Next(IEcoEnumConnectionsPtr_t me, uint32_t cConnections, struct EcoConnectionData* rgcd, uint32_t* pcFetched) {
    CEcoLab1_1F6192CFEnumConnections* pCMe = (CEcoLab1_1F6192CFEnumConnections*)me;
    EcoConnectionData* pCD;
    uint32_t count = 0;

    if (pcFetched != 0) *pcFetched = 0;
    if (me == 0 || (rgcd == 0 && cConnections != 0) || (pcFetched == 0 && cConnections > 1)) {
        return ERR_ECO_POINTER;
    }
    while (pCMe->m_cIndex < pCMe->m_pSinkList->pVTbl->Count(pCMe->m_pSinkList) && count < cConnections) {
        pCD = (EcoConnectionData*)pCMe->m_pSinkList->pVTbl->Item(pCMe->m_pSinkList, pCMe->m_cIndex);
        pCD->pUnk->pVTbl->AddRef(pCD->pUnk);
        rgcd[count].pUnk = pCD->pUnk;
        rgcd[count].cCookie = pCD->cCookie;
        count++;
        pCMe->m_cIndex++;
    }
    if (pcFetched != 0) *pcFetched = count;
    return count == cConnections ? ERR_ECO_SUCCESS : ECO_ENUM_END;
}

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CFEnumConnections_Skip(IEcoEnumConnectionsPtr_t me, uint32_t cConnections) {
    CEcoLab1_1F6192CFEnumConnections* pCMe = (CEcoLab1_1F6192CFEnumConnections*)me;
    uint32_t count = 0;

    if (me == 0) return ERR_ECO_POINTER;
    while (pCMe->m_cIndex < pCMe->m_pSinkList->pVTbl->Count(pCMe->m_pSinkList) && count < cConnections) {
        count++;
        pCMe->m_cIndex++;
    }
    return count == cConnections ? ERR_ECO_SUCCESS : ECO_ENUM_END;
}

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CFEnumConnections_Reset(IEcoEnumConnectionsPtr_t me) {
    CEcoLab1_1F6192CFEnumConnections* pCMe = (CEcoLab1_1F6192CFEnumConnections*)me;

    if (me == 0 ) {
        return ERR_ECO_POINTER;
    }
    pCMe->m_cIndex = 0;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CFEnumConnections_Clone(IEcoEnumConnectionsPtr_t me, struct IEcoEnumConnections** ppEnum) {
    CEcoLab1_1F6192CFEnumConnections* pCMe = (CEcoLab1_1F6192CFEnumConnections*)me;
    CEcoLab1_1F6192CFEnumConnections* pCObj;
    IEcoUnknown* pIUnkSystem = 0;
    int16_t result;

    if (ppEnum == 0) return ERR_ECO_POINTER;
    *ppEnum = 0;
    if (me == 0) return ERR_ECO_POINTER;
    pCObj = (CEcoLab1_1F6192CFEnumConnections*)pCMe->m_pIMem->pVTbl->Alloc(pCMe->m_pIMem, sizeof(CEcoLab1_1F6192CFEnumConnections));
    if (pCObj == 0) return ERR_ECO_OUTOFMEMORY;
    pCMe->m_pIMem->pVTbl->Copy(pCMe->m_pIMem, pCObj, (void*)&g_xCEcoLab1_1F6192CFEnumConnections, sizeof(*pCObj));
    pCObj->m_pIMem = pCMe->m_pIMem;
    pCObj->m_pIMem->pVTbl->AddRef(pCObj->m_pIMem);
    result = pCMe->m_pISys->pVTbl->QueryInterface(pCMe->m_pISys, &IID_IEcoUnknown, (void**)&pIUnkSystem);
    if (result == 0 && pIUnkSystem == 0) result = ERR_ECO_NOSYSTEM;
    if (result == 0) result = pCObj->Create(pCObj, pIUnkSystem);
    if (result == 0) result = pCObj->Init(pCObj, pIUnkSystem, pCMe->m_pSinkList);
    if (pIUnkSystem != 0) pIUnkSystem->pVTbl->Release(pIUnkSystem);
    if (result != 0) {
        pCObj->Delete(pCObj);
        return result;
    }
    pCObj->m_cIndex = pCMe->m_cIndex;
    *ppEnum = (IEcoEnumConnections*)pCObj;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD initCEcoLab1_1F6192CFEnumConnections(CEcoLab1_1F6192CFEnumConnectionsPtr_t me, IEcoUnknownPtr_t pIUnkSystem, IEcoList1* pIList) {
    CEcoLab1_1F6192CFEnumConnections* pCMe = (CEcoLab1_1F6192CFEnumConnections*)me;
    IEcoInterfaceBus1* pIBus = 0;
    int16_t result;
    EcoConnectionData* pCD;
    EcoConnectionData* pNewCD;
    uint32_t indx;
    uint32_t count;

    if (me == 0 || pIUnkSystem == 0 || pIList == 0) return ERR_ECO_POINTER;
    result = pIUnkSystem->pVTbl->QueryInterface(pIUnkSystem, &GID_IEcoSystem, (void**)&pCMe->m_pISys);
    if (result != 0) return result;
    if (pCMe->m_pISys == 0) return ERR_ECO_NOSYSTEM;
    result = pCMe->m_pISys->pVTbl->QueryInterface(pCMe->m_pISys, &IID_IEcoInterfaceBus1, (void**)&pIBus);
    if (result != 0) return result;
    if (pIBus == 0) return ERR_ECO_NOBUS;
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoList1, 0, &IID_IEcoList1, (void**)&pCMe->m_pSinkList);
    pIBus->pVTbl->Release(pIBus);
    if (result != 0) return result;
    if (pCMe->m_pSinkList == 0) return ERR_ECO_COMPONENT_NOTFOUND;
    count = pIList->pVTbl->Count(pIList);
    for (indx = 0; indx < count; indx++) {
        pNewCD = (EcoConnectionData*)pCMe->m_pIMem->pVTbl->Alloc(pCMe->m_pIMem, sizeof(EcoConnectionData));
        if (pNewCD == 0) return ERR_ECO_OUTOFMEMORY;
        if (pIList->pVTbl->Count(pIList) != count) {
            pCMe->m_pIMem->pVTbl->Free(pCMe->m_pIMem, pNewCD);
            return ERR_ECO_FAIL;
        }
        pCD = (EcoConnectionData*)pIList->pVTbl->Item(pIList, indx);
        *pNewCD = *pCD;
        pNewCD->pUnk->pVTbl->AddRef(pNewCD->pUnk);
        pCMe->m_pSinkList->pVTbl->Add(pCMe->m_pSinkList, pNewCD);
        if (pCMe->m_pSinkList->pVTbl->Count(pCMe->m_pSinkList) == indx) {
            pNewCD->pUnk->pVTbl->Release(pNewCD->pUnk);
            pCMe->m_pIMem->pVTbl->Free(pCMe->m_pIMem, pNewCD);
            return ERR_ECO_OUTOFMEMORY;
        }
    }
    pCMe->m_cIndex = 0;
    return pIList->pVTbl->Count(pIList) == count ? ERR_ECO_SUCCESS : ERR_ECO_FAIL;
}

static int16_t ECOCALLMETHOD createCEcoLab1_1F6192CFEnumConnections(CEcoLab1_1F6192CFEnumConnections* pCMe, IEcoUnknown* pIUnkSystem) {
    if (pCMe == 0 || pIUnkSystem == 0) return ERR_ECO_POINTER;
    return ERR_ECO_SUCCESS;
}

static void ECOCALLMETHOD deleteCEcoLab1_1F6192CFEnumConnections(CEcoLab1_1F6192CFEnumConnections* pCMe) {
    IEcoMemoryAllocator1* pIMem = pCMe->m_pIMem;
    uint32_t indx;
    EcoConnectionData* pCD;

    if (pCMe->m_pSinkList != 0) {
        for (indx = 0; indx < pCMe->m_pSinkList->pVTbl->Count(pCMe->m_pSinkList); indx++) {
            pCD = (EcoConnectionData*)pCMe->m_pSinkList->pVTbl->Item(pCMe->m_pSinkList, indx);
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

IEcoEnumConnectionsVTbl g_x0000000200000000C000000000000046VTblECP_1F6192CF = {
    CEcoLab1_1F6192CFEnumConnections_QueryInterface,
    CEcoLab1_1F6192CFEnumConnections_AddRef,
    CEcoLab1_1F6192CFEnumConnections_Release,
    CEcoLab1_1F6192CFEnumConnections_Next,
    CEcoLab1_1F6192CFEnumConnections_Skip,
    CEcoLab1_1F6192CFEnumConnections_Reset,
    CEcoLab1_1F6192CFEnumConnections_Clone
};

const CEcoLab1_1F6192CFEnumConnections g_xCEcoLab1_1F6192CFEnumConnections = {
    &g_x0000000200000000C000000000000046VTblECP_1F6192CF,
    initCEcoLab1_1F6192CFEnumConnections,
    createCEcoLab1_1F6192CFEnumConnections,
    deleteCEcoLab1_1F6192CFEnumConnections,
    1, 0, 0, 0, 0,
    {&unknown_table}
};
