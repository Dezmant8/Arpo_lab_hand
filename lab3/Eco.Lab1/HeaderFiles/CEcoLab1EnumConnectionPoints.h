#ifndef __C_ECOLAB1_ENUM_CONNECTION_POINTS_H__
#define __C_ECOLAB1_ENUM_CONNECTION_POINTS_H__

#include "IEcoSystem1.h"
#include "IEcoEnumConnectionPoints.h"
#include "IdEcoList1.h"
#include "IdEcoMemoryManager1.h"

typedef struct CEcoLab1_1F6192CFEnumConnectionPoints* CEcoLab1_1F6192CFEnumConnectionPointsPtr_t;

typedef struct CEcoLab1_1F6192CFEnumConnectionPoints {

    IEcoEnumConnectionPointsVTbl* m_pVTblIECP;
    IEcoUnknown identity;

    int16_t (ECOCALLMETHOD *Init)(CEcoLab1_1F6192CFEnumConnectionPointsPtr_t pCMe, IEcoUnknownPtr_t pIUnkSystem, struct IEcoConnectionPoint *pCP);
    int16_t (ECOCALLMETHOD *Create)(CEcoLab1_1F6192CFEnumConnectionPointsPtr_t pCMe, IEcoUnknownPtr_t pIUnkSystem);
    void (ECOCALLMETHOD *Delete)(CEcoLab1_1F6192CFEnumConnectionPointsPtr_t pCMe);

    uint32_t m_cRef;
    uint32_t m_cIndex;
    IEcoList1* m_List;
    IEcoMemoryAllocator1* m_pIMem;
    IEcoSystem1* m_pISys;

} CEcoLab1_1F6192CFEnumConnectionPoints;

extern const CEcoLab1_1F6192CFEnumConnectionPoints g_xCEcoLab1_1F6192CFEnumConnectionPoints;

#endif
