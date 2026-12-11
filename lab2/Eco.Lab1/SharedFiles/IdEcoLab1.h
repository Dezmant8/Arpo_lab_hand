#ifndef __ID_ECOLAB1_H__
#define __ID_ECOLAB1_H__

#include "IEcoBase1.h"
#include "IEcoSortAndSearch.h"

#ifndef __CID_EcoLab1
static const UGUID CID_EcoLab1 = {0x01, 0x10, {0x7D, 0xCE, 0x63, 0x11, 0xC3, 0x5A, 0x54, 0x97, 0xA9, 0xFC, 0xE0, 0x93, 0x1F, 0x61, 0x92, 0xCF}};
#endif

#ifdef ECO_DLL
ECO_EXPORT IEcoComponentFactory* ECOCALLMETHOD GetIEcoComponentFactoryPtr(void);
#elif ECO_LIB
extern IEcoComponentFactory* GetIEcoComponentFactoryPtr_7DCE6311C35A5497A9FCE0931F6192CF;
#endif

#endif
