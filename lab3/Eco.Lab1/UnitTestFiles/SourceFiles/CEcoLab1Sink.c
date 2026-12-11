#include <stddef.h>
#include <stdio.h>
#include "CEcoLab1Sink.h"

static int16_t ECOCALLMETHOD CEcoLab1Sink_QueryInterface(IEcoLab1Events* me, const UGUID* riid, void** ppv)
{
    CEcoLab1Sink* pCMe = (CEcoLab1Sink*)me;

    if (ppv == 0) return ERR_ECO_POINTER;
    *ppv = 0;
    if (me == 0 || riid == 0) return ERR_ECO_POINTER;
    if (IsEqualUGUID(riid, &IID_IEcoLab1Events)) *ppv = me;
    else if (IsEqualUGUID(riid, &IID_IEcoUnknown)) *ppv = &pCMe->unknown;
    else return ERR_ECO_NOINTERFACE;
    me->pVTbl->AddRef(me);
    return ERR_ECO_SUCCESS;
}

static uint32_t ECOCALLMETHOD CEcoLab1Sink_AddRef(IEcoLab1Events* me)
{
    CEcoLab1Sink* pCMe = (CEcoLab1Sink*)me;

    if (me == 0) return 0;
    return ++pCMe->m_cRef;
}

static uint32_t ECOCALLMETHOD CEcoLab1Sink_Release(IEcoLab1Events* me)
{
    CEcoLab1Sink* pCMe = (CEcoLab1Sink*)me;

    if (me == 0) return 0;
    if (--pCMe->m_cRef == 0) {
        deleteCEcoLab1Sink(me);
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

static void ECOCALLMETHOD CEcoLab1Sink_OnSortBegin(IEcoLab1Events* me,
    IEcoSortAndSearch* source, size_t count)
{
    CEcoLab1Sink* pCMe = (CEcoLab1Sink*)me;
    (void)source;

    ++pCMe->m_cStarted;
    if (pCMe->m_Name != 0) {
        printf("%s begin (%lu elements)\n",
            pCMe->m_Name, (unsigned long)count);
    }
}

static void ECOCALLMETHOD CEcoLab1Sink_OnSortStage(IEcoLab1Events* me, IEcoSortAndSearch* source,
    uint32_t span, uint32_t stride, const uint32_t* order, uint32_t count)
{
    CEcoLab1Sink* pCMe = (CEcoLab1Sink*)me;
    uint32_t index;

    (void)source;

    ++pCMe->m_cSteps;
    if (pCMe->m_Name == 0) return;
    printf("%s span=%lu stride=%lu:", pCMe->m_Name, (unsigned long)span, (unsigned long)stride);
    for (index = 0; index < count; ++index) {
        if (order[index] != ECO_SORT_PADDING_INDEX) {
            printf(" %lu", (unsigned long)order[index]);
        }
        else {
            printf(" .");
        }
    }
    putchar('\n');
}

static void ECOCALLMETHOD CEcoLab1Sink_OnSortEnd(IEcoLab1Events* me, IEcoSortAndSearch* source, int16_t status)
{
    CEcoLab1Sink* pCMe = (CEcoLab1Sink*)me;
    (void)source;

    ++pCMe->m_cFinished;
    pCMe->m_LastStatus = status;
    if (pCMe->m_Name != 0) {
        printf("%s end (%d)\n", pCMe->m_Name, (int)status);
    }
}

static IEcoUnknownVTbl unknown_vtable = {unknown_query, unknown_addref, unknown_release};
static IEcoLab1VTblEvents g_xAEA8FFCC01304B4C8906AD8CDC7779BEVTblEvents = {
    CEcoLab1Sink_QueryInterface,
    CEcoLab1Sink_AddRef,
    CEcoLab1Sink_Release,
    CEcoLab1Sink_OnSortBegin,
    CEcoLab1Sink_OnSortStage,
    CEcoLab1Sink_OnSortEnd
};

static int16_t ECOCALLMETHOD CEcoLab1Sink_Advise(CEcoLab1Sink* me, IEcoSortAndSearch* pIEcoSortAndSearch)
{
    IEcoConnectionPointContainer* pCPC = 0;
    IEcoConnectionPoint* pCP = 0;
    IEcoUnknown* pISource = 0;
    uint32_t slot = ECOLAB1_SINK_MAX_SOURCES;
    uint32_t i;
    int16_t result;

    if (me == 0 || pIEcoSortAndSearch == 0) return ERR_ECO_POINTER;
    result = pIEcoSortAndSearch->pVTbl->QueryInterface(pIEcoSortAndSearch, &IID_IEcoUnknown, (void**)&pISource);
    if (result != 0) return result;
    if (pISource == 0) return ERR_ECO_NOINTERFACE;
    for (i = 0; i < ECOLAB1_SINK_MAX_SOURCES; ++i) {
        if (me->m_pISource[i] == pISource) {
            pISource->pVTbl->Release(pISource);
            return ERR_ECO_FAIL;
        }
        if (me->m_pISource[i] == 0 && slot == ECOLAB1_SINK_MAX_SOURCES) slot = i;
    }
    if (slot == ECOLAB1_SINK_MAX_SOURCES) {
        pISource->pVTbl->Release(pISource);
        return ERR_ECO_FAIL;
    }

    result = pIEcoSortAndSearch->pVTbl->QueryInterface(pIEcoSortAndSearch, &IID_IEcoConnectionPointContainer, (void**)&pCPC);
    if (result == 0 && pCPC == 0) result = ERR_ECO_NOINTERFACE;
    if (result == 0) {
        result = pCPC->pVTbl->FindConnectionPoint(pCPC, &IID_IEcoLab1Events, &pCP);
        pCPC->pVTbl->Release(pCPC);
        if (result == 0 && pCP == 0) result = ERR_ECO_NOINTERFACE;
        if (result == 0) {
            result = pCP->pVTbl->Advise(pCP, &me->unknown, &me->m_cCookie[slot]);
            pCP->pVTbl->Release(pCP);
        }
    }
    if (result == 0) me->m_pISource[slot] = pISource;
    else pISource->pVTbl->Release(pISource);
    return result;
}

static int16_t ECOCALLMETHOD CEcoLab1Sink_Unadvise(CEcoLab1Sink* me, IEcoSortAndSearch* pIEcoSortAndSearch)
{
    IEcoConnectionPointContainer* pCPC = 0;
    IEcoConnectionPoint* pCP = 0;
    IEcoUnknown* pISource = 0;
    uint32_t slot;
    int16_t result;

    if (me == 0 || pIEcoSortAndSearch == 0) return ERR_ECO_POINTER;
    result = pIEcoSortAndSearch->pVTbl->QueryInterface(pIEcoSortAndSearch, &IID_IEcoUnknown, (void**)&pISource);
    if (result != 0) return result;
    if (pISource == 0) return ERR_ECO_NOINTERFACE;
    for (slot = 0; slot < ECOLAB1_SINK_MAX_SOURCES; ++slot) {
        if (me->m_pISource[slot] == pISource) break;
    }
    pISource->pVTbl->Release(pISource);
    if (slot == ECOLAB1_SINK_MAX_SOURCES) return ERR_ECO_SUCCESS;

    result = pIEcoSortAndSearch->pVTbl->QueryInterface(pIEcoSortAndSearch, &IID_IEcoConnectionPointContainer, (void**)&pCPC);
    if (result == 0 && pCPC == 0) result = ERR_ECO_NOINTERFACE;
    if (result == 0) {
        result = pCPC->pVTbl->FindConnectionPoint(pCPC, &IID_IEcoLab1Events, &pCP);
        pCPC->pVTbl->Release(pCPC);
        if (result == 0 && pCP == 0) result = ERR_ECO_NOINTERFACE;
        if (result == 0) {
            result = pCP->pVTbl->Unadvise(pCP, me->m_cCookie[slot]);
            pCP->pVTbl->Release(pCP);
        }
    }
    if (result == 0) {
        pISource = me->m_pISource[slot];
        me->m_pISource[slot] = 0;
        me->m_cCookie[slot] = 0;
        pISource->pVTbl->Release(pISource);
    }
    return result;
}

int16_t ECOCALLMETHOD createCEcoLab1Sink(IEcoMemoryAllocator1* pIMem, IEcoLab1Events** ppIEcoLab1Events)
{
    CEcoLab1Sink* pCMe;

    if (ppIEcoLab1Events == 0) return ERR_ECO_POINTER;
    *ppIEcoLab1Events = 0;
    if (pIMem == 0) return ERR_ECO_POINTER;
    pCMe = (CEcoLab1Sink*)pIMem->pVTbl->Alloc(pIMem, sizeof(*pCMe));
    if (pCMe == 0) return ERR_ECO_OUTOFMEMORY;
    pIMem->pVTbl->Fill(pIMem, pCMe, 0, sizeof(*pCMe));
    pIMem->pVTbl->AddRef(pIMem);
    pCMe->m_pIMem = pIMem;
    pCMe->unknown.pVTbl = &unknown_vtable;
    pCMe->m_pVTblIEcoLab1Events = &g_xAEA8FFCC01304B4C8906AD8CDC7779BEVTblEvents;
    pCMe->m_cRef = 1;
    pCMe->Advise = CEcoLab1Sink_Advise;
    pCMe->Unadvise = CEcoLab1Sink_Unadvise;
    *ppIEcoLab1Events = (IEcoLab1Events*)pCMe;
    return ERR_ECO_SUCCESS;
}

void ECOCALLMETHOD deleteCEcoLab1Sink(IEcoLab1Events* pIEcoLab1Events)
{
    CEcoLab1Sink* pCMe = (CEcoLab1Sink*)pIEcoLab1Events;
    IEcoMemoryAllocator1* pIMem;
    uint32_t slot;

    if (pCMe == 0) return;
    pIMem = pCMe->m_pIMem;
    for (slot = 0; slot < ECOLAB1_SINK_MAX_SOURCES; ++slot) {
        if (pCMe->m_pISource[slot] != 0)
            pCMe->m_pISource[slot]->pVTbl->Release(pCMe->m_pISource[slot]);
    }
    pIMem->pVTbl->Free(pIMem, pCMe);
    pIMem->pVTbl->Release(pIMem);
}
