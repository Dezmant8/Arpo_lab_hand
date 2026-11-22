#include "SortEvents.h"

struct SortSubscription {
    SortSubscription* next;
    EcoConnectionData connection;
};

#define EVENT_OWNER(me, member) ((me) ? ECO_OWNER(me, SortEvents, member) : 0)

static int16_t ECOCALLMETHOD container_query(IEcoConnectionPointContainer* me,
    const UGUID* iid, void** result)
{
    SortEvents* self = EVENT_OWNER(me, container);

    return eco_public_query(self != 0 ? self->owner : 0, iid, result);
}

static uint32_t ECOCALLMETHOD container_addref(IEcoConnectionPointContainer* me)
{
    return me != 0 ? eco_public_addref(EVENT_OWNER(me, container)->owner) : 0;
}

static uint32_t ECOCALLMETHOD container_release(IEcoConnectionPointContainer* me)
{
    return me != 0 ? eco_public_release(EVENT_OWNER(me, container)->owner) : 0;
}

static int16_t ECOCALLMETHOD container_find(IEcoConnectionPointContainer* me,
    const UGUID* iid, IEcoConnectionPoint** result)
{
    SortEvents* self = EVENT_OWNER(me, container);

    if (result == 0) return ERR_ECO_POINTER;
    *result = 0;
    if (self == 0 || iid == 0) return ERR_ECO_POINTER;
    if (self->owner->destroying) return ERR_ECO_FAIL;
    if (!IsEqualUGUID(iid, self->event_iid)) {
        return ERR_ECO_NOINTERFACE;
    }

    self->point.pVTbl->AddRef(&self->point);
    *result = &self->point;

    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD container_enum(IEcoConnectionPointContainer* me,
    IEcoEnumConnectionPoints** result)
{
    SortEvents* self = EVENT_OWNER(me, container);
    int16_t status;

    if (result == 0) return ERR_ECO_POINTER;
    *result = 0;
    if (self == 0) return ERR_ECO_POINTER;
    if (self->owner->destroying) return ERR_ECO_FAIL;
    container_addref(me);
    status = enum_points_create(self->owner->memory, &self->point, result);
    container_release(me);
    return status;
}

/* The point has its own identity. Its references keep the publisher alive. */
static int16_t point_query(SortEvents* self, const UGUID* iid, void** result)
{
    if (result == 0) return ERR_ECO_POINTER;
    *result = 0;
    if (self == 0 || iid == 0) return ERR_ECO_POINTER;
    if (self->owner->destroying) return ERR_ECO_FAIL;
    if (IsEqualUGUID(iid, &IID_IEcoUnknown)) {
        *result = &self->point_unknown;
    }
    else if (IsEqualUGUID(iid, &IID_IEcoConnectionPoint)) {
        *result = &self->point;
    }
    else {
        return ERR_ECO_NOINTERFACE;
    }
    eco_public_addref(self->owner);
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD point_interface_query(IEcoConnectionPoint* me,
    const UGUID* iid, void** result)
{
    return point_query(EVENT_OWNER(me, point), iid, result);
}

static uint32_t ECOCALLMETHOD point_addref(IEcoConnectionPoint* me)
{
    return me != 0 ? eco_public_addref(EVENT_OWNER(me, point)->owner) : 0;
}

static uint32_t ECOCALLMETHOD point_release(IEcoConnectionPoint* me)
{
    return me != 0 ? eco_public_release(EVENT_OWNER(me, point)->owner) : 0;
}

static int16_t ECOCALLMETHOD point_unknown_query(IEcoUnknown* me,
    const UGUID* iid, void** result)
{
    return point_query(EVENT_OWNER(me, point_unknown), iid, result);
}

static uint32_t ECOCALLMETHOD point_unknown_addref(IEcoUnknown* me)
{
    return me != 0 ? eco_public_addref(EVENT_OWNER(me, point_unknown)->owner) : 0;
}

static uint32_t ECOCALLMETHOD point_unknown_release(IEcoUnknown* me)
{
    return me != 0 ? eco_public_release(EVENT_OWNER(me, point_unknown)->owner) : 0;
}

static int16_t ECOCALLMETHOD point_iid(IEcoConnectionPoint* me, UGUID* result)
{
    SortEvents* self = EVENT_OWNER(me, point);

    if (self == 0 || result == 0) return ERR_ECO_POINTER;
    *result = *self->event_iid;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD point_container(IEcoConnectionPoint* me,
    IEcoConnectionPointContainer** result)
{
    SortEvents* self = EVENT_OWNER(me, point);

    if (result == 0) return ERR_ECO_POINTER;
    *result = 0;
    if (self == 0) return ERR_ECO_POINTER;
    if (self->owner->destroying) return ERR_ECO_FAIL;
    *result = &self->container;
    (*result)->pVTbl->AddRef(*result);

    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD point_advise(IEcoConnectionPoint* me,
    IEcoUnknown* sink, uint32_t* cookie)
{
    SortEvents* self = EVENT_OWNER(me, point);
    IEcoMemoryAllocator1* memory;
    IEcoLab1Events* receiver = 0;
    IEcoUnknown* identity = 0;
    SortSubscription* item;
    int16_t status;

    if (cookie == 0) return ERR_ECO_POINTER;
    *cookie = 0;
    if (self == 0 || sink == 0) return ERR_ECO_POINTER;
    if (self->sorting || self->changing || self->owner->destroying) return ERR_ECO_FAIL;
    if (self->next_cookie == 0) return ERR_ECO_FAIL;

    /* The receiver may release the caller's reference during QueryInterface. */
    point_addref(me);
    self->changing = 1;
    memory = self->owner->memory;
    item = (SortSubscription*)memory->pVTbl->Alloc(memory, sizeof(*item));
    if (item == 0) {
        status = ERR_ECO_OUTOFMEMORY;
        goto done;
    }

    status = sink->pVTbl->QueryInterface(sink, self->event_iid, (void**)&receiver);
    if (status == ERR_ECO_SUCCESS && receiver != 0) {
        status = receiver->pVTbl->QueryInterface(receiver, &IID_IEcoUnknown, (void**)&identity);
        receiver->pVTbl->Release(receiver);
    }
    if (status == ERR_ECO_SUCCESS && identity != 0) {
        item->connection.pUnk = identity;
        item->connection.cCookie = self->next_cookie++;
        item->next = self->subscriptions;
        self->subscriptions = item;
        ++self->count;
        *cookie = item->connection.cCookie;
    }
    else {
        memory->pVTbl->Free(memory, item);
        if (status == ERR_ECO_SUCCESS) status = ERR_ECO_NOINTERFACE;
    }

done:
    self->changing = 0;
    point_release(me);
    return status;
}

static void subscription_release(SortEvents* self, SortSubscription* item)
{
    IEcoUnknown* sink = item->connection.pUnk;
    IEcoMemoryAllocator1* memory = self->owner->memory;

    memory->pVTbl->Free(memory, item);
    sink->pVTbl->Release(sink);
}

static int16_t ECOCALLMETHOD point_unadvise(IEcoConnectionPoint* me, uint32_t cookie)
{
    SortEvents* self = EVENT_OWNER(me, point);
    SortSubscription** link;
    SortSubscription* item;

    if (self == 0) return ERR_ECO_POINTER;
    if (cookie == 0) return ERR_ECO_INVALIDARG;
    if (self->sorting || self->changing || self->owner->destroying) return ERR_ECO_FAIL;

    for (link = &self->subscriptions; *link != 0; link = &(*link)->next) {
        if ((*link)->connection.cCookie == cookie) {
            item = *link;
            *link = item->next;
            --self->count;
            point_addref(me);
            self->changing = 1;
            subscription_release(self, item);
            self->changing = 0;
            point_release(me);
            return ERR_ECO_SUCCESS;
        }
    }
    return ERR_ECO_VALUE_NOT_FOUND;
}

static int16_t ECOCALLMETHOD point_enum(IEcoConnectionPoint* me,
    IEcoEnumConnections** result)
{
    SortEvents* self = EVENT_OWNER(me, point);
    SortSubscription* item;
    EcoConnectionData* entry;
    IEcoEnumConnections* snapshot = 0;
    int16_t status;

    if (result == 0) return ERR_ECO_POINTER;
    *result = 0;
    if (self == 0) return ERR_ECO_POINTER;
    if (self->changing || self->owner->destroying) return ERR_ECO_FAIL;
    point_addref(me);
    self->changing = 1;
    status = enum_connections_create(self->owner->memory, self->count, &entry, &snapshot);
    if (status == ERR_ECO_SUCCESS) {
        for (item = self->subscriptions; item != 0; item = item->next) {
            *entry = item->connection;
            entry->pUnk->pVTbl->AddRef(entry->pUnk);
            ++entry;
        }
        *result = snapshot;
    }
    self->changing = 0;
    point_release(me);
    return status;
}

static IEcoConnectionPointContainerVTbl container_vtable = {
    container_query, container_addref, container_release, container_enum, container_find
};

static IEcoConnectionPointVTbl point_vtable = {
    point_interface_query, point_addref, point_release, point_iid, point_container,
    point_advise, point_unadvise, point_enum
};

static IEcoUnknownVTbl point_unknown_vtable = {
    point_unknown_query, point_unknown_addref, point_unknown_release
};

void sort_events_init(SortEvents* self, EcoObject* owner)
{
    self->container.pVTbl = &container_vtable;
    self->point.pVTbl = &point_vtable;
    self->point_unknown.pVTbl = &point_unknown_vtable;
    self->owner = owner;
    self->event_iid = &IID_IEcoLab1Events;
    self->subscriptions = 0;
    self->count = 0;
    self->next_cookie = 1;
    self->sorting = 0;
    self->changing = 0;
}

void sort_events_dispose(SortEvents* self)
{
    SortSubscription* item;

    while (self->subscriptions != 0) {
        item = self->subscriptions;
        self->subscriptions = item->next;
        --self->count;
        subscription_release(self, item);
    }
}

typedef struct SortNotification {
    IEcoEnumConnections* receivers;
    IEcoSortAndSearch* source;
} SortNotification;

static IEcoLab1Events* next_receiver(IEcoEnumConnections* entries)
{
    EcoConnectionData connection;
    IEcoLab1Events* receiver;
    int16_t status;

    while (entries->pVTbl->Next(entries, 1, &connection, 0) == ERR_ECO_SUCCESS) {
        receiver = 0;
        status = connection.pUnk->pVTbl->QueryInterface(
            connection.pUnk, &IID_IEcoLab1Events, (void**)&receiver);
        connection.pUnk->pVTbl->Release(connection.pUnk);
        if (status == ERR_ECO_SUCCESS && receiver != 0) return receiver;
    }
    return 0;
}

static void notify_begin(SortNotification* notice, size_t count)
{
    IEcoLab1Events* receiver;

    while ((receiver = next_receiver(notice->receivers)) != 0) {
        receiver->pVTbl->OnSortBegin(receiver, notice->source, count);
        receiver->pVTbl->Release(receiver);
    }
}

static void notify_stage(void* context, uint32_t span, uint32_t stride,
    const uint32_t* order, uint32_t count)
{
    SortNotification* notice = (SortNotification*)context;
    IEcoLab1Events* receiver;

    notice->receivers->pVTbl->Reset(notice->receivers);
    while ((receiver = next_receiver(notice->receivers)) != 0) {
        receiver->pVTbl->OnSortStage(receiver, notice->source, span, stride, order, count);
        receiver->pVTbl->Release(receiver);
    }
}

static void notify_end(SortNotification* notice, int16_t status)
{
    IEcoLab1Events* receiver;

    notice->receivers->pVTbl->Reset(notice->receivers);
    while ((receiver = next_receiver(notice->receivers)) != 0) {
        receiver->pVTbl->OnSortEnd(receiver, notice->source, status);
        receiver->pVTbl->Release(receiver);
    }
}

void sort_events_run(SortEvents* self, IEcoSortAndSearch* source,
    SortState* state, void* base, size_t count, size_t width, EcoCompare compare)
{
    SortNotification notice;
    EcoSortStats empty = {0, 0, 0, 0};
    int16_t status;

    if (self->sorting || self->changing || self->owner->destroying) return;
    self->sorting = 1;
    eco_public_addref(self->owner);
    if (self->count == 0) {
        sort_state_run(state, self->owner->memory, base, count, width, compare);
    }
    else {
        notice.source = source;
        status = point_enum(&self->point, &notice.receivers);
        if (status == ERR_ECO_SUCCESS) {
            notify_begin(&notice, count);
            state->observe_stage = notify_stage;
            state->observer_context = &notice;
            sort_state_run(state, self->owner->memory, base, count, width, compare);
            state->observe_stage = 0;
            state->observer_context = 0;
            notify_end(&notice, state->last_status);
            notice.receivers->pVTbl->Release(notice.receivers);
        }
        else {
            state->statistics = empty;
            state->last_status = status;
        }
    }
    self->sorting = 0;
    eco_public_release(self->owner);
}
