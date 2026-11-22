#include "LabConstructors.h"

#if ARPO_SERVER == 1
#define MODULE_NAME "Eco.Lab1"
#elif ARPO_SERVER == 2
#define MODULE_NAME "Eco.Lab2"
#else
#error Select the server to build
#endif

typedef struct ModuleFactory {
    IEcoComponentFactory iface;
    IEcoUnknown unknown;
    uint32_t references;
} ModuleFactory;

static uint32_t addref(ModuleFactory* factory)
{
    return factory != 0 ? ++factory->references : 0;
}

static uint32_t release(ModuleFactory* factory)
{
    if (factory == 0) return 0;
    if (factory->references != 0) --factory->references;
    return factory->references;
}

static int16_t query(ModuleFactory* factory, const UGUID* iid, void** result)
{
    if (result == 0) {
        return ERR_ECO_POINTER;
    }
    *result = 0;
    if (factory == 0 || iid == 0) {
        return ERR_ECO_POINTER;
    }
    if (IsEqualUGUID(iid, &IID_IEcoUnknown)) {
        *result = &factory->unknown;
    }
    else if (IsEqualUGUID(iid, &IID_IEcoComponentFactory)) {
        *result = &factory->iface;
    }
    else {
        return ERR_ECO_NOINTERFACE;
    }
    addref(factory);
    return ERR_ECO_SUCCESS;
}

static uint32_t ECOCALLMETHOD factory_addref(IEcoComponentFactory* me)
{
    return addref((ModuleFactory*)me);
}

static uint32_t ECOCALLMETHOD factory_release(IEcoComponentFactory* me)
{
    return release((ModuleFactory*)me);
}

static int16_t ECOCALLMETHOD factory_query(IEcoComponentFactory* me,
    const UGUID* iid, void** result)
{
    return query((ModuleFactory*)me, iid, result);
}

static uint32_t ECOCALLMETHOD unknown_addref(IEcoUnknown* me)
{
    return addref(me != 0 ? ECO_OWNER(me, ModuleFactory, unknown) : 0);
}

static uint32_t ECOCALLMETHOD unknown_release(IEcoUnknown* me)
{
    return release(me != 0 ? ECO_OWNER(me, ModuleFactory, unknown) : 0);
}

static int16_t ECOCALLMETHOD unknown_query(IEcoUnknown* me,
    const UGUID* iid, void** result)
{
    return query(me != 0 ? ECO_OWNER(me, ModuleFactory, unknown) : 0, iid, result);
}

static int16_t ECOCALLMETHOD factory_allocate(IEcoComponentFactory* me,
    IEcoUnknown* system, IEcoUnknown* outer, const UGUID* iid, void** result)
{
    EcoObject* object = 0;
    IEcoUnknown* inner;
    int16_t status;

    if (result == 0) {
        return ERR_ECO_POINTER;
    }
    *result = 0;
    if (me == 0 || system == 0 || iid == 0) {
        return ERR_ECO_POINTER;
    }
    if (outer != 0 && !IsEqualUGUID(iid, &IID_IEcoUnknown)) {
        return ERR_ECO_NOAGGREGATION;
    }
    status = lab_allocate(system, outer, &object);
    if (status != ERR_ECO_SUCCESS) {
        return status;
    }
    inner = &object->inner;
    status = me->pVTbl->Init(me, system, inner);
    if (status == ERR_ECO_SUCCESS) {
        status = inner->pVTbl->QueryInterface(inner, iid, result);
    }
    inner->pVTbl->Release(inner);
    return status;
}

static int16_t ECOCALLMETHOD factory_initialize(IEcoComponentFactory* me,
    IEcoUnknown* system, void* instance)
{
    EcoObject* object;
    int16_t status;

    if (me == 0 || system == 0 || instance == 0) {
        return ERR_ECO_POINTER;
    }
    object = ECO_OWNER(instance, EcoObject, inner);
    if (object->initialized) {
        return ERR_ECO_SUCCESS;
    }
    status = lab_initialize(object);
    if (status == ERR_ECO_SUCCESS) {
        object->initialized = 1;
    }
    return status;
}

static char_t* ECOCALLMETHOD factory_name(IEcoComponentFactory* me)
{
    return me != 0 ? MODULE_NAME : 0;
}

static char_t* ECOCALLMETHOD factory_version(IEcoComponentFactory* me)
{
    return me != 0 ? "1.0.0" : 0;
}

static char_t* ECOCALLMETHOD factory_manufacturer(IEcoComponentFactory* me)
{
    return me != 0 ? "ARPO" : 0;
}

static IEcoComponentFactoryVTbl factory_vtable = {
    factory_query, factory_addref, factory_release,
    factory_allocate, factory_initialize,
    factory_name, factory_version, factory_manufacturer
};

static IEcoUnknownVTbl unknown_vtable = {
    unknown_query, unknown_addref, unknown_release
};

ECO_EXPORT IEcoComponentFactory* ECOCALLMETHOD GetIEcoComponentFactoryPtr(void)
{
    static ModuleFactory factory = {{&factory_vtable}, {&unknown_vtable}, 1};

    return &factory.iface;
}
