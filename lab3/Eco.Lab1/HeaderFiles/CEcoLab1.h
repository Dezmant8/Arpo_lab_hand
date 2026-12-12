#ifndef __C_ECOLAB1_H__
#define __C_ECOLAB1_H__

#include <stddef.h>
#include "IEcoSystem1.h"
#include "IEcoInterfaceBus1.h"
#include "IEcoEnumConnections.h"
#include "IEcoLab1Events.h"
#include "CEcoLab1EnumConnectionPoints.h"
#include "SortState.h"

#include "CEcoLab1ConnectionPoint.h"

typedef struct CEcoLab1_1F6192CF* CEcoLab1_1F6192CFPtr_t;

typedef struct CEcoLab1_1F6192CF {
    IEcoSortAndSearchVTbl* m_pVTblIEcoSortAndSearch;
    IEcoConnectionPointContainerVTbl* m_pVTblICPC;
    int16_t (ECOCALLMETHOD *Fire_OnSortBegin)(struct CEcoLab1_1F6192CF* me, size_t count);
    int16_t (ECOCALLMETHOD *Fire_OnSortStage)(struct CEcoLab1_1F6192CF* me, uint32_t span, uint32_t stride,
        const uint32_t* order, uint32_t count);
    int16_t (ECOCALLMETHOD *Fire_OnSortEnd)(struct CEcoLab1_1F6192CF* me, int16_t status);
    int16_t (ECOCALLMETHOD *Init)(CEcoLab1_1F6192CFPtr_t pCMe, IEcoUnknownPtr_t pIUnkSystem);
    int16_t (ECOCALLMETHOD *Create)(CEcoLab1_1F6192CFPtr_t pCMe, IEcoUnknownPtr_t pIUnkSystem, IEcoUnknownPtr_t pIUnkOuter);
    void (ECOCALLMETHOD *Delete)(CEcoLab1_1F6192CFPtr_t pCMe);
    uint32_t m_cRef;
    IEcoMemoryAllocator1* m_pIMem;
    IEcoSystem1* m_pISys;
    CEcoLab1_1F6192CFConnectionPoint* m_pISinkCP;
    IEcoUnknownVTbl* m_pVTblINondelegatingUnk;
    SortState state;
    int sorting;
} CEcoLab1_1F6192CF;

extern const CEcoLab1_1F6192CF g_xCEcoLab1_1F6192CF;

int16_t sort_state_run(CEcoLab1_1F6192CFPtr_t pCMe, void* base, size_t count,
    size_t width, EcoCompare compare);

#endif
