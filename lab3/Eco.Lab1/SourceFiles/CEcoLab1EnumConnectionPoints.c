#include <stddef.h>
#include "IEcoInterfaceBus1.h"
#include "IEcoLab1Events.h"
#include "CEcoLab1EnumConnectionPoints.h"

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CFEnumConnectionPoints_QueryInterface(IEcoEnumConnectionPointsPtr_t me, const UGUID* riid, void** ppv) {
    CEcoLab1_1F6192CFEnumConnectionPoints* pCMe = (CEcoLab1_1F6192CFEnumConnectionPoints*)me;

    if (ppv == 0) return ERR_ECO_POINTER;
    *ppv = 0;
    if (me == 0 || riid == 0) return ERR_ECO_POINTER;
    if (pCMe->m_cRef == 0) return ERR_ECO_FAIL;
    if (IsEqualUGUID(riid, &IID_IEcoUnknown)) *ppv = &pCMe->identity;
    else if (IsEqualUGUID(riid, &IID_IEcoEnumConnectionPoints)) *ppv = me;
    else return ERR_ECO_NOINTERFACE;
    me->pVTbl->AddRef(me);
    return ERR_ECO_SUCCESS;
}

static uint32_t ECOCALLMETHOD CEcoLab1_1F6192CFEnumConnectionPoints_AddRef(IEcoEnumConnectionPointsPtr_t me) {
    CEcoLab1_1F6192CFEnumConnectionPoints* pCMe = (CEcoLab1_1F6192CFEnumConnectionPoints*)me;

    if (me == 0 || pCMe->m_cRef == 0) {
        return 0;
    }
    return ++pCMe->m_cRef;
}

static uint32_t ECOCALLMETHOD CEcoLab1_1F6192CFEnumConnectionPoints_Release(IEcoEnumConnectionPointsPtr_t me) {
    CEcoLab1_1F6192CFEnumConnectionPoints* pCMe = (CEcoLab1_1F6192CFEnumConnectionPoints*)me;

    if (me == 0 || pCMe->m_cRef == 0) return 0;
    --pCMe->m_cRef;
    if (pCMe->m_cRef == 0) {
        pCMe->Delete(pCMe);
        return 0;
    }
    return pCMe->m_cRef;
}

static IEcoEnumConnectionPoints* interface_from_unknown(IEcoUnknown* me)
{
    return me ? (IEcoEnumConnectionPoints*)((char*)me - offsetof(CEcoLab1_1F6192CFEnumConnectionPoints, identity)) : 0;
}

static int16_t ECOCALLMETHOD unknown_query(IEcoUnknown* me, const UGUID* riid, void** ppv)
{
    return CEcoLab1_1F6192CFEnumConnectionPoints_QueryInterface(interface_from_unknown(me), riid, ppv);
}

static uint32_t ECOCALLMETHOD unknown_addref(IEcoUnknown* me)
{
    return CEcoLab1_1F6192CFEnumConnectionPoints_AddRef(interface_from_unknown(me));
}

static uint32_t ECOCALLMETHOD unknown_release(IEcoUnknown* me)
{
    return CEcoLab1_1F6192CFEnumConnectionPoints_Release(interface_from_unknown(me));
}

static IEcoUnknownVTbl unknown_table = {unknown_query, unknown_addref, unknown_release};

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CFEnumConnectionPoints_Next(IEcoEnumConnectionPointsPtr_t me, uint32_t cConnections, struct IEcoConnectionPoint** ppCP, uint32_t* pcFetched) {
    CEcoLab1_1F6192CFEnumConnectionPoints* pCMe = (CEcoLab1_1F6192CFEnumConnectionPoints*)me;
    IEcoConnectionPoint* pCP;
    uint32_t count = 0;

    if (pcFetched != 0) *pcFetched = 0;
    if (me == 0 || (ppCP == 0 && cConnections != 0) || (pcFetched == 0 && cConnections > 1)) {
        return ERR_ECO_POINTER;
    }
    while (pCMe->m_cIndex < pCMe->m_List->pVTbl->Count(pCMe->m_List) && count < cConnections) {
        pCP = (IEcoConnectionPoint*)pCMe->m_List->pVTbl->Item(pCMe->m_List, pCMe->m_cIndex);
        ppCP[count] = pCP;
        pCP->pVTbl->AddRef(pCP);
        count++;
        pCMe->m_cIndex++;
    }
    if (pcFetched != 0) *pcFetched = count;
    return count == cConnections ? ERR_ECO_SUCCESS : ECO_ENUM_END;
}

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CFEnumConnectionPoints_Skip(IEcoEnumConnectionPointsPtr_t me, uint32_t cConnections) {
    CEcoLab1_1F6192CFEnumConnectionPoints* pCMe = (CEcoLab1_1F6192CFEnumConnectionPoints*)me;
    uint32_t count = 0;

    if (me == 0) return ERR_ECO_POINTER;
    while (pCMe->m_cIndex < pCMe->m_List->pVTbl->Count(pCMe->m_List) && count < cConnections) {
        count++;
        pCMe->m_cIndex++;
    }
    return count == cConnections ? ERR_ECO_SUCCESS : ECO_ENUM_END;
}

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CFEnumConnectionPoints_Reset(IEcoEnumConnectionPointsPtr_t me) {
    CEcoLab1_1F6192CFEnumConnectionPoints* pCMe = (CEcoLab1_1F6192CFEnumConnectionPoints*)me;

    if (me == 0 ) {
        return ERR_ECO_POINTER;
    }
    pCMe->m_cIndex = 0;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CFEnumConnectionPoints_Clone(IEcoEnumConnectionPointsPtr_t me, struct IEcoEnumConnectionPoints** ppEnum) {
    CEcoLab1_1F6192CFEnumConnectionPoints* pCMe = (CEcoLab1_1F6192CFEnumConnectionPoints*)me;
    CEcoLab1_1F6192CFEnumConnectionPoints* pCObj;
    IEcoUnknown* pIUnkSystem = 0;
    int16_t result;

    if (ppEnum == 0) return ERR_ECO_POINTER;
    *ppEnum = 0;
    if (me == 0) return ERR_ECO_POINTER;
    pCObj = (CEcoLab1_1F6192CFEnumConnectionPoints*)pCMe->m_pIMem->pVTbl->Alloc(pCMe->m_pIMem, sizeof(CEcoLab1_1F6192CFEnumConnectionPoints));
    if (pCObj == 0) return ERR_ECO_OUTOFMEMORY;
    pCMe->m_pIMem->pVTbl->Copy(pCMe->m_pIMem, pCObj, (void*)&g_xCEcoLab1_1F6192CFEnumConnectionPoints, sizeof(*pCObj));
    pCObj->m_pIMem = pCMe->m_pIMem;
    pCObj->m_pIMem->pVTbl->AddRef(pCObj->m_pIMem);
    result = pCMe->m_pISys->pVTbl->QueryInterface(pCMe->m_pISys, &IID_IEcoUnknown, (void**)&pIUnkSystem);
    if (result == 0 && pIUnkSystem == 0) result = ERR_ECO_NOSYSTEM;
    if (result == 0) result = pCObj->Create(pCObj, pIUnkSystem);
    if (result == 0) result = pCObj->Init(pCObj, pIUnkSystem, (IEcoConnectionPoint*)pCMe->m_List->pVTbl->Item(pCMe->m_List, 0));
    if (pIUnkSystem != 0) pIUnkSystem->pVTbl->Release(pIUnkSystem);
    if (result != 0) {
        pCObj->Delete(pCObj);
        return result;
    }
    pCObj->m_cIndex = pCMe->m_cIndex;
    *ppEnum = (IEcoEnumConnectionPoints*)pCObj;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD initCEcoLab1_1F6192CFEnumConnectionPoints(CEcoLab1_1F6192CFEnumConnectionPointsPtr_t pCMe, IEcoUnknownPtr_t pIUnkSystem, struct IEcoConnectionPoint* pCP) {
    IEcoInterfaceBus1* pIBus = 0;
    int16_t result;

    if (pCMe == 0 || pIUnkSystem == 0 || pCP == 0) return ERR_ECO_POINTER;
    result = pIUnkSystem->pVTbl->QueryInterface(pIUnkSystem, &GID_IEcoSystem, (void**)&pCMe->m_pISys);
    if (result != 0) return result;
    if (pCMe->m_pISys == 0) return ERR_ECO_NOSYSTEM;
    result = pCMe->m_pISys->pVTbl->QueryInterface(pCMe->m_pISys, &IID_IEcoInterfaceBus1, (void**)&pIBus);
    if (result != 0) return result;
    if (pIBus == 0) return ERR_ECO_NOBUS;
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoList1, 0, &IID_IEcoList1, (void**)&pCMe->m_List);
    pIBus->pVTbl->Release(pIBus);
    if (result != 0) return result;
    if (pCMe->m_List == 0) return ERR_ECO_COMPONENT_NOTFOUND;
    pCMe->m_List->pVTbl->Add(pCMe->m_List, pCP);
    if (pCMe->m_List->pVTbl->Count(pCMe->m_List) == 0) return ERR_ECO_OUTOFMEMORY;
    pCP->pVTbl->AddRef(pCP);
    pCMe->m_cIndex = 0;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD createCEcoLab1_1F6192CFEnumConnectionPoints(CEcoLab1_1F6192CFEnumConnectionPointsPtr_t pCMe, IEcoUnknown* pIUnkSystem) {
    if (pCMe == 0 || pIUnkSystem == 0) return ERR_ECO_POINTER;
    return ERR_ECO_SUCCESS;
}

static void ECOCALLMETHOD deleteCEcoLab1_1F6192CFEnumConnectionPoints(CEcoLab1_1F6192CFEnumConnectionPointsPtr_t pCMe) {
    IEcoMemoryAllocator1* pIMem = pCMe->m_pIMem;
    IEcoConnectionPoint* pCP;

    if (pCMe->m_List != 0) {
        if (pCMe->m_List->pVTbl->Count(pCMe->m_List) != 0) {
            pCP = (IEcoConnectionPoint*)pCMe->m_List->pVTbl->Item(pCMe->m_List, 0);
            pCP->pVTbl->Release(pCP);
        }
        pCMe->m_List->pVTbl->Release(pCMe->m_List);
    }
    if (pCMe->m_pISys != 0) pCMe->m_pISys->pVTbl->Release(pCMe->m_pISys);
    pIMem->pVTbl->Free(pIMem, pCMe);
    pIMem->pVTbl->Release(pIMem);
}

IEcoEnumConnectionPointsVTbl g_x0000000400000000C000000000000046VTblECP_1F6192CF = {
    CEcoLab1_1F6192CFEnumConnectionPoints_QueryInterface,
    CEcoLab1_1F6192CFEnumConnectionPoints_AddRef,
    CEcoLab1_1F6192CFEnumConnectionPoints_Release,
    CEcoLab1_1F6192CFEnumConnectionPoints_Next,
    CEcoLab1_1F6192CFEnumConnectionPoints_Skip,
    CEcoLab1_1F6192CFEnumConnectionPoints_Reset,
    CEcoLab1_1F6192CFEnumConnectionPoints_Clone
};

const CEcoLab1_1F6192CFEnumConnectionPoints g_xCEcoLab1_1F6192CFEnumConnectionPoints = {
    &g_x0000000400000000C000000000000046VTblECP_1F6192CF,
    initCEcoLab1_1F6192CFEnumConnectionPoints,
    createCEcoLab1_1F6192CFEnumConnectionPoints,
    deleteCEcoLab1_1F6192CFEnumConnectionPoints,
    0, 0, 0, 1, 0,
    {&unknown_table}
};
