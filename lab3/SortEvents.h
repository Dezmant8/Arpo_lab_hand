#ifndef ARPO_SORT_EVENTS_H
#define ARPO_SORT_EVENTS_H

#include "EcoObject.h"
#include "IEcoConnectionPointContainer.h"
#include "IEcoEnumConnections.h"
#include "IEcoLab1Events.h"
#include "SortState.h"

typedef struct SortSubscription SortSubscription;

typedef struct SortEvents {
    IEcoConnectionPointContainer container;
    IEcoConnectionPoint point;
    IEcoUnknown point_unknown;
    EcoObject* owner;
    const UGUID* event_iid;
    SortSubscription* subscriptions;
    uint32_t count;
    uint32_t next_cookie;
    int sorting;
    int changing;
} SortEvents;

void sort_events_init(SortEvents* events, EcoObject* owner);
void sort_events_dispose(SortEvents* events);
void sort_events_run(SortEvents* events, IEcoSortAndSearch* source,
    SortState* state, void* base, size_t count, size_t width, EcoCompare compare);

int16_t enum_points_create(IEcoMemoryAllocator1* memory,
    IEcoConnectionPoint* point, IEcoEnumConnectionPoints** result);
int16_t enum_connections_create(IEcoMemoryAllocator1* memory, uint32_t count,
    EcoConnectionData** entries, IEcoEnumConnections** result);

#endif
