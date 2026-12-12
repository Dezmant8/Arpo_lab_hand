#include <stdio.h>
#include "IdEcoMemoryManager1.h"
#include "ClientRuntime.h"
#include "ParallelExecutor.h"
#include "CEcoLab1Sink.h"

static int16_t show_sort(IEcoSortAndSearch* sort, int* values, const int* expected, size_t count)
{
    size_t index;

    sort->pVTbl->Sort(sort, values, count, sizeof(values[0]), compare_ints);
    printf("Sorted:");
    for (index = 0; index < count; ++index) {
        if (values[index] != expected[index]) return ERR_ECO_FAIL;
        printf(" %d", values[index]);
    }
    putchar('\n');
    return ERR_ECO_SUCCESS;
}

int16_t ECOCALLMETHOD EcoMain(IEcoUnknown* system)
{
    int first[] = {3, -1, 3, 0, 2};
    int second[] = {3, 1, 4, 2};
    const int expected_first[] = {-1, 0, 2, 3, 3};
    const int expected_second[] = {1, 2, 3, 4};
    IEcoSortAndSearch* sort = 0;
    IEcoLab1Events* events[2] = {0, 0};
    CEcoLab1Sink* sinks[2] = {0, 0};
    IEcoMemoryAllocator1* memory = 0;
    ClientRuntime runtime;
    ParallelPool pool;
    int pool_open = 0;
    unsigned i;
    int16_t status = client_open(system, &runtime);

    if (status != 0) return status;
    status = runtime.bus->pVTbl->QueryComponent(runtime.bus, &CID_EcoMemoryManager1, 0,
        &IID_IEcoMemoryAllocator1, (void**)&memory);
    if (status != 0) goto cleanup;
    status = runtime.bus->pVTbl->QueryComponent(runtime.bus, &CID_EcoLab1, 0,
        &IID_IEcoSortAndSearch, (void**)&sort);
    if (status != 0) goto cleanup;
    for (i = 0; i < 2; ++i) {
        status = createCEcoLab1Sink(memory, &events[i]);
        if (status != 0) goto cleanup;
        sinks[i] = (CEcoLab1Sink*)events[i];
        status = sinks[i]->Advise(sinks[i], sort);
        if (status != 0) goto cleanup;
    }
    status = parallel_pool_open(&pool, 4);
    if (status != 0) goto cleanup;
    pool_open = 1;
    status = sort->pVTbl->SetExecutor(sort, 4, parallel_pool_execute, &pool);
    if (status != 0) goto cleanup;

    status = show_sort(sort, first, expected_first, 5);
    if (status != 0) goto cleanup;
    if (sinks[0]->m_iStep != 6 || sinks[1]->m_iStep != 6) {
        status = ERR_ECO_FAIL;
        goto cleanup;
    }

    status = sinks[0]->Unadvise(sinks[0], sort);
    if (status != 0) goto cleanup;
    status = show_sort(sort, second, expected_second, 4);
    if (sinks[0]->m_iStep != 6 || sinks[1]->m_iStep != 3) status = ERR_ECO_FAIL;

cleanup:
    for (i = 0; i < 2; ++i) {
        if (sinks[i] == 0) continue;
        if (sinks[i]->Unadvise(sinks[i], sort) != 0) status = ERR_ECO_FAIL;
        events[i]->pVTbl->Release(events[i]);
    }
    if (sort != 0) sort->pVTbl->Release(sort);
    if (pool_open) parallel_pool_close(&pool);
    if (memory != 0) memory->pVTbl->Release(memory);
    client_close(&runtime);
    return status;
}
