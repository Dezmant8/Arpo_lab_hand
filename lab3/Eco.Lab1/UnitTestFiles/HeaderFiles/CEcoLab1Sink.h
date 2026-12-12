#ifndef __C_ECOLAB1_SINK_H__
#define __C_ECOLAB1_SINK_H__

#include "IEcoConnectionPointContainer.h"
#include "IEcoLab1Events.h"
#include "ErrEcoCodes.h"
#include "IEcoMemoryAllocator1.h"

typedef struct CEcoLab1Sink {
    IEcoLab1VTblEvents* m_pVTblIEcoLab1Events;
    int16_t (ECOCALLMETHOD *Advise)(struct CEcoLab1Sink* me, IEcoSortAndSearch* pIEcoLab1);
    int16_t (ECOCALLMETHOD *Unadvise)(struct CEcoLab1Sink* me, IEcoSortAndSearch* pIEcoLab1);
    uint32_t m_cRef;
    uint32_t m_cCookie;
    IEcoMemoryAllocator1* m_pIMem;
    IEcoUnknown unknown;
    uint32_t m_iStep;
} CEcoLab1Sink, *CEcoLab1SinkPtr;

int16_t ECOCALLMETHOD createCEcoLab1Sink(IEcoMemoryAllocator1* pIMem, IEcoLab1Events** ppIEcoLab1Events);
void ECOCALLMETHOD deleteCEcoLab1Sink(IEcoLab1Events* pIEcoLab1Events);

#endif
