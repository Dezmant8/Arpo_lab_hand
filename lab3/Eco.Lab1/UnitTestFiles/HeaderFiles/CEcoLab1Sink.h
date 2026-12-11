#ifndef __C_ECOLAB1_SINK_H__
#define __C_ECOLAB1_SINK_H__

#include "IEcoConnectionPointContainer.h"
#include "IEcoLab1Events.h"
#include "ErrEcoCodes.h"
#include "IEcoMemoryAllocator1.h"

#define ECOLAB1_SINK_MAX_SOURCES 2

typedef struct CEcoLab1Sink {
    IEcoLab1VTblEvents* m_pVTblIEcoLab1Events;
    int16_t (ECOCALLMETHOD *Advise)(struct CEcoLab1Sink* me, IEcoSortAndSearch* pIEcoSortAndSearch);
    int16_t (ECOCALLMETHOD *Unadvise)(struct CEcoLab1Sink* me, IEcoSortAndSearch* pIEcoSortAndSearch);
    uint32_t m_cRef;
    uint32_t m_cCookie[ECOLAB1_SINK_MAX_SOURCES];
    IEcoMemoryAllocator1* m_pIMem;
    IEcoUnknown unknown;
    IEcoUnknown* m_pISource[ECOLAB1_SINK_MAX_SOURCES];
    const char* m_Name;
    unsigned m_cStarted;
    unsigned m_cSteps;
    unsigned m_cFinished;
    int16_t m_LastStatus;
} CEcoLab1Sink, *CEcoLab1SinkPtr;

int16_t ECOCALLMETHOD createCEcoLab1Sink(IEcoMemoryAllocator1* pIMem, IEcoLab1Events** ppIEcoLab1Events);
void ECOCALLMETHOD deleteCEcoLab1Sink(IEcoLab1Events* pIEcoLab1Events);

#endif
