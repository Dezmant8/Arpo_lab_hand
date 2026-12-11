#ifndef __I_ECOSORTANDSEARCH_H__
#define __I_ECOSORTANDSEARCH_H__

#include <stddef.h>
#include "IEcoBase1.h"
#ifndef __IID_IEcoSortAndSearch
static const UGUID IID_IEcoSortAndSearch = {0x01, 0x10, {0x1C, 0xB1, 0x39, 0xB4, 0xB8, 0x38, 0x49, 0x08, 0xBF, 0xB9, 0xF4, 0x28, 0x9C, 0xFA, 0xCD, 0xE1}};
#endif

#define ECO_SORT_MAX_LANES 64

typedef int (ECOCDECLMETHOD *EcoCompare)(const void* left, const void* right);
typedef void (ECOCALLMETHOD *EcoSortJob)(void* context,
    uint32_t lane, uint32_t lanes);

typedef int16_t (ECOCALLMETHOD *EcoSortExecute)(void* context,
    EcoSortJob job, void* job_context, uint32_t lanes);

typedef struct IEcoSortAndSearch* IEcoSortAndSearchPtr_t;
typedef struct IEcoSortAndSearchVTbl {
    int16_t (ECOCALLMETHOD *QueryInterface)(IEcoSortAndSearchPtr_t me, const UGUID* riid, voidptr_t* ppv);
    uint32_t (ECOCALLMETHOD *AddRef)(IEcoSortAndSearchPtr_t me);
    uint32_t (ECOCALLMETHOD *Release)(IEcoSortAndSearchPtr_t me);

    void (ECOCALLMETHOD *Sort)(IEcoSortAndSearchPtr_t me, void* base,
        size_t count, size_t width, EcoCompare compare);
    int16_t (ECOCALLMETHOD *SetExecutor)(IEcoSortAndSearchPtr_t me,
        uint32_t lanes, EcoSortExecute execute, void* context);
} IEcoSortAndSearchVTbl, *IEcoSortAndSearchVTblPtr_t;

interface IEcoSortAndSearch {
    struct IEcoSortAndSearchVTbl *pVTbl;
} IEcoSortAndSearch;

#endif
