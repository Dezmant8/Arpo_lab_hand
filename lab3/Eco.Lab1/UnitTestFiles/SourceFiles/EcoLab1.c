#include "CEcoLab1Sink.h"
#include "IdEcoLab1.h"
#include "IEcoSystem1.h"
#include "IEcoInterfaceBus1.h"
#include "IdEcoMemoryManager1.h"

static int ECOCDECLMETHOD compare_ints(const void* left, const void* right)
{
    int a = *(const int*)left;
    int b = *(const int*)right;
    return (a > b) - (a < b);
}

static int16_t check_sort(IEcoSortAndSearch* sort)
{
    int values[] = {2, 1};
    sort->pVTbl->Sort(sort, values, 2, sizeof(int), compare_ints);
    return values[0] == 1 && values[1] == 2 ? ERR_ECO_SUCCESS : ERR_ECO_FAIL;
}

int16_t ECOCALLMETHOD EcoMain(IEcoUnknown* pIUnk)
{
    IEcoSystem1* pISys = 0;
    IEcoInterfaceBus1* pIBus = 0;
    IEcoMemoryAllocator1* pIMem = 0;
    IEcoSortAndSearch* sources[2] = {0, 0};
    IEcoLab1Events* pIEvents = 0;
    CEcoLab1Sink* sinks[2] = {0, 0};
    const char* names[2] = {"Receiver-1", "Receiver-2"};
    unsigned i;
    unsigned j;
    int16_t result;

    if (pIUnk == 0) return ERR_ECO_POINTER;
    result = pIUnk->pVTbl->QueryInterface(pIUnk, &GID_IEcoSystem, (void**)&pISys);
    if (result != 0) goto Release;
    result = pISys->pVTbl->QueryInterface(pISys, &IID_IEcoInterfaceBus1, (void**)&pIBus);
    if (result != 0) goto Release;
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoMemoryManager1, 0,
        &IID_IEcoMemoryAllocator1, (void**)&pIMem);
    if (result != 0) goto Release;
    for (i = 0; i < 2; i++) {
        result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoLab1, 0,
            &IID_IEcoSortAndSearch, (void**)&sources[i]);
        if (result != 0) goto Release;
        result = createCEcoLab1Sink(pIMem, &pIEvents);
        if (result != 0) goto Release;
        sinks[i] = (CEcoLab1Sink*)pIEvents;
        sinks[i]->m_Name = names[i];
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            result = sinks[j]->Advise(sinks[j], sources[i]);
            if (result != 0) goto Release;
        }
    }
    for (i = 0; i < 2; i++) {
        result = check_sort(sources[i]);
        if (result != 0) goto Release;
        for (j = 0; j < 2; j++) {
            if (sinks[j]->m_cStarted != i + 1 || sinks[j]->m_cSteps != i + 1 ||
                sinks[j]->m_cFinished != i + 1 || sinks[j]->m_LastStatus != 0) {
                result = ERR_ECO_FAIL;
                goto Release;
            }
        }
    }

Release:
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            if (sources[i] != 0 && sinks[j] != 0 &&
                sinks[j]->Unadvise(sinks[j], sources[i]) != 0)
                result = ERR_ECO_FAIL;
        }
        if (sources[i] != 0) sources[i]->pVTbl->Release(sources[i]);
    }
    for (j = 0; j < 2; j++) {
        if (sinks[j] != 0) sinks[j]->m_pVTblIEcoLab1Events->Release((IEcoLab1Events*)sinks[j]);
    }
    if (pIMem != 0) pIMem->pVTbl->Release(pIMem);
    if (pIBus != 0) pIBus->pVTbl->Release(pIBus);
    if (pISys != 0) pISys->pVTbl->Release(pISys);
    return result;
}
