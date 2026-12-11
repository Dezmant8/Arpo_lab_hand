#ifndef ARPO_SORT_STATE_H
#define ARPO_SORT_STATE_H

#include "IEcoSortAndSearch.h"
#include "IEcoMemoryAllocator1.h"
#include "ErrEcoCodes.h"

typedef struct SortState {
    uint32_t lanes;
    EcoSortExecute execute;
    void* executor_context;
} SortState;

void sort_state_initialize(SortState* state);
int16_t sort_state_set_executor(SortState* state, uint32_t lanes,
    EcoSortExecute execute, void* context);
int16_t sort_state_run(const SortState* state, IEcoMemoryAllocator1* memory,
    void* base, size_t count, size_t width, EcoCompare compare);

#endif
