#ifndef __I_ECO_LAB1_EVENTS_H__
#define __I_ECO_LAB1_EVENTS_H__

#include "IEcoSortAndSearch.h"

#ifndef __IID_IEcoLab1Events
static const UGUID IID_IEcoLab1Events = {0x01, 0x10, {0xAE, 0xA8, 0xFF, 0xCC, 0x01, 0x30, 0x4B, 0x4C, 0x89, 0x06, 0xAD, 0x8C, 0xDC, 0x77, 0x79, 0xBE}};
#endif

#define ECO_SORT_PADDING_INDEX ((uint32_t)0xFFFFFFFFUL)
#define ECO_ENUM_END ((int16_t)1)

typedef struct IEcoLab1Events* IEcoLab1EventsPtr_t;

typedef struct IEcoLab1VTblEvents {
    int16_t (ECOCALLMETHOD *QueryInterface)(IEcoLab1EventsPtr_t me, const UGUID* riid, voidptr_t* ppv);
    uint32_t (ECOCALLMETHOD *AddRef)(IEcoLab1EventsPtr_t me);
    uint32_t (ECOCALLMETHOD *Release)(IEcoLab1EventsPtr_t me);

    /* Callback arguments are borrowed until the callback returns. */
    void (ECOCALLMETHOD *OnSortBegin)(IEcoLab1EventsPtr_t me,
        IEcoSortAndSearch* source, size_t count);
    void (ECOCALLMETHOD *OnSortStage)(IEcoLab1EventsPtr_t me,
        IEcoSortAndSearch* source, uint32_t span, uint32_t stride,
        const uint32_t* order, uint32_t count);
    void (ECOCALLMETHOD *OnSortEnd)(IEcoLab1EventsPtr_t me,
        IEcoSortAndSearch* source, int16_t status);
} IEcoLab1VTblEvents, *IEcoLab1VTblEventsPtr_t;

interface IEcoLab1Events {
    struct IEcoLab1VTblEvents *pVTbl;
} IEcoLab1Events;

#endif
