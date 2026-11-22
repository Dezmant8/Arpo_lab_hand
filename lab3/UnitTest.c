#include "ClientRuntime.h"
#include "TraceSink.h"
#include "UnitTest.h"

int test_events(IEcoSortAndSearch* sort)
{
    TraceSink sink;
    TraceSubscription subscription = {0, 0};
    int values[] = {2, 1};
    int correct;

    trace_sink_init(&sink, 0, 0);
    if (trace_subscribe(sort, &sink, &subscription) != ERR_ECO_SUCCESS) return 0;
    sort->pVTbl->Sort(sort, values, 2, sizeof(values[0]), compare_ints);
    correct = sort->pVTbl->GetStatus(sort, 0) == ERR_ECO_SUCCESS &&
        values[0] == 1 && values[1] == 2 && sink.begins == 1 &&
        sink.stages == 1 && sink.ends == 1 && sink.last_status == ERR_ECO_SUCCESS;
    return trace_unsubscribe(&subscription) == ERR_ECO_SUCCESS && correct && sink.references == 1;
}
