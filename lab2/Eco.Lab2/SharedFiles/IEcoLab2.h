#ifndef __I_ECOLAB2_H__
#define __I_ECOLAB2_H__

#include "IEcoBase1.h"
#ifndef __IID_IEcoLab2
static const UGUID IID_IEcoLab2 = {0x01, 0x10, {0x32, 0xA3, 0xBF, 0xB3, 0x27, 0xA3, 0x4F, 0x4A, 0x9A, 0xFD, 0x93, 0x82, 0x86, 0x79, 0x8A, 0x19}};
#endif

typedef struct IEcoLab2* IEcoLab2Ptr_t;
typedef struct IEcoLab2VTbl {
    int16_t (ECOCALLMETHOD *QueryInterface)(IEcoLab2Ptr_t me, const UGUID* riid, voidptr_t* ppv);
    uint32_t (ECOCALLMETHOD *AddRef)(IEcoLab2Ptr_t me);
    uint32_t (ECOCALLMETHOD *Release)(IEcoLab2Ptr_t me);
} IEcoLab2VTbl, *IEcoLab2VTblPtr_t;

interface IEcoLab2 {
    struct IEcoLab2VTbl *pVTbl;
} IEcoLab2;
#endif
