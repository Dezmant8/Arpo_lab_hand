#ifndef ARPO_I_ECO_LAB1_EVENTS_H
#define ARPO_I_ECO_LAB1_EVENTS_H

#include "IEcoSortAndSearch.h"

static const UGUID IID_IEcoLab1Events = {0x01, 0x10, {
    0xAF, 0x16, 0x44, 0x1B, 0x1C, 0xC7, 0x42, 0x4B,
    0xB9, 0xAF, 0x31, 0x87, 0x10, 0xB5, 0x63, 0x11}};

#define ECO_SORT_PADDING_INDEX ((uint32_t)0xFFFFFFFFUL)
#define ECO_ENUM_END ((int16_t)1)

typedef struct IEcoLab1Events IEcoLab1Events;

typedef struct IEcoLab1EventsVTbl {
    int16_t (ECOCALLMETHOD *QueryInterface)(IEcoLab1Events* me,
        const UGUID* iid, void** result);
    uint32_t (ECOCALLMETHOD *AddRef)(IEcoLab1Events* me);
    uint32_t (ECOCALLMETHOD *Release)(IEcoLab1Events* me);

    /* Callback arguments are borrowed until the callback returns. */
    void (ECOCALLMETHOD *OnSortBegin)(IEcoLab1Events* me,
        IEcoSortAndSearch* source, size_t count);
    void (ECOCALLMETHOD *OnSortStage)(IEcoLab1Events* me,
        IEcoSortAndSearch* source, uint32_t span, uint32_t stride,
        const uint32_t* order, uint32_t count);
    void (ECOCALLMETHOD *OnSortEnd)(IEcoLab1Events* me,
        IEcoSortAndSearch* source, int16_t status);
} IEcoLab1EventsVTbl;

struct IEcoLab1Events {
    IEcoLab1EventsVTbl* pVTbl;
};

#endif
