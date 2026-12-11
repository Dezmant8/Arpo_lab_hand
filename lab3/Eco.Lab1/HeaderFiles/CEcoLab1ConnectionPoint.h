#ifndef __C_ECOLAB1_CONNECTION_POINT_H__
#define __C_ECOLAB1_CONNECTION_POINT_H__

#include "IEcoConnectionPoint.h"
#include "IEcoConnectionPointContainer.h"
#include "IdEcoList1.h"
#include "IEcoSystem1.h"
#include "IdEcoMemoryManager1.h"

typedef struct CEcoLab1_1F6192CFConnectionPoint* CEcoLab1_1F6192CFConnectionPointPtr_t;

typedef struct CEcoLab1_1F6192CFConnectionPoint {

    IEcoConnectionPointVTbl* m_pVTblICP;
    IEcoUnknown identity;

    int16_t (ECOCALLMETHOD *Init)(CEcoLab1_1F6192CFConnectionPointPtr_t pCMe, IEcoUnknownPtr_t pIUnkSystem, IEcoConnectionPointContainer* pICPC, const UGUID* riid);
    int16_t (ECOCALLMETHOD *Create)(CEcoLab1_1F6192CFConnectionPointPtr_t pCMe, IEcoUnknownPtr_t pIUnkSystem);
    void (ECOCALLMETHOD *Delete)(CEcoLab1_1F6192CFConnectionPointPtr_t pCMe);

    IEcoConnectionPointContainer* m_pICPC;
    const UGUID* m_piid;
    uint32_t m_cNextCookie;
    IEcoList1* m_pSinkList;
    IEcoMemoryAllocator1* m_pIMem;
    IEcoSystem1* m_pISys;

} CEcoLab1_1F6192CFConnectionPoint;

extern const CEcoLab1_1F6192CFConnectionPoint g_xCEcoLab1_1F6192CFConnectionPoint;

#endif
