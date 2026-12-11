#include <stdio.h>
#include "IEcoSystem1.h"
#include "IEcoInterfaceBus1.h"
#include "IEcoSortAndSearch.h"
#include "IdEcoLab2.h"
#include "IEcoCalculatorX.h"
#include "IEcoCalculatorY.h"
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

static int test_x(IEcoSortAndSearch* sort)
{
    IEcoCalculatorX* x = 0;
    int correct;
    if (sort->pVTbl->QueryInterface(sort, &IID_IEcoCalculatorX, (void**)&x) != 0 || x == 0)
        return 0;
    correct = x->pVTbl->Addition(x, 3, 5) == 8 && x->pVTbl->Subtraction(x, 3, 5) == -2;
    x->pVTbl->Release(x);
    return correct;
}

static int test_y(IEcoSortAndSearch* sort)
{
    IEcoCalculatorY* y = 0;
    int correct;
    if (sort->pVTbl->QueryInterface(sort, &IID_IEcoCalculatorY, (void**)&y) != 0 || y == 0)
        return 0;
    correct = y->pVTbl->Multiplication(y, 3, 5) == 15 && y->pVTbl->Division(y, 15, 3) == 5;
    y->pVTbl->Release(y);
    return correct;
}

static int test_identity(IEcoUnknown* lab, IEcoSortAndSearch* sort)
{
    IEcoUnknown* owner = 0;
    int same;
    if (sort->pVTbl->QueryInterface(sort, &IID_IEcoUnknown, (void**)&owner) != 0 || owner == 0)
        return 0;
    same = owner == lab;
    owner->pVTbl->Release(owner);
    return same;
}

static int check_component(IEcoUnknown* lab)
{
    IEcoSortAndSearch* sort = 0;
    int correct;

    if (lab->pVTbl->QueryInterface(lab, &IID_IEcoSortAndSearch, (void**)&sort) != 0 || sort == 0)
        return 0;
    correct = test_sort(sort);
    correct = correct && test_x(sort) && test_y(sort) && test_identity(lab, sort);
    sort->pVTbl->Release(sort);
    return correct;
}

int16_t ECOCALLMETHOD EcoMain(IEcoUnknown* pIUnk)
{
    IEcoSystem1* pISys = 0;
    IEcoInterfaceBus1* pIBus = 0;
    IEcoUnknown* component = 0;
    int16_t result;

    if (pIUnk == 0) return ERR_ECO_POINTER;
    result = pIUnk->pVTbl->QueryInterface(pIUnk, &GID_IEcoSystem, (void**)&pISys);
    if (result != 0) return result;
    result = pISys->pVTbl->QueryInterface(pISys, &IID_IEcoInterfaceBus1, (void**)&pIBus);
    pISys->pVTbl->Release(pISys);

    if (result != 0) return result;
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoLab2, 0,
        &IID_IEcoUnknown, (void**)&component);
    if (result != 0 || component == 0) {
        if (result == 0) result = ERR_ECO_FAIL;
        printf("QueryComponent failed: %d\n", (int)result);
    }
    else {
        result = check_component(component) ? ERR_ECO_SUCCESS : ERR_ECO_FAIL;
        component->pVTbl->Release(component);
    }
    pIBus->pVTbl->Release(pIBus);
    return result;
}
