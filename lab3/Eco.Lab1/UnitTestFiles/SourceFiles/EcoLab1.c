#include "CEcoLab1Sink.h"
#include "IdEcoLab1.h"
#include "IEcoSystem1.h"
#include "IEcoInterfaceBus1.h"
#include "IdEcoMemoryManager1.h"
#include "IEcoConnectionPointContainer.h"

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
    int16_t result = -1;
    IEcoSystem1* pISys = 0;
    IEcoInterfaceBus1* pIBus = 0;
    IEcoMemoryAllocator1* pIMem = 0;
    IEcoSortAndSearch* pIEcoLab1 = 0;
    IEcoConnectionPointContainer* pICPC = 0;
    IEcoConnectionPoint* pICP = 0;
    IEcoLab1Events* pIEcoLab1Sink[2] = {0, 0};
    IEcoUnknown* pISinkUnk = 0;
    uint32_t cAdvise[2] = {0, 0};
    unsigned i;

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

    result = pIEcoLab1->pVTbl->QueryInterface(pIEcoLab1, &IID_IEcoConnectionPointContainer, (void **)&pICPC);
    if (result == 0 && pICPC == 0) result = ERR_ECO_FAIL;
    if (result != 0) goto Release;
    result = pICPC->pVTbl->FindConnectionPoint(pICPC, &IID_IEcoLab1Events, &pICP);
    if (result == 0 && pICP == 0) result = ERR_ECO_FAIL;
    if (result != 0) goto Release;
    pICPC->pVTbl->Release(pICPC);
    pICPC = 0;

    for (i = 0; i < 2; i++) {
        result = createCEcoLab1Sink(pIMem, &pIEcoLab1Sink[i]);
        if (result == 0 && pIEcoLab1Sink[i] == 0) result = ERR_ECO_FAIL;
        if (result != 0) goto Release;
        result = pIEcoLab1Sink[i]->pVTbl->QueryInterface(pIEcoLab1Sink[i], &IID_IEcoUnknown, (void **)&pISinkUnk);
        if (result == 0 && pISinkUnk == 0) result = ERR_ECO_FAIL;
        if (result != 0) goto Release;
        result = pICP->pVTbl->Advise(pICP, pISinkUnk, &cAdvise[i]);
        pISinkUnk->pVTbl->Release(pISinkUnk);
        pISinkUnk = 0;
        if (result == 0 && cAdvise[i] == 0) result = ERR_ECO_FAIL;
        if (result != 0) goto Release;
    }
    result = check_sort(pIEcoLab1);

Release:
    if (pISinkUnk != 0) pISinkUnk->pVTbl->Release(pISinkUnk);
    for (i = 0; i < 2; i++) {
        if (cAdvise[i] != 0 && pICP->pVTbl->Unadvise(pICP, cAdvise[i]) != 0) {
            result = ERR_ECO_FAIL;
        }
        if (pIEcoLab1Sink[i] != 0) pIEcoLab1Sink[i]->pVTbl->Release(pIEcoLab1Sink[i]);
    }
    if (pICP != 0) pICP->pVTbl->Release(pICP);
    if (pICPC != 0) pICPC->pVTbl->Release(pICPC);
    if (pIEcoLab1 != 0) pIEcoLab1->pVTbl->Release(pIEcoLab1);
    if (pIMem != 0) pIMem->pVTbl->Release(pIMem);
    if (pIBus != 0) pIBus->pVTbl->Release(pIBus);
    if (pISys != 0) pISys->pVTbl->Release(pISys);
    return result;
}
