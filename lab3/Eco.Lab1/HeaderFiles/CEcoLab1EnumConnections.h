#ifndef __C_ECOLAB1_ENUM_CONNECTIONS_H__
#define __C_ECOLAB1_ENUM_CONNECTIONS_H__

#include "IEcoEnumConnections.h"
#include "IdEcoList1.h"
#include "IEcoSystem1.h"
#include "IdEcoMemoryManager1.h"

typedef struct CEcoLab1_1F6192CFEnumConnections* CEcoLab1_1F6192CFEnumConnectionsPtr_t;

typedef struct CEcoLab1_1F6192CFEnumConnections {

    IEcoEnumConnectionsVTbl* m_pVTblIEC;
    IEcoUnknown identity;

    int16_t (ECOCALLMETHOD *Init)(CEcoLab1_1F6192CFEnumConnectionsPtr_t pCMe, IEcoUnknownPtr_t pIUnkSystem, IEcoList1* pIList);
    int16_t (ECOCALLMETHOD *Create)(CEcoLab1_1F6192CFEnumConnectionsPtr_t pCMe, IEcoUnknownPtr_t pIUnkSystem);
    void (ECOCALLMETHOD *Delete)(CEcoLab1_1F6192CFEnumConnectionsPtr_t pCMe);

    uint32_t m_cRef;
    IEcoList1* m_pSinkList;
    uint32_t m_cIndex;
    IEcoMemoryAllocator1* m_pIMem;
    IEcoSystem1* m_pISys;

} CEcoLab1_1F6192CFEnumConnections;

extern const CEcoLab1_1F6192CFEnumConnections g_xCEcoLab1_1F6192CFEnumConnections;

#endif
