#include <string.h>
#include "ClientRuntime.h"
#include "ParallelExecutor.h"
#include "TraceSink.h"

static int16_t show_sort(const SortExample* example)
{
    int buffer[8];
    size_t bytes = example->count * sizeof(buffer[0]);
    IEcoSortAndSearch* sort = example->source;

    memcpy(buffer, example->input, bytes);
    sort->pVTbl->Sort(sort, buffer, example->count, sizeof(buffer[0]), compare_ints);
    return sort->pVTbl->GetStatus(sort, 0);
}

int16_t ECOCALLMETHOD EcoMain(IEcoUnknown* system)
{
    static const int first[] = {3, -1, 3, 0, 2};
    static const int second[] = {7, 1, 6, 2, 5, 3, 4, 0};
    SortExample sources[] = {{0, "Lab1-A", first, 5}, {0, "Lab1-B", second, 8}};
    TraceSubscription links[2][2] = {{{0, 0}, {0, 0}}, {{0, 0}, {0, 0}}};
    TraceSink sinks[2];
    ClientRuntime runtime;
    ParallelPool pool;
    int pool_open = 0;
    unsigned source;
    unsigned sink;
    int16_t status = client_open(system, &runtime);

    if (status != ERR_ECO_SUCCESS) return status;
    trace_sink_init(&sinks[0], "Receiver-1", sources);
    trace_sink_init(&sinks[1], "Receiver-2", sources);
    for (source = 0; source < 2; ++source) {
        status = runtime.bus->pVTbl->QueryComponent(runtime.bus, &CID_EcoLab1, 0,
            &IID_IEcoSortAndSearch, (void**)&sources[source].source);
        if (status != ERR_ECO_SUCCESS) goto cleanup;
        if (sources[source].source == 0) {
            status = ERR_ECO_FAIL;
            goto cleanup;
        }
        for (sink = 0; sink < 2; ++sink) {
            status = trace_subscribe(sources[source].source, &sinks[sink], &links[source][sink]);
            if (status != ERR_ECO_SUCCESS) goto cleanup;
        }
    }
    status = parallel_pool_open(&pool, 4);
    if (status != ERR_ECO_SUCCESS) goto cleanup;
    pool_open = 1;
    status = sources[1].source->pVTbl->SetExecutor(sources[1].source, 4,
        parallel_pool_execute, &pool);
    if (status != ERR_ECO_SUCCESS) goto cleanup;

    status = show_sort(&sources[0]);
    if (status == ERR_ECO_SUCCESS) status = show_sort(&sources[1]);

cleanup:
    for (source = 0; source < 2; ++source) {
        for (sink = 0; sink < 2; ++sink) {
            if (trace_unsubscribe(&links[source][sink]) != ERR_ECO_SUCCESS) {
                status = ERR_ECO_FAIL;
            }
        }
        if (sources[source].source != 0) {
            sources[source].source->pVTbl->Release(sources[source].source);
        }
    }
    if (pool_open) parallel_pool_close(&pool);
    client_close(&runtime);
    return status;
}
