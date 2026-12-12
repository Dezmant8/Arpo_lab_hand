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
    int values[] = {3, 1, 4, 2};
    sort->pVTbl->Sort(sort, values, 4, sizeof(values[0]), compare_ints);
    return values[0] == 1 && values[1] == 2 && values[2] == 3 && values[3] == 4
        ? ERR_ECO_SUCCESS : ERR_ECO_FAIL;
}

int16_t ECOCALLMETHOD EcoMain(IEcoUnknown* pIUnk)
{
    IEcoSystem1* pISys = 0;
    IEcoInterfaceBus1* pIBus = 0;
    IEcoMemoryAllocator1* pIMem = 0;
    IEcoSortAndSearch* pIEcoLab1 = 0;
    IEcoLab1Events* pIEcoLab1Sink[2] = {0, 0};
    CEcoLab1Sink* pSink;
    unsigned i;
    int16_t result;

    if (pIUnk == 0) return ERR_ECO_POINTER;
    result = pIUnk->pVTbl->QueryInterface(pIUnk, &GID_IEcoSystem, (void**)&pISys);
    if (result == 0 && pISys == 0) result = ERR_ECO_NOSYSTEM;
    if (result != 0) goto Release;
    result = pISys->pVTbl->QueryInterface(pISys, &IID_IEcoInterfaceBus1, (void**)&pIBus);
    if (result == 0 && pIBus == 0) result = ERR_ECO_NOBUS;
    if (result != 0) goto Release;
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoMemoryManager1, 0,
        &IID_IEcoMemoryAllocator1, (void**)&pIMem);
    if (result == 0 && pIMem == 0) result = ERR_ECO_GET_MEMORY_ALLOCATOR;
    if (result != 0) goto Release;
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoLab1, 0,
        &IID_IEcoSortAndSearch, (void**)&pIEcoLab1);
    if (result == 0 && pIEcoLab1 == 0) result = ERR_ECO_FAIL;
    if (result != 0) goto Release;

    for (i = 0; i < 2; i++) {
        result = createCEcoLab1Sink(pIMem, &pIEcoLab1Sink[i]);
        if (result != 0) goto Release;
        pSink = (CEcoLab1Sink*)pIEcoLab1Sink[i];
        result = pSink->Advise(pSink, pIEcoLab1);
        if (result != 0) goto Release;
    }
    result = check_sort(pIEcoLab1);
    for (i = 0; i < 2; i++) {
        if (((CEcoLab1Sink*)pIEcoLab1Sink[i])->m_iStep != 3) result = ERR_ECO_FAIL;
    }

Release:
    for (i = 0; i < 2; i++) {
        if (pIEcoLab1Sink[i] == 0) continue;
        pSink = (CEcoLab1Sink*)pIEcoLab1Sink[i];
        if (pSink->Unadvise(pSink, pIEcoLab1) != 0) result = ERR_ECO_FAIL;
        pIEcoLab1Sink[i]->pVTbl->Release(pIEcoLab1Sink[i]);
    }
    if (pIEcoLab1 != 0) pIEcoLab1->pVTbl->Release(pIEcoLab1);
    if (pIMem != 0) pIMem->pVTbl->Release(pIMem);
    if (pIBus != 0) pIBus->pVTbl->Release(pIBus);
    if (pISys != 0) pISys->pVTbl->Release(pISys);
    return result;
}
