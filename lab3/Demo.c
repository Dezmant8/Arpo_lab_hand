#include <stdio.h>
#include "IdEcoMemoryManager1.h"
#include "ClientRuntime.h"
#include "ParallelExecutor.h"
#include "CEcoLab1Sink.h"

static int16_t show_sort(IEcoSortAndSearch* sort, int* values, size_t count)
{
    size_t index;

    sort->pVTbl->Sort(sort, values, count, sizeof(values[0]), compare_ints);
    for (index = 1; index < count; ++index) {
        if (values[index - 1] > values[index]) return ERR_ECO_FAIL;
    }
    return ERR_ECO_SUCCESS;
}

int16_t ECOCALLMETHOD EcoMain(IEcoUnknown* system)
{
    int first[] = {3, -1, 3, 0, 2};
    int second[] = {7, 1, 6, 2, 5, 3, 4, 0};
    IEcoSortAndSearch* sources[2] = {0, 0};
    IEcoLab1Events* pIEvents = 0;
    CEcoLab1Sink* sinks[2] = {0, 0};
    IEcoMemoryAllocator1* memory = 0;
    ClientRuntime runtime;
    ParallelPool pool;
    int pool_open = 0;
    unsigned source;
    unsigned sink;
    int16_t status = client_open(system, &runtime);

    if (status != ERR_ECO_SUCCESS) return status;
    status = runtime.bus->pVTbl->QueryComponent(runtime.bus, &CID_EcoMemoryManager1, 0,
        &IID_IEcoMemoryAllocator1, (void**)&memory);
    if (status != ERR_ECO_SUCCESS) goto cleanup;
    for (sink = 0; sink < 2; ++sink) {
        status = createCEcoLab1Sink(memory, &pIEvents);
        if (status != ERR_ECO_SUCCESS) goto cleanup;
        sinks[sink] = (CEcoLab1Sink*)pIEvents;
        sinks[sink]->m_Name = sink == 0 ? "Receiver-1" : "Receiver-2";
    }
    for (source = 0; source < 2; ++source) {
        status = runtime.bus->pVTbl->QueryComponent(runtime.bus, &CID_EcoLab1, 0,
            &IID_IEcoSortAndSearch, (void**)&sources[source]);
        if (status != ERR_ECO_SUCCESS) goto cleanup;
        if (sources[source] == 0) {
            status = ERR_ECO_FAIL;
            goto cleanup;
        }
        for (sink = 0; sink < 2; ++sink) {
            status = sinks[sink]->Advise(sinks[sink], sources[source]);
            if (status != ERR_ECO_SUCCESS) goto cleanup;
        }
    }
    status = parallel_pool_open(&pool, 4);
    if (status != ERR_ECO_SUCCESS) goto cleanup;
    pool_open = 1;
    status = sources[1]->pVTbl->SetExecutor(sources[1], 4,
        parallel_pool_execute, &pool);
    if (status != ERR_ECO_SUCCESS) goto cleanup;

    for (source = 0; source < 2; ++source) {
        puts(source == 0 ? "Lab1-A" : "Lab1-B");
        status = source == 0 ? show_sort(sources[0], first, 5) : show_sort(sources[1], second, 8);
        if (status != ERR_ECO_SUCCESS) goto cleanup;
        for (sink = 0; sink < 2; ++sink) {
            if (sinks[sink]->m_cStarted != source + 1 || sinks[sink]->m_cSteps != 6 * (source + 1) ||
                sinks[sink]->m_cFinished != source + 1 || sinks[sink]->m_LastStatus != ERR_ECO_SUCCESS) {
                status = ERR_ECO_FAIL;
                goto cleanup;
            }
        }
    }

cleanup:
    for (source = 0; source < 2; ++source) {
        for (sink = 0; sink < 2; ++sink) {
            if (sources[source] != 0 && sinks[sink] != 0 &&
                sinks[sink]->Unadvise(sinks[sink], sources[source]) != ERR_ECO_SUCCESS) {
                status = ERR_ECO_FAIL;
            }
        }
        if (sources[source] != 0) {
            sources[source]->pVTbl->Release(sources[source]);
        }
    }
    if (pool_open) parallel_pool_close(&pool);
    for (sink = 0; sink < 2; ++sink) {
        if (sinks[sink] != 0) sinks[sink]->m_pVTblIEcoLab1Events->Release((IEcoLab1Events*)sinks[sink]);
    }
    if (memory != 0) memory->pVTbl->Release(memory);
    client_close(&runtime);
    return status;
}
