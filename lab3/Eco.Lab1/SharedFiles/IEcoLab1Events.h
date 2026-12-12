#ifndef __I_ECO_LAB1_EVENTS_H__
#define __I_ECO_LAB1_EVENTS_H__

#include "IEcoSortAndSearch.h"

#ifndef __IID_IEcoLab1Events
static const UGUID IID_IEcoLab1Events = {0x01, 0x10, {0x29, 0xEF, 0x9F, 0x5A, 0xD0, 0x22, 0x46, 0xCC, 0x95, 0x19, 0xC9, 0xBC, 0x68, 0x5A, 0x5F, 0xC9}};
#endif

#define ECO_SORT_PADDING_INDEX ((uint32_t)0xFFFFFFFFUL)
#define ECO_ENUM_END ((int16_t)1)

typedef struct IEcoLab1Events* IEcoLab1EventsPtr_t;

typedef struct IEcoLab1VTblEvents {
    int16_t (ECOCALLMETHOD *QueryInterface)(IEcoLab1EventsPtr_t me, const UGUID* riid, voidptr_t* ppv);
    uint32_t (ECOCALLMETHOD *AddRef)(IEcoLab1EventsPtr_t me);
    uint32_t (ECOCALLMETHOD *Release)(IEcoLab1EventsPtr_t me);

    /* Callback arguments are borrowed until the callback returns. */
    int16_t (ECOCALLMETHOD *OnSortBegin)(IEcoLab1EventsPtr_t me, size_t count);
    int16_t (ECOCALLMETHOD *OnSortStage)(IEcoLab1EventsPtr_t me, uint32_t span, uint32_t stride,
        const uint32_t* order, uint32_t count);
    int16_t (ECOCALLMETHOD *OnSortEnd)(IEcoLab1EventsPtr_t me, int16_t status);
} IEcoLab1VTblEvents, *IEcoLab1VTblEventsPtr_t;

interface IEcoLab1Events {
    struct IEcoLab1VTblEvents *pVTbl;
} IEcoLab1Events;

#endif
