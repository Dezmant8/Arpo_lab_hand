#ifndef ARPO_TRACE_SINK_H
#define ARPO_TRACE_SINK_H

#include "IEcoConnectionPointContainer.h"
#include "IEcoLab1Events.h"
#include "ErrEcoCodes.h"

typedef struct SortExample {
    IEcoSortAndSearch* source;
    const char* name;
    const int* input;
    size_t count;
} SortExample;

typedef struct TraceSink {
    IEcoUnknown unknown;
    IEcoLab1Events events;
    uint32_t references;
    const char* name;
    const SortExample* examples;
    unsigned begins;
    unsigned stages;
    unsigned ends;
    int16_t last_status;
} TraceSink;

typedef struct TraceSubscription {
    IEcoConnectionPoint* point;
    uint32_t cookie;
} TraceSubscription;

void trace_sink_init(TraceSink* sink, const char* name, const SortExample* examples);
int16_t trace_subscribe(IEcoSortAndSearch* source, TraceSink* sink,
    TraceSubscription* subscription);
int16_t trace_unsubscribe(TraceSubscription* subscription);

#endif
