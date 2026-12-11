#include "CEcoLab2.h"

#include "IdEcoLab1.h"
#include "IdEcoCalculatorE.h"

#define INSTANCE(me, field) ((CEcoLab2_07CA864B*)((char*)(me) - offsetof(CEcoLab2_07CA864B, field)))

static int16_t ECOCALLMETHOD CEcoLab2_07CA864B_QueryInterface(IEcoLab2Ptr_t me, const UGUID* riid, void** ppv) {
    CEcoLab2_07CA864B* pCMe = (CEcoLab2_07CA864B*)me;
    IEcoUnknown* pIUnk;

    if (ppv != 0) *ppv = 0;
    if (me == 0 || riid == 0 || ppv == 0) {
        return ERR_ECO_POINTER;
    }

    pIUnk = (IEcoUnknown*)&pCMe->m_pVTblINondelegatingUnk;
    return pIUnk->pVTbl->QueryInterface(pIUnk, riid, ppv);
}

static uint32_t ECOCALLMETHOD CEcoLab2_07CA864B_AddRef(IEcoLab2Ptr_t me) {
    CEcoLab2_07CA864B* pCMe = (CEcoLab2_07CA864B*)me;
    IEcoUnknown* pIUnk;

    if (me == 0) {
        return 0;
    }

    pIUnk = (IEcoUnknown*)&pCMe->m_pVTblINondelegatingUnk;
    return pIUnk->pVTbl->AddRef(pIUnk);
}

static uint32_t ECOCALLMETHOD CEcoLab2_07CA864B_Release(IEcoLab2Ptr_t me) {
    CEcoLab2_07CA864B* pCMe = (CEcoLab2_07CA864B*)me;
    IEcoUnknown* pIUnk;

    if (me == 0) {
        return 0;
    }

    pIUnk = (IEcoUnknown*)&pCMe->m_pVTblINondelegatingUnk;
    return pIUnk->pVTbl->Release(pIUnk);
}

static IEcoLab2VTbl g_x32A3BFB327A34F4A9AFD938286798A19VTbl_07CA864B = {
    CEcoLab2_07CA864B_QueryInterface,
    CEcoLab2_07CA864B_AddRef,
    CEcoLab2_07CA864B_Release
};

static int16_t ECOCALLMETHOD CEcoLab2_07CA864B_IEcoCalculatorX_QueryInterface(IEcoCalculatorXPtr_t me, const UGUID* riid, void** ppv) {
    CEcoLab2_07CA864B* pCMe;
    IEcoUnknown* pIUnk;

    if (ppv != 0) *ppv = 0;
    if (me == 0 || riid == 0 || ppv == 0) {
        return ERR_ECO_POINTER;
    }

    pCMe = INSTANCE(me, m_pVTblIX);
    pIUnk = (IEcoUnknown*)&pCMe->m_pVTblINondelegatingUnk;
    return pIUnk->pVTbl->QueryInterface(pIUnk, riid, ppv);
}

static uint32_t ECOCALLMETHOD CEcoLab2_07CA864B_IEcoCalculatorX_AddRef(IEcoCalculatorXPtr_t me) {
    CEcoLab2_07CA864B* pCMe;
    IEcoUnknown* pIUnk;

    if (me == 0) {
        return 0;
    }

    pCMe = INSTANCE(me, m_pVTblIX);
    pIUnk = (IEcoUnknown*)&pCMe->m_pVTblINondelegatingUnk;
    return pIUnk->pVTbl->AddRef(pIUnk);
}

static uint32_t ECOCALLMETHOD CEcoLab2_07CA864B_IEcoCalculatorX_Release(IEcoCalculatorXPtr_t me) {
    CEcoLab2_07CA864B* pCMe;
    IEcoUnknown* pIUnk;

    if (me == 0) {
        return 0;
    }

    pCMe = INSTANCE(me, m_pVTblIX);
    pIUnk = (IEcoUnknown*)&pCMe->m_pVTblINondelegatingUnk;
    return pIUnk->pVTbl->Release(pIUnk);
}

static int32_t ECOCALLMETHOD CEcoLab2_07CA864B_Addition(IEcoCalculatorXPtr_t me,
    int16_t a, int16_t b)
{
    CEcoLab2_07CA864B* pCMe;

    if (me == 0) {
        return 0;
    }
    pCMe = INSTANCE(me, m_pVTblIX);
    return pCMe->m_pIX->pVTbl->Addition(pCMe->m_pIX, a, b);
}

static int16_t ECOCALLMETHOD CEcoLab2_07CA864B_Subtraction(IEcoCalculatorXPtr_t me,
    int16_t a, int16_t b)
{
    CEcoLab2_07CA864B* pCMe;

    if (me == 0) {
        return 0;
    }
    pCMe = INSTANCE(me, m_pVTblIX);
    return pCMe->m_pIX->pVTbl->Subtraction(pCMe->m_pIX, a, b);
}

static IEcoCalculatorXVTbl g_x9322111622484742AE0682819447843DVTbl_07CA864B = {
    CEcoLab2_07CA864B_IEcoCalculatorX_QueryInterface,
    CEcoLab2_07CA864B_IEcoCalculatorX_AddRef,
    CEcoLab2_07CA864B_IEcoCalculatorX_Release,
    CEcoLab2_07CA864B_Addition,
    CEcoLab2_07CA864B_Subtraction
};

static int16_t ECOCALLMETHOD CEcoLab2_07CA864B_IEcoCalculatorY_QueryInterface(IEcoCalculatorYPtr_t me, const UGUID* riid, void** ppv) {
    CEcoLab2_07CA864B* pCMe;
    IEcoUnknown* pIUnk;

    if (ppv != 0) *ppv = 0;
    if (me == 0 || riid == 0 || ppv == 0) {
        return ERR_ECO_POINTER;
    }

    pCMe = INSTANCE(me, m_pVTblIY);
    pIUnk = (IEcoUnknown*)&pCMe->m_pVTblINondelegatingUnk;
    return pIUnk->pVTbl->QueryInterface(pIUnk, riid, ppv);
}

static uint32_t ECOCALLMETHOD CEcoLab2_07CA864B_IEcoCalculatorY_AddRef(IEcoCalculatorYPtr_t me) {
    CEcoLab2_07CA864B* pCMe;
    IEcoUnknown* pIUnk;

    if (me == 0) {
        return 0;
    }

    pCMe = INSTANCE(me, m_pVTblIY);
    pIUnk = (IEcoUnknown*)&pCMe->m_pVTblINondelegatingUnk;
    return pIUnk->pVTbl->AddRef(pIUnk);
}

static uint32_t ECOCALLMETHOD CEcoLab2_07CA864B_IEcoCalculatorY_Release(IEcoCalculatorYPtr_t me) {
    CEcoLab2_07CA864B* pCMe;
    IEcoUnknown* pIUnk;

    if (me == 0) {
        return 0;
    }

    pCMe = INSTANCE(me, m_pVTblIY);
    pIUnk = (IEcoUnknown*)&pCMe->m_pVTblINondelegatingUnk;
    return pIUnk->pVTbl->Release(pIUnk);
}

static int32_t ECOCALLMETHOD CEcoLab2_07CA864B_Multiplication(IEcoCalculatorYPtr_t me,
    int16_t a, int16_t b)
{
    CEcoLab2_07CA864B* pCMe;

    if (me == 0) {
        return 0;
    }
    pCMe = INSTANCE(me, m_pVTblIY);
    return pCMe->m_pIY->pVTbl->Multiplication(pCMe->m_pIY, a, b);
}

static int16_t ECOCALLMETHOD CEcoLab2_07CA864B_Division(IEcoCalculatorYPtr_t me,
    int16_t a, int16_t b)
{
    CEcoLab2_07CA864B* pCMe;

    if (me == 0) {
        return 0;
    }
    pCMe = INSTANCE(me, m_pVTblIY);
    return pCMe->m_pIY->pVTbl->Division(pCMe->m_pIY, a, b);
}

static IEcoCalculatorYVTbl g_xBD6414C29096423EA90C04D77AFD1CADVTbl_07CA864B = {
    CEcoLab2_07CA864B_IEcoCalculatorY_QueryInterface,
    CEcoLab2_07CA864B_IEcoCalculatorY_AddRef,
    CEcoLab2_07CA864B_IEcoCalculatorY_Release,
    CEcoLab2_07CA864B_Multiplication,
    CEcoLab2_07CA864B_Division
};

static uint32_t ECOCALLMETHOD CEcoLab2_07CA864B_NondelegatingAddRef(IEcoUnknown* me)
{
    CEcoLab2_07CA864B* pCMe;
    if (me == 0) return 0;
    pCMe = INSTANCE(me, m_pVTblINondelegatingUnk);
    return pCMe->m_cRef ? ++pCMe->m_cRef : 0;
}

static uint32_t ECOCALLMETHOD CEcoLab2_07CA864B_NondelegatingRelease(IEcoUnknown* me)
{
    CEcoLab2_07CA864B* pCMe;
    uint32_t remaining;
    if (me == 0) return 0;
    pCMe = INSTANCE(me, m_pVTblINondelegatingUnk);
    if (pCMe->m_cRef == 0) return 0;
    remaining = --pCMe->m_cRef;
    if (remaining == 0) pCMe->Delete(pCMe);
    return remaining;
}

static int16_t ECOCALLMETHOD CEcoLab2_07CA864B_NondelegatingQueryInterface(IEcoUnknown* me, const UGUID* riid, void** ppv)
{
    CEcoLab2_07CA864B* pCMe;

    if (ppv == 0) return ERR_ECO_POINTER;
    *ppv = 0;
    if (me == 0 || riid == 0) return ERR_ECO_POINTER;
    pCMe = INSTANCE(me, m_pVTblINondelegatingUnk);
    if (pCMe->m_cRef == 0) return ERR_ECO_FAIL;
    if (IsEqualUGUID(riid, &IID_IEcoUnknown)) {
        *ppv = me;
        CEcoLab2_07CA864B_NondelegatingAddRef(me);
        return ERR_ECO_SUCCESS;
    }
    if (IsEqualUGUID(riid, &IID_IEcoLab2)) *ppv = (IEcoLab2*)&pCMe->m_pVTblIEcoLab2;
    else if (IsEqualUGUID(riid, &IID_IEcoCalculatorX) && pCMe->m_pIX != 0) *ppv = (IEcoCalculatorX*)&pCMe->m_pVTblIX;
    else if (IsEqualUGUID(riid, &IID_IEcoCalculatorY) && pCMe->m_pIY != 0) *ppv = (IEcoCalculatorY*)&pCMe->m_pVTblIY;
    else if (pCMe->m_pIUnkInner != 0)
        return pCMe->m_pIUnkInner->pVTbl->QueryInterface(pCMe->m_pIUnkInner, riid, ppv);
    else return ERR_ECO_NOINTERFACE;
    CEcoLab2_07CA864B_NondelegatingAddRef(me);
    return ERR_ECO_SUCCESS;
}

static IEcoUnknownVTbl g_x000000000000000000000000000000AAVTblUnk_07CA864B = {
    CEcoLab2_07CA864B_NondelegatingQueryInterface,
    CEcoLab2_07CA864B_NondelegatingAddRef,
    CEcoLab2_07CA864B_NondelegatingRelease
};

static int16_t ECOCALLMETHOD createCEcoLab2_07CA864B(CEcoLab2_07CA864BPtr_t pCMe, IEcoUnknownPtr_t pIUnkSystem, IEcoUnknownPtr_t pIUnkOuter)
{
    if (pCMe == 0 || pIUnkSystem == 0) return ERR_ECO_POINTER;
    if (pIUnkOuter != 0) return ERR_ECO_NOAGGREGATION;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD initCEcoLab2_07CA864B(CEcoLab2_07CA864BPtr_t pCMe, IEcoUnknownPtr_t pIUnkSystem)
{
    IEcoInterfaceBus1* pIBus = 0;
    int16_t result;

    if (pCMe == 0 || pIUnkSystem == 0) return ERR_ECO_POINTER;
    result = pIUnkSystem->pVTbl->QueryInterface(pIUnkSystem, &IID_IEcoInterfaceBus1, (void**)&pIBus);
    if (result != 0) return result;
    if (pIBus == 0) return ERR_ECO_NOBUS;

    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoLab1,
        (IEcoUnknown*)&pCMe->m_pVTblINondelegatingUnk, &IID_IEcoUnknown, (void**)&pCMe->m_pIUnkInner);
    if (result != ERR_ECO_SUCCESS || pCMe->m_pIUnkInner == 0) {
        if (result == 0) result = ERR_ECO_FAIL;
        goto Release;
    }
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoCalculatorE, 0,
        &IID_IEcoCalculatorX, (void**)&pCMe->m_pIX);
    if (result == ERR_ECO_COMPONENT_NOTFOUND) {
        result = ERR_ECO_SUCCESS;
    }
    else if (result == ERR_ECO_SUCCESS && pCMe->m_pIX != 0) {
        result = pCMe->m_pIX->pVTbl->QueryInterface(pCMe->m_pIX,
            &IID_IEcoCalculatorY, (void**)&pCMe->m_pIY);
        if (result == 0 && pCMe->m_pIY == 0) result = ERR_ECO_FAIL;
    }
    else if (result == ERR_ECO_SUCCESS) {
        result = ERR_ECO_FAIL;
    }
Release:
    pIBus->pVTbl->Release(pIBus);
    return result;
}

static void ECOCALLMETHOD deleteCEcoLab2_07CA864B(CEcoLab2_07CA864BPtr_t pCMe)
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
const CEcoLab2_07CA864B g_xCEcoLab2_07CA864B = {
    &g_x32A3BFB327A34F4A9AFD938286798A19VTbl_07CA864B,
    &g_x000000000000000000000000000000AAVTblUnk_07CA864B,
    &g_x9322111622484742AE0682819447843DVTbl_07CA864B,
    &g_xBD6414C29096423EA90C04D77AFD1CADVTbl_07CA864B,
    initCEcoLab2_07CA864B,
    createCEcoLab2_07CA864B,
    deleteCEcoLab2_07CA864B,
    1, 0, 0, 0, 0, 0
};
