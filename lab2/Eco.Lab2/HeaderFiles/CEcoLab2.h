#ifndef __C_ECOLAB2_H__
#define __C_ECOLAB2_H__

#include <stddef.h>
#include "IEcoSystem1.h"
#include "IEcoInterfaceBus1.h"
#include "IdEcoMemoryManager1.h"
#include "IEcoLab2.h"
#include "IEcoCalculatorX.h"
#include "IEcoCalculatorY.h"

typedef struct CEcoLab2_07CA864B* CEcoLab2_07CA864BPtr_t;

typedef struct CEcoLab2_07CA864B {
    IEcoLab2VTbl* m_pVTblIEcoLab2;
    IEcoUnknownVTbl* m_pVTblINondelegatingUnk;
    IEcoCalculatorXVTbl* m_pVTblIX;
    IEcoCalculatorYVTbl* m_pVTblIY;
    int16_t (ECOCALLMETHOD *Init)(CEcoLab2_07CA864BPtr_t pCMe, IEcoUnknownPtr_t pIUnkSystem);
    int16_t (ECOCALLMETHOD *Create)(CEcoLab2_07CA864BPtr_t pCMe, IEcoUnknownPtr_t pIUnkSystem, IEcoUnknownPtr_t pIUnkOuter);
    void (ECOCALLMETHOD *Delete)(CEcoLab2_07CA864BPtr_t pCMe);
    uint32_t m_cRef;
    IEcoMemoryAllocator1* m_pIMem;
    IEcoSystem1* m_pISys;
    IEcoUnknown* m_pIUnkInner;
    IEcoCalculatorX* m_pIX;
    IEcoCalculatorY* m_pIY;
} CEcoLab2_07CA864B;

extern const CEcoLab2_07CA864B g_xCEcoLab2_07CA864B;

#endif
