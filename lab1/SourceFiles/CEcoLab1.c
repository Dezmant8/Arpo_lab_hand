#include "EcoObject.h"
#include "SortState.h"
#include "LabConstructors.h"
#ifdef ARPO_SORT_EVENTS
#include "SortEvents.h"
#endif

typedef struct CEcoLab1 {
    EcoObject object;
    IEcoSortAndSearch sort;
    SortState state;
#ifdef ARPO_SORT_EVENTS
    SortEvents events;
#endif
} CEcoLab1;

static int16_t ECOCALLMETHOD sort_query(IEcoSortAndSearch* me,
    const UGUID* iid, void** result)
{
    CEcoLab1* self = me != 0 ? ECO_OWNER(me, CEcoLab1, sort) : 0;

    return eco_public_query(self != 0 ? &self->object : 0, iid, result);
}

static uint32_t ECOCALLMETHOD sort_addref(IEcoSortAndSearch* me)
{
    return me != 0 ? eco_public_addref(&ECO_OWNER(me, CEcoLab1, sort)->object) : 0;
}

static uint32_t ECOCALLMETHOD sort_release(IEcoSortAndSearch* me)
{
    return me != 0 ? eco_public_release(&ECO_OWNER(me, CEcoLab1, sort)->object) : 0;
}

static void ECOCALLMETHOD sort_run(IEcoSortAndSearch* me, void* base,
    size_t count, size_t width, EcoCompare compare)
{
    CEcoLab1* self;

    if (me == 0) {
        return;
    }
    self = ECO_OWNER(me, CEcoLab1, sort);
#ifdef ARPO_SORT_EVENTS
    sort_events_run(&self->events, me, &self->state, base, count, width, compare);
#else
    sort_state_run(&self->state, self->object.memory, base, count, width, compare);
#endif
}

static int16_t ECOCALLMETHOD sort_set_executor(IEcoSortAndSearch* me,
    uint32_t lanes, EcoSortExecute execute, void* context)
{
    CEcoLab1* self;

    if (me == 0) {
        return ERR_ECO_POINTER;
    }
    self = ECO_OWNER(me, CEcoLab1, sort);
#ifdef ARPO_SORT_EVENTS
    if (self->events.sorting) {
        return ERR_ECO_FAIL;
    }
#endif
    return sort_state_set_executor(&self->state, lanes, execute, context);
}

static int16_t ECOCALLMETHOD sort_status(IEcoSortAndSearch* me,
    EcoSortStats* statistics)
{
    CEcoLab1* self;

    if (me == 0) {
        return ERR_ECO_POINTER;
    }
    self = ECO_OWNER(me, CEcoLab1, sort);
    return sort_state_status(&self->state, statistics);
}

static IEcoSortAndSearchVTbl sort_vtable = {
    sort_query, sort_addref, sort_release,
    sort_run, sort_set_executor, sort_status
};

static int16_t query_views(EcoObject* object, const UGUID* iid, void** result)
{
    CEcoLab1* self = (CEcoLab1*)object;

    if (IsEqualUGUID(iid, &IID_IEcoSortAndSearch)) {
        return eco_return_view(object, &self->sort, result);
    }
#ifdef ARPO_SORT_EVENTS
    if (IsEqualUGUID(iid, &IID_IEcoConnectionPointContainer)) {
        return eco_return_view(object, &self->events.container, result);
    }
#endif
    return ERR_ECO_NOINTERFACE;
}

static void dispose(EcoObject* object)
{
#ifdef ARPO_SORT_EVENTS
    CEcoLab1* self = (CEcoLab1*)object;

    sort_events_dispose(&self->events);
#else
    (void)object;
#endif
}

int16_t lab_allocate(IEcoUnknown* system, IEcoUnknown* outer, EcoObject** result)
{
    CEcoLab1* self;
    int16_t status;

    if (outer != 0) {
        return ERR_ECO_NOAGGREGATION;
    }
    status = eco_object_allocate(system, outer, sizeof(CEcoLab1),
        query_views, dispose, result);
    if (status != ERR_ECO_SUCCESS) {
        return status;
    }
    self = (CEcoLab1*)*result;
    self->sort.pVTbl = &sort_vtable;
#ifdef ARPO_SORT_EVENTS
    sort_events_init(&self->events, &self->object);
#endif
    return ERR_ECO_SUCCESS;
}

int16_t lab_initialize(EcoObject* object)
{
    CEcoLab1* self = (CEcoLab1*)object;

    sort_state_initialize(&self->state);
    return ERR_ECO_SUCCESS;
}
