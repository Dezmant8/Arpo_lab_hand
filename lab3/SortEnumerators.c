#include "SortEvents.h"

typedef struct SortEnumerator {
    IEcoUnknown identity;
    IEcoEnumConnections connections;
    IEcoEnumConnectionPoints points;
    IEcoMemoryAllocator1* memory;
    IEcoConnectionPoint* point;
    uint32_t references;
    uint32_t count;
    uint32_t cursor;
} SortEnumerator;

static EcoConnectionData* enum_entries(SortEnumerator* self)
{
    return (EcoConnectionData*)(self + 1);
}

static int16_t enum_query(SortEnumerator* self, const UGUID* iid, void** result)
{
    if (result == 0) return ERR_ECO_POINTER;
    *result = 0;
    if (self == 0 || iid == 0) return ERR_ECO_POINTER;
    if (IsEqualUGUID(iid, &IID_IEcoUnknown)) {
        *result = &self->identity;
    }
    else if (self->point != 0 && IsEqualUGUID(iid, &IID_IEcoEnumConnectionPoints)) {
        *result = &self->points;
    }
    else if (self->point == 0 && IsEqualUGUID(iid, &IID_IEcoEnumConnections)) {
        *result = &self->connections;
    }
    else {
        return ERR_ECO_NOINTERFACE;
    }
    ++self->references;
    return ERR_ECO_SUCCESS;
}

static uint32_t enum_addref(SortEnumerator* self)
{
    return self != 0 ? ++self->references : 0;
}

static uint32_t enum_release(SortEnumerator* self)
{
    IEcoMemoryAllocator1* memory;
    IEcoUnknown* sink;
    uint32_t index;

    if (self == 0) return 0;
    if (--self->references != 0) return self->references;
    memory = self->memory;
    if (self->point != 0) {
        self->point->pVTbl->Release(self->point);
    }
    else {
        for (index = 0; index < self->count; ++index) {
            sink = enum_entries(self)[index].pUnk;
            sink->pVTbl->Release(sink);
        }
    }
    memory->pVTbl->Free(memory, self);
    memory->pVTbl->Release(memory);
    return 0;
}

#define ENUM_OWNER(me, member) ((me) ? ECO_OWNER(me, SortEnumerator, member) : 0)

static int16_t ECOCALLMETHOD identity_query(IEcoUnknown* me,
    const UGUID* iid, void** result)
{
    return enum_query(ENUM_OWNER(me, identity), iid, result);
}

static uint32_t ECOCALLMETHOD identity_addref(IEcoUnknown* me)
{
    return enum_addref(ENUM_OWNER(me, identity));
}

static uint32_t ECOCALLMETHOD identity_release(IEcoUnknown* me)
{
    return enum_release(ENUM_OWNER(me, identity));
}

static int16_t ECOCALLMETHOD connections_query(IEcoEnumConnections* me,
    const UGUID* iid, void** result)
{
    return enum_query(ENUM_OWNER(me, connections), iid, result);
}

static uint32_t ECOCALLMETHOD connections_addref(IEcoEnumConnections* me)
{
    return enum_addref(ENUM_OWNER(me, connections));
}

static uint32_t ECOCALLMETHOD connections_release(IEcoEnumConnections* me)
{
    return enum_release(ENUM_OWNER(me, connections));
}

static int16_t ECOCALLMETHOD points_query(IEcoEnumConnectionPoints* me,
    const UGUID* iid, void** result)
{
    return enum_query(ENUM_OWNER(me, points), iid, result);
}

static uint32_t ECOCALLMETHOD points_addref(IEcoEnumConnectionPoints* me)
{
    return enum_addref(ENUM_OWNER(me, points));
}

static uint32_t ECOCALLMETHOD points_release(IEcoEnumConnectionPoints* me)
{
    return enum_release(ENUM_OWNER(me, points));
}

static uint32_t enum_advance(SortEnumerator* self, uint32_t requested)
{
    uint32_t available = self->count - self->cursor;
    uint32_t taken = requested < available ? requested : available;

    self->cursor += taken;
    return taken;
}

static int16_t enum_skip(SortEnumerator* self, uint32_t count)
{
    if (self == 0) return ERR_ECO_POINTER;
    return enum_advance(self, count) == count ? ERR_ECO_SUCCESS : ECO_ENUM_END;
}

static int16_t enum_reset(SortEnumerator* self)
{
    if (self == 0) return ERR_ECO_POINTER;
    self->cursor = 0;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD connections_next(IEcoEnumConnections* me,
    uint32_t count, EcoConnectionData* result, uint32_t* fetched)
{
    SortEnumerator* self = ENUM_OWNER(me, connections);
    EcoConnectionData* entry;
    uint32_t first;
    uint32_t available;
    uint32_t taken = 0;

    if (fetched != 0) *fetched = 0;
    if (self == 0 || (count != 0 && result == 0)) return ERR_ECO_POINTER;
    if (count > 1 && fetched == 0) return ERR_ECO_POINTER;
    enum_addref(self);
    first = self->cursor;
    available = enum_advance(self, count);
    while (taken < available) {
        entry = &enum_entries(self)[first + taken];
        entry->pUnk->pVTbl->AddRef(entry->pUnk);
        result[taken] = *entry;
        ++taken;
    }

    if (fetched != 0) *fetched = taken;
    enum_release(self);
    return taken == count ? ERR_ECO_SUCCESS : ECO_ENUM_END;
}

static int16_t ECOCALLMETHOD points_next(IEcoEnumConnectionPoints* me,
    uint32_t count, IEcoConnectionPoint** result, uint32_t* fetched)
{
    SortEnumerator* self = ENUM_OWNER(me, points);
    uint32_t taken;

    if (fetched != 0) *fetched = 0;
    if (self == 0 || (count != 0 && result == 0)) return ERR_ECO_POINTER;
    if (count > 1 && fetched == 0) return ERR_ECO_POINTER;
    taken = enum_advance(self, count);
    if (taken != 0) {
        *result = self->point;
        self->point->pVTbl->AddRef(self->point);
    }
    if (fetched != 0) *fetched = taken;
    return taken == count ? ERR_ECO_SUCCESS : ECO_ENUM_END;
}

static int16_t ECOCALLMETHOD connections_skip(IEcoEnumConnections* me, uint32_t count)
{
    return enum_skip(ENUM_OWNER(me, connections), count);
}

static int16_t ECOCALLMETHOD points_skip(IEcoEnumConnectionPoints* me, uint32_t count)
{
    return enum_skip(ENUM_OWNER(me, points), count);
}

static int16_t ECOCALLMETHOD connections_reset(IEcoEnumConnections* me)
{
    return enum_reset(ENUM_OWNER(me, connections));
}

static int16_t ECOCALLMETHOD points_reset(IEcoEnumConnectionPoints* me)
{
    return enum_reset(ENUM_OWNER(me, points));
}

static int16_t ECOCALLMETHOD connections_clone(IEcoEnumConnections* me,
    IEcoEnumConnections** result)
{
    SortEnumerator* self = ENUM_OWNER(me, connections);
    EcoConnectionData* entries;
    IEcoEnumConnections* clone = 0;
    uint32_t cursor;
    uint32_t index;
    int16_t status;

    if (result == 0) return ERR_ECO_POINTER;
    *result = 0;
    if (self == 0) return ERR_ECO_POINTER;
    enum_addref(self);
    cursor = self->cursor;
    status = enum_connections_create(self->memory, self->count, &entries, &clone);
    if (status == ERR_ECO_SUCCESS) {
        for (index = 0; index < self->count; ++index) {
            entries[index] = enum_entries(self)[index];
            entries[index].pUnk->pVTbl->AddRef(entries[index].pUnk);
        }
        ENUM_OWNER(clone, connections)->cursor = cursor;
        *result = clone;
    }
    enum_release(self);
    return status;
}

static int16_t ECOCALLMETHOD points_clone(IEcoEnumConnectionPoints* me,
    IEcoEnumConnectionPoints** result)
{
    SortEnumerator* self = ENUM_OWNER(me, points);
    IEcoEnumConnectionPoints* clone = 0;
    uint32_t cursor;
    int16_t status;

    if (result == 0) return ERR_ECO_POINTER;
    *result = 0;
    if (self == 0) return ERR_ECO_POINTER;
    enum_addref(self);
    cursor = self->cursor;
    status = enum_points_create(self->memory, self->point, &clone);
    if (status == ERR_ECO_SUCCESS) {
        ENUM_OWNER(clone, points)->cursor = cursor;
        *result = clone;
    }
    enum_release(self);
    return status;
}

static IEcoUnknownVTbl identity_vtable = {
    identity_query, identity_addref, identity_release
};

static IEcoEnumConnectionsVTbl connections_vtable = {
    connections_query, connections_addref, connections_release,
    connections_next, connections_skip, connections_reset, connections_clone
};

static IEcoEnumConnectionPointsVTbl points_vtable = {
    points_query, points_addref, points_release,
    points_next, points_skip, points_reset, points_clone
};

static SortEnumerator* enum_create(IEcoMemoryAllocator1* memory, uint32_t extra)
{
    SortEnumerator* self = (SortEnumerator*)memory->pVTbl->Alloc(memory,
        (uint32_t)sizeof(SortEnumerator) + extra);

    if (self == 0) return 0;
    memory->pVTbl->AddRef(memory);
    self->memory = memory;
    self->identity.pVTbl = &identity_vtable;
    self->references = 1;
    self->cursor = 0;
    return self;
}

int16_t enum_points_create(IEcoMemoryAllocator1* memory,
    IEcoConnectionPoint* point, IEcoEnumConnectionPoints** result)
{
    SortEnumerator* self = enum_create(memory, 0);

    if (self == 0) return ERR_ECO_OUTOFMEMORY;
    self->points.pVTbl = &points_vtable;
    self->point = point;
    self->count = 1;
    point->pVTbl->AddRef(point);
    *result = &self->points;
    return ERR_ECO_SUCCESS;
}

int16_t enum_connections_create(IEcoMemoryAllocator1* memory, uint32_t count,
    EcoConnectionData** entries, IEcoEnumConnections** result)
{
    SortEnumerator* self;

    if (count > (0xFFFFFFFFUL - sizeof(SortEnumerator)) / sizeof(EcoConnectionData)) {
        return ERR_ECO_OUTOFMEMORY;
    }
    self = enum_create(memory, (uint32_t)(count * sizeof(EcoConnectionData)));
    if (self == 0) return ERR_ECO_OUTOFMEMORY;
    self->connections.pVTbl = &connections_vtable;
    self->point = 0;
    self->count = count;
    *entries = enum_entries(self);
    *result = &self->connections;
    return ERR_ECO_SUCCESS;
}
