#ifndef __ID_ECOLAB2_H__
#define __ID_ECOLAB2_H__

#include "IEcoBase1.h"
#include "IEcoLab2.h"

#ifndef __CID_EcoLab2
static const UGUID CID_EcoLab2 = {0x01, 0x10, {0xC1, 0xD0, 0xD1, 0x06, 0x4B, 0x16, 0x51, 0x77, 0xA5, 0x68, 0xB0, 0x03, 0x07, 0xCA, 0x86, 0x4B}};
#endif

#ifdef ECO_DLL
ECO_EXPORT IEcoComponentFactory* ECOCALLMETHOD GetIEcoComponentFactoryPtr(void);
#elif ECO_LIB
extern IEcoComponentFactory* GetIEcoComponentFactoryPtr_C1D0D1064B165177A568B00307CA864B;
#endif

#endif
