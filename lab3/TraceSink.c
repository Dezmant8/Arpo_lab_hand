#include <stddef.h>
#include <stdio.h>
#include "TraceSink.h"

#define SINK_OWNER(me, member) ((TraceSink*)((char*)(me) - offsetof(TraceSink, member)))

static int16_t sink_query(TraceSink* self, const UGUID* iid, void** result)
{
    if (result == 0) return ERR_ECO_POINTER;
    *result = 0;
    if (self == 0 || iid == 0) return ERR_ECO_POINTER;
    if (IsEqualUGUID(iid, &IID_IEcoUnknown)) {
        *result = &self->unknown;
    }
    else if (IsEqualUGUID(iid, &IID_IEcoLab1Events)) {
        *result = &self->events;
    }
    else {
        return ERR_ECO_NOINTERFACE;
    }
    ++self->references;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD unknown_query(IEcoUnknown* me, const UGUID* iid, void** result)
{
    return sink_query(me != 0 ? SINK_OWNER(me, unknown) : 0, iid, result);
}

static uint32_t ECOCALLMETHOD unknown_addref(IEcoUnknown* me)
{
    return me != 0 ? ++SINK_OWNER(me, unknown)->references : 0;
}

static uint32_t ECOCALLMETHOD unknown_release(IEcoUnknown* me)
{
    return me != 0 ? --SINK_OWNER(me, unknown)->references : 0;
}

static int16_t ECOCALLMETHOD events_query(IEcoLab1Events* me, const UGUID* iid, void** result)
{
    return sink_query(me != 0 ? SINK_OWNER(me, events) : 0, iid, result);
}

static uint32_t ECOCALLMETHOD events_addref(IEcoLab1Events* me)
{
    return me != 0 ? ++SINK_OWNER(me, events)->references : 0;
}

static uint32_t ECOCALLMETHOD events_release(IEcoLab1Events* me)
{
    return me != 0 ? --SINK_OWNER(me, events)->references : 0;
}

static const SortExample* find_example(const TraceSink* sink, IEcoSortAndSearch* source)
{
    if (sink->examples == 0) return 0;
    if (sink->examples[0].source == source) return &sink->examples[0];
    if (sink->examples[1].source == source) return &sink->examples[1];
    return 0;
}

static void ECOCALLMETHOD on_begin(IEcoLab1Events* me,
    IEcoSortAndSearch* source, size_t count)
{
    TraceSink* sink = SINK_OWNER(me, events);
    const SortExample* example = find_example(sink, source);

    ++sink->begins;
    if (example != 0) {
        printf("%s <- %s begin (%lu elements)\n",
            sink->name, example->name, (unsigned long)count);
    }
}

static void ECOCALLMETHOD on_stage(IEcoLab1Events* me, IEcoSortAndSearch* source,
    uint32_t span, uint32_t stride, const uint32_t* order, uint32_t count)
{
    TraceSink* sink = SINK_OWNER(me, events);
    const SortExample* example = find_example(sink, source);
    uint32_t index;

    ++sink->stages;
    if (example == 0) return;
    printf("%s <- %s span=%u stride=%u:", sink->name, example->name, span, stride);
    for (index = 0; index < count; ++index) {
        if (order[index] < example->count) {
            printf(" %d", example->input[order[index]]);
        }
        else {
            printf(" .");
        }
    }
    putchar('\n');
}

static void ECOCALLMETHOD on_end(IEcoLab1Events* me, IEcoSortAndSearch* source, int16_t status)
{
    TraceSink* sink = SINK_OWNER(me, events);
    const SortExample* example = find_example(sink, source);

    ++sink->ends;
    sink->last_status = status;
    if (example != 0) {
        printf("%s <- %s end (%d)\n", sink->name, example->name, (int)status);
    }
}

static IEcoUnknownVTbl unknown_vtable = {unknown_query, unknown_addref, unknown_release};
static IEcoLab1EventsVTbl events_vtable = {
    events_query, events_addref, events_release, on_begin, on_stage, on_end
};

void trace_sink_init(TraceSink* sink, const char* name, const SortExample* examples)
{
    static const TraceSink initial = {{&unknown_vtable}, {&events_vtable}, 1,
        0, 0, 0, 0, 0, ERR_ECO_SUCCESS};

    *sink = initial;
    sink->name = name;
    sink->examples = examples;
}

int16_t trace_subscribe(IEcoSortAndSearch* source, TraceSink* sink,
    TraceSubscription* subscription)
{
    IEcoConnectionPointContainer* container = 0;
    IEcoConnectionPoint* point = 0;
    uint32_t cookie = 0;
    int16_t status;

    status = source->pVTbl->QueryInterface(source, &IID_IEcoConnectionPointContainer,
        (void**)&container);
    if (status != ERR_ECO_SUCCESS) return status;
    status = container->pVTbl->FindConnectionPoint(container, &IID_IEcoLab1Events, &point);
    container->pVTbl->Release(container);
    if (status != ERR_ECO_SUCCESS) return status;
    status = point->pVTbl->Advise(point, &sink->unknown, &cookie);
    if (status != ERR_ECO_SUCCESS) {
        point->pVTbl->Release(point);
        return status;
    }
    subscription->point = point;
    subscription->cookie = cookie;
    return ERR_ECO_SUCCESS;
}

int16_t trace_unsubscribe(TraceSubscription* subscription)
{
    IEcoConnectionPoint* point = subscription->point;
    int16_t status;

    if (point == 0) return ERR_ECO_SUCCESS;
    status = point->pVTbl->Unadvise(point, subscription->cookie);
    point->pVTbl->Release(point);
    subscription->point = 0;
    subscription->cookie = 0;
    return status;
}
