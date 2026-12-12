#include <stddef.h>
#include <stdio.h>
#include "CEcoLab1Sink.h"

static int16_t ECOCALLMETHOD CEcoLab1Sink_QueryInterface(struct IEcoLab1Events* me, const UGUID* riid, void** ppv) {
    CEcoLab1Sink* pCMe = (CEcoLab1Sink*)me;

    if (ppv == 0) return ERR_ECO_POINTER;
    *ppv = 0;
    if (me == 0 || riid == 0) return ERR_ECO_POINTER;
    if ( IsEqualUGUID(riid, &IID_IEcoLab1Events ) ) {
        *ppv = me;
        me->pVTbl->AddRef(me);
        return ERR_ECO_SUCCESS;
    }
    else if ( IsEqualUGUID(riid, &IID_IEcoUnknown ) ) {
        *ppv = &pCMe->unknown;
        me->pVTbl->AddRef(me);
        return ERR_ECO_SUCCESS;
    }

    return ERR_ECO_NOINTERFACE;
}

static uint32_t ECOCALLMETHOD CEcoLab1Sink_AddRef(struct IEcoLab1Events* me) {
    CEcoLab1Sink* pCMe = (CEcoLab1Sink*)me;

    if (me == 0 ) {
        return 0;
    }

    pCMe->m_cRef++;
    return pCMe->m_cRef;
}

static uint32_t ECOCALLMETHOD CEcoLab1Sink_Release(struct IEcoLab1Events* me) {
    CEcoLab1Sink* pCMe = (CEcoLab1Sink*)me;

    if (me == 0 ) {
        return 0;
    }

    --pCMe->m_cRef;

    if ( pCMe->m_cRef == 0 ) {
        deleteCEcoLab1Sink((IEcoLab1Events*)pCMe);
        return 0;
    }
    return pCMe->m_cRef;
}

static IEcoLab1Events* interface_from_unknown(IEcoUnknown* me)
{
    return me ? (IEcoLab1Events*)((char*)me - offsetof(CEcoLab1Sink, unknown)) : 0;
}

static int16_t ECOCALLMETHOD unknown_query(IEcoUnknown* me, const UGUID* riid, void** ppv)
{
    return CEcoLab1Sink_QueryInterface(interface_from_unknown(me), riid, ppv);
}

static uint32_t ECOCALLMETHOD unknown_addref(IEcoUnknown* me)
{
    return CEcoLab1Sink_AddRef(interface_from_unknown(me));
}

static uint32_t ECOCALLMETHOD unknown_release(IEcoUnknown* me)
{
    return CEcoLab1Sink_Release(interface_from_unknown(me));
}

static int16_t ECOCALLMETHOD CEcoLab1Sink_OnSortBegin(IEcoLab1Events* me, size_t count)
{
    CEcoLab1Sink* pCMe = (CEcoLab1Sink*)me;

    if (me == 0) return ERR_ECO_POINTER;
    pCMe->m_iStep = 0;
    printf("Sink %lu begin (%lu elements)\n", (unsigned long)pCMe->m_cCookie, (unsigned long)count);
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD CEcoLab1Sink_OnSortStage(IEcoLab1Events* me,
    uint32_t span, uint32_t stride, const uint32_t* order, uint32_t count)
{
    CEcoLab1Sink* pCMe = (CEcoLab1Sink*)me;
    uint32_t index;

    if (me == 0 || order == 0) return ERR_ECO_POINTER;
    ++pCMe->m_iStep;
    printf("Sink %lu step %lu (span=%lu, stride=%lu) indices:",
        (unsigned long)pCMe->m_cCookie, (unsigned long)pCMe->m_iStep,
        (unsigned long)span, (unsigned long)stride);
    for (index = 0; index < count; ++index) {
        if (order[index] == ECO_SORT_PADDING_INDEX) printf(" .");
        else printf(" %lu", (unsigned long)order[index]);
    }
    putchar('\n');
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD CEcoLab1Sink_OnSortEnd(IEcoLab1Events* me, int16_t status)
{
    CEcoLab1Sink* pCMe = (CEcoLab1Sink*)me;

    if (me == 0) return ERR_ECO_POINTER;
    printf("Sink %lu end (%d)\n", (unsigned long)pCMe->m_cCookie, (int)status);
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD CEcoLab1Sink_Advise(struct CEcoLab1Sink* me, IEcoSortAndSearch* pIEcoLab1)
{
    IEcoConnectionPointContainer* pCPC = 0;
    IEcoConnectionPoint* pCP = 0;
    int16_t result;

    if (me == 0 || pIEcoLab1 == 0) return ERR_ECO_POINTER;
    if (me->m_cCookie != 0) return ERR_ECO_FAIL;
    result = pIEcoLab1->pVTbl->QueryInterface(pIEcoLab1,
        &IID_IEcoConnectionPointContainer, (void**)&pCPC);
    if (result != 0 || pCPC == 0) return result != 0 ? result : ERR_ECO_NOINTERFACE;
    result = pCPC->pVTbl->FindConnectionPoint(pCPC, &IID_IEcoLab1Events, &pCP);
    pCPC->pVTbl->Release(pCPC);
    if (result != 0 || pCP == 0) return result != 0 ? result : ERR_ECO_NOINTERFACE;
    result = pCP->pVTbl->Advise(pCP, &me->unknown, &me->m_cCookie);
    pCP->pVTbl->Release(pCP);
    return result;
}

static int16_t ECOCALLMETHOD CEcoLab1Sink_Unadvise(struct CEcoLab1Sink* me, IEcoSortAndSearch* pIEcoLab1)
{
    IEcoConnectionPointContainer* pCPC = 0;
    IEcoConnectionPoint* pCP = 0;
    int16_t result;

    if (me == 0 || pIEcoLab1 == 0) return ERR_ECO_POINTER;
    if (me->m_cCookie == 0) return ERR_ECO_SUCCESS;
    result = pIEcoLab1->pVTbl->QueryInterface(pIEcoLab1,
        &IID_IEcoConnectionPointContainer, (void**)&pCPC);
    if (result != 0 || pCPC == 0) return result != 0 ? result : ERR_ECO_NOINTERFACE;
    result = pCPC->pVTbl->FindConnectionPoint(pCPC, &IID_IEcoLab1Events, &pCP);
    pCPC->pVTbl->Release(pCPC);
    if (result != 0 || pCP == 0) return result != 0 ? result : ERR_ECO_NOINTERFACE;
    result = pCP->pVTbl->Unadvise(pCP, me->m_cCookie);
    pCP->pVTbl->Release(pCP);
    if (result == 0) me->m_cCookie = 0;
    return result;
}

static IEcoUnknownVTbl unknown_vtable = {unknown_query, unknown_addref, unknown_release};
static IEcoLab1VTblEvents g_x1CB139B4B8384908BFB9F4289CFACDE1VTblEvents = {
    CEcoLab1Sink_QueryInterface,
    CEcoLab1Sink_AddRef,
    CEcoLab1Sink_Release,
    CEcoLab1Sink_OnSortBegin,
    CEcoLab1Sink_OnSortStage,
    CEcoLab1Sink_OnSortEnd
};

int16_t ECOCALLMETHOD createCEcoLab1Sink(IEcoMemoryAllocator1* pIMem, IEcoLab1Events** ppIEcoLab1Events) {
    CEcoLab1Sink* pCMe = 0;

    if (ppIEcoLab1Events == 0) return ERR_ECO_POINTER;
    *ppIEcoLab1Events = 0;
    if (pIMem == 0) return ERR_ECO_POINTER;
    pCMe = (CEcoLab1Sink*)pIMem->pVTbl->Alloc(pIMem, sizeof(CEcoLab1Sink));

    if (pCMe == 0) return ERR_ECO_OUTOFMEMORY;
    pCMe->m_pIMem = pIMem;
    pCMe->m_pIMem->pVTbl->AddRef(pCMe->m_pIMem);

    pCMe->m_cRef = 1;

    pCMe->m_pVTblIEcoLab1Events = &g_x1CB139B4B8384908BFB9F4289CFACDE1VTblEvents;
    pCMe->unknown.pVTbl = &unknown_vtable;
    pCMe->Advise = CEcoLab1Sink_Advise;
    pCMe->Unadvise = CEcoLab1Sink_Unadvise;
    pCMe->m_cCookie = 0;
    pCMe->m_iStep = 0;

    *ppIEcoLab1Events = (IEcoLab1Events*)pCMe;

    return ERR_ECO_SUCCESS;
}

void ECOCALLMETHOD deleteCEcoLab1Sink(IEcoLab1Events* pIEcoLab1Events) {
    CEcoLab1Sink* pCMe = (CEcoLab1Sink*)pIEcoLab1Events;
    IEcoMemoryAllocator1* pIMem = 0;

    if (pIEcoLab1Events != 0 ) {
        pIMem = pCMe->m_pIMem;

        pIMem->pVTbl->Free(pIMem, pCMe);
        pIMem->pVTbl->Release(pIMem);
    }
}
