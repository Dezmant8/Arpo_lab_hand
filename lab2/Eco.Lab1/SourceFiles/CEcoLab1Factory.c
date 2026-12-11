#include "IEcoSystem1.h"
#include "IEcoInterfaceBus1.h"
#include "IEcoInterfaceBus1MemExt.h"

#include "CEcoLab1.h"
#include "CEcoLab1Factory.h"

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CFFactory_QueryInterface(IEcoComponentFactory* me, const UGUID* riid, void** ppv) {
    CEcoLab1_1F6192CFFactory* pCMe = (CEcoLab1_1F6192CFFactory*)me;
    if (ppv == 0) return ERR_ECO_POINTER;
    *ppv = 0;
    if (me == 0 || riid == 0) return ERR_ECO_POINTER;
    if (IsEqualUGUID(riid, &IID_IEcoUnknown)) *ppv = &pCMe->identity;
    else if (IsEqualUGUID(riid, &IID_IEcoComponentFactory)) *ppv = me;
    else return ERR_ECO_NOINTERFACE;
    me->pVTbl->AddRef(me);
    return ERR_ECO_SUCCESS;
}

static uint32_t ECOCALLMETHOD CEcoLab1_1F6192CFFactory_AddRef( IEcoComponentFactory* me) {
    CEcoLab1_1F6192CFFactory* pCMe = (CEcoLab1_1F6192CFFactory*)me;

    if (me == 0 ) {
        return 0;
    }

    return ++pCMe->m_cRef;
}

static uint32_t ECOCALLMETHOD CEcoLab1_1F6192CFFactory_Release( IEcoComponentFactory* me) {
    CEcoLab1_1F6192CFFactory* pCMe = (CEcoLab1_1F6192CFFactory*)me;

    if (me == 0 ) {
        return 0;
    }

    if (pCMe->m_cRef != 0) --pCMe->m_cRef;

    if ( pCMe->m_cRef == 0 ) {
        return 0;
    }
    return pCMe->m_cRef;
}

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CFFactory_Init( struct IEcoComponentFactory* me,  struct IEcoUnknown *pIUnkSystem,  void* pv) {
    /* Alloc initializes the instance before returning its interface. */
    (void)pv;
    if (me == 0 || pIUnkSystem == 0) return ERR_ECO_POINTER;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD CEcoLab1_1F6192CFFactory_Alloc( struct IEcoComponentFactory* me,  struct IEcoUnknown *pISystem,  struct IEcoUnknown *pIUnknownOuter, const UGUID* riid, void** ppv) {
    IEcoSystem1* pISys = 0;
    IEcoInterfaceBus1* pIBus = 0;
    IEcoInterfaceBus1MemExt* pIMemExt = 0;
    IEcoMemoryAllocator1* pIMem = 0;
    const UGUID* rcid = &CID_EcoMemoryManager1;
    CEcoLab1_1F6192CF* pCObj;
    IEcoUnknown* pIUnk;
    int16_t result;

    if (ppv == 0) return ERR_ECO_POINTER;
    *ppv = 0;
    if (me == 0 || pISystem == 0 || riid == 0) return ERR_ECO_POINTER;
    if (pIUnknownOuter != 0 && !IsEqualUGUID(riid, &IID_IEcoUnknown)) return ERR_ECO_NOAGGREGATION;
    result = pISystem->pVTbl->QueryInterface(pISystem, &GID_IEcoSystem, (void**)&pISys);
    if (result != 0) goto cleanup;
    if (pISys == 0) {
        result = ERR_ECO_NOSYSTEM;
        goto cleanup;
    }
    result = pISys->pVTbl->QueryInterface(pISys, &IID_IEcoInterfaceBus1, (void**)&pIBus);
    if (result != 0) goto cleanup;
    if (pIBus == 0) {
        result = ERR_ECO_NOBUS;
        goto cleanup;
    }
    result = pIBus->pVTbl->QueryInterface(pIBus, &IID_IEcoInterfaceBus1MemExt, (void**)&pIMemExt);
    if (result == 0 && pIMemExt != 0) rcid = pIMemExt->pVTbl->get_Manager(pIMemExt);
    else if (result == 0) { result = ERR_ECO_GET_MEMORY_ALLOCATOR; goto cleanup; }
    else if (result != ERR_ECO_NOINTERFACE) goto cleanup;
    if (rcid == 0) {
        result = ERR_ECO_GET_MEMORY_ALLOCATOR;
        goto cleanup;
    }
    result = pIBus->pVTbl->QueryComponent(pIBus, rcid, 0, &IID_IEcoMemoryAllocator1,
        (void**)&pIMem);
    if (result != 0) goto cleanup;
    if (pIMem == 0) { result = ERR_ECO_GET_MEMORY_ALLOCATOR; goto cleanup; }
    pCObj = (CEcoLab1_1F6192CF*)pIMem->pVTbl->Alloc(pIMem, sizeof(*pCObj));
    if (pCObj == 0) {
        result = ERR_ECO_OUTOFMEMORY;
        goto cleanup;
    }
    pIMem->pVTbl->Copy(pIMem, pCObj, (void*)&g_xCEcoLab1_1F6192CF, sizeof(*pCObj));
    pCObj->m_pIMem = pIMem;
    pCObj->m_pISys = pISys;
    pIMem = 0;
    pISys = 0;
    result = pCObj->Create(pCObj, pISystem, pIUnknownOuter);
    if (result == 0) result = pCObj->Init(pCObj, pISystem);
    pIUnk = (IEcoUnknown*)&pCObj->m_pVTblINondelegatingUnk;
    if (result == 0) result = pIUnk->pVTbl->QueryInterface(pIUnk, riid, ppv);
    pIUnk->pVTbl->Release(pIUnk);

cleanup:
    if (pIMemExt != 0) pIMemExt->pVTbl->Release(pIMemExt);
    if (pIBus != 0) pIBus->pVTbl->Release(pIBus);
    if (pIMem != 0) pIMem->pVTbl->Release(pIMem);
    if (pISys != 0) pISys->pVTbl->Release(pISys);
    return result;
}

static char_t* ECOCALLMETHOD CEcoLab1_1F6192CFFactory_get_Name( struct IEcoComponentFactory* me) {
    CEcoLab1_1F6192CFFactory* pCMe = (CEcoLab1_1F6192CFFactory*)me;

    if (me == 0 ) {
        return 0;
    }

    return pCMe->m_Name;
}

static char_t* ECOCALLMETHOD CEcoLab1_1F6192CFFactory_get_Version( struct IEcoComponentFactory* me) {
    CEcoLab1_1F6192CFFactory* pCMe = (CEcoLab1_1F6192CFFactory*)me;

    if (me == 0 ) {
        return 0;
    }

    return pCMe->m_Version;
}

static char_t* ECOCALLMETHOD CEcoLab1_1F6192CFFactory_get_Manufacturer( struct IEcoComponentFactory* me) {
    CEcoLab1_1F6192CFFactory* pCMe = (CEcoLab1_1F6192CFFactory*)me;

    if (me == 0 ) {
        return 0;
    }

    return pCMe->m_Manufacturer;
}

static IEcoComponentFactory* factory_from_unknown(IEcoUnknown* me)
{
    return me ? (IEcoComponentFactory*)((char*)me - offsetof(CEcoLab1_1F6192CFFactory, identity)) : 0;
}

static int16_t ECOCALLMETHOD unknown_query(IEcoUnknown* me, const UGUID* riid, void** ppv)
{
    return CEcoLab1_1F6192CFFactory_QueryInterface(factory_from_unknown(me), riid, ppv);
}

static uint32_t ECOCALLMETHOD unknown_addref(IEcoUnknown* me)
{
    return CEcoLab1_1F6192CFFactory_AddRef(factory_from_unknown(me));
}

static uint32_t ECOCALLMETHOD unknown_release(IEcoUnknown* me)
{
    return CEcoLab1_1F6192CFFactory_Release(factory_from_unknown(me));
}

static IEcoUnknownVTbl unknown_table = {unknown_query, unknown_addref, unknown_release};

IEcoComponentFactoryVTbl g_x7DCE6311C35A5497A9FCE0931F6192CFFactoryVTbl = {
    CEcoLab1_1F6192CFFactory_QueryInterface,
    CEcoLab1_1F6192CFFactory_AddRef,
    CEcoLab1_1F6192CFFactory_Release,
    CEcoLab1_1F6192CFFactory_Alloc,
    CEcoLab1_1F6192CFFactory_Init,
    CEcoLab1_1F6192CFFactory_get_Name,
    CEcoLab1_1F6192CFFactory_get_Version,
    CEcoLab1_1F6192CFFactory_get_Manufacturer
};

CEcoLab1_1F6192CFFactory g_x7DCE6311C35A5497A9FCE0931F6192CFFactory = {
    &g_x7DCE6311C35A5497A9FCE0931F6192CFFactoryVTbl,
    {&unknown_table},
    0,
    "Eco.Lab1",
    "1.0.0",
    "ARPO"
};

#ifdef ECO_DLL
ECO_EXPORT IEcoComponentFactory* ECOCALLMETHOD GetIEcoComponentFactoryPtr(void) {
    return (IEcoComponentFactory*)&g_x7DCE6311C35A5497A9FCE0931F6192CFFactory;
}
#elif defined(ECO_LIB)
IEcoComponentFactory* GetIEcoComponentFactoryPtr_7DCE6311C35A5497A9FCE0931F6192CF = (IEcoComponentFactory*)&g_x7DCE6311C35A5497A9FCE0931F6192CFFactory;
#endif
