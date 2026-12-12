#include "IEcoSystem1.h"
#include "IEcoInterfaceBus1.h"
#include "IEcoSortAndSearch.h"
#include "IdEcoLab1.h"
#include "ErrEcoCodes.h"

static int ECOCDECLMETHOD compare_ints(const void* left, const void* right)
{
    int first = *(const int*)left;
    int second = *(const int*)right;

    return (first > second) - (first < second);
}

static int test_sort(IEcoSortAndSearch* sort)
{
    int values[] = {3, -1, 3, 0, 2};
    sort->pVTbl->Sort(sort, values, 5, sizeof(values[0]), compare_ints);
    return values[0] == -1 && values[1] == 0 && values[2] == 2 &&
        values[3] == 3 && values[4] == 3;
}

static int test_empty(IEcoSortAndSearch* sort)
{
    int value = 17;
    sort->pVTbl->Sort(sort, &value, 0, sizeof(value), compare_ints);
    return value == 17;
}

int16_t ECOCALLMETHOD EcoMain(IEcoUnknown* pIUnk)
{
    int16_t result = -1;
    IEcoSystem1* pISys = 0;
    IEcoInterfaceBus1* pIBus = 0;
    IEcoSortAndSearch* pIEcoLab1 = 0;

    if (pIUnk == 0) return ERR_ECO_POINTER;
    result = pIUnk->pVTbl->QueryInterface(pIUnk, &GID_IEcoSystem, (void**)&pISys);
    if (result == 0 && pISys == 0) result = ERR_ECO_NOSYSTEM;
    if (result != 0) goto Release;
    result = pISys->pVTbl->QueryInterface(pISys, &IID_IEcoInterfaceBus1, (void**)&pIBus);
    if (result == 0 && pIBus == 0) result = ERR_ECO_NOBUS;
    if (result != 0) goto Release;

    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoLab1, 0,
        &IID_IEcoSortAndSearch, (void**)&pIEcoLab1);
    if (result == 0 && pIEcoLab1 == 0) result = ERR_ECO_FAIL;
    if (result != 0) goto Release;

    result = test_sort(pIEcoLab1) && test_empty(pIEcoLab1) ? ERR_ECO_SUCCESS : ERR_ECO_FAIL;

Release:
    if (pIBus != 0) pIBus->pVTbl->Release(pIBus);
    if (pIEcoLab1 != 0) pIEcoLab1->pVTbl->Release(pIEcoLab1);
    if (pISys != 0) pISys->pVTbl->Release(pISys);
    return result;
}
