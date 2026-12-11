#ifndef __C_ECOLAB1_H__
#define __C_ECOLAB1_H__

#include <stddef.h>
#include "IEcoSystem1.h"
#include "IEcoInterfaceBus1.h"
#include "IEcoEnumConnections.h"
#include "IEcoLab1Events.h"
#include "CEcoLab1EnumConnectionPoints.h"
#include "SortState.h"
#include "IEcoCalculatorX.h"
#include "IEcoCalculatorY.h"

#include "CEcoLab1ConnectionPoint.h"

typedef struct CEcoLab1_1F6192CF* CEcoLab1_1F6192CFPtr_t;

typedef struct CEcoLab1_1F6192CF {
    IEcoSortAndSearchVTbl* m_pVTblIEcoSortAndSearch;
    IEcoUnknownVTbl* m_pVTblINondelegatingUnk;
    IEcoCalculatorXVTbl* m_pVTblIX;
    IEcoCalculatorYVTbl* m_pVTblIY;
    IEcoConnectionPointContainerVTbl* m_pVTblICPC;
    int16_t (ECOCALLMETHOD *Fire_OnSortBegin)(CEcoLab1_1F6192CFPtr_t, size_t);
    int16_t (ECOCALLMETHOD *Fire_OnSortStage)(CEcoLab1_1F6192CFPtr_t, uint32_t, uint32_t,
        const uint32_t*, uint32_t);
    int16_t (ECOCALLMETHOD *Fire_OnSortEnd)(CEcoLab1_1F6192CFPtr_t, int16_t);
    int16_t (ECOCALLMETHOD *Init)(CEcoLab1_1F6192CFPtr_t pCMe, IEcoUnknownPtr_t pIUnkSystem);
    int16_t (ECOCALLMETHOD *Create)(CEcoLab1_1F6192CFPtr_t pCMe, IEcoUnknownPtr_t pIUnkSystem, IEcoUnknownPtr_t pIUnkOuter);
    void (ECOCALLMETHOD *Delete)(CEcoLab1_1F6192CFPtr_t pCMe);
    uint32_t m_cRef;
    IEcoMemoryAllocator1* m_pIMem;
    IEcoSystem1* m_pISys;
    IEcoUnknown* m_pIUnkOuter;
    CEcoLab1_1F6192CFConnectionPoint* m_pISinkCP;
    IEcoCalculatorX* m_pIX;
    IEcoCalculatorY* m_pIY;
    IEcoUnknown* m_pIUnkInner;
    SortState state;
    int sorting;
} CEcoLab1_1F6192CF;

extern const CEcoLab1_1F6192CF g_xCEcoLab1_1F6192CF;

int16_t sort_state_run(CEcoLab1_1F6192CFPtr_t pCMe, void* base, size_t count,
    size_t width, EcoCompare compare);

#endif
