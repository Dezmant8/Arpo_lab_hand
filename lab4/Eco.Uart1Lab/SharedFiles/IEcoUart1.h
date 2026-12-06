/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   IEcoUart1
 * </сводка>
 *
 * <описание>
 *   Данный заголовок описывает интерфейс IEcoUart1
 * </описание>
 *
 * <ссылка>
 *
 * </ссылка>
 *
 * <автор>
 *   Copyright (c) 2018 Vladimir Bashev. All rights reserved.
 * </автор>
 *
 */

#ifndef __I_ECO_UART_1_H__
#define __I_ECO_UART_1_H__

#include "IEcoBase1.h"

/* IEcoUart1 IID = {F4B28F64-767E-4FD4-85B8-9CB738931F64} */
#ifndef __IID_IEcoUart1
static const UGUID IID_IEcoUart1 = {0x01, 0x10, {0xF4, 0xB2, 0x8F, 0x64, 0x76, 0x7E, 0x4F, 0xD4, 0x85, 0xB8, 0x9C, 0xB7, 0x38, 0x93, 0x1F, 0x64} };
#endif /* __IID_IEcoUart1 */

#define ECO_UART_AGAIN ((int16_t)1)

typedef struct IEcoUart1* IEcoUart1Ptr_t;

typedef struct IEcoUart1VTbl {

    /* IEcoUnknown */
    int16_t (ECOCALLMETHOD *QueryInterface)(/* in */ IEcoUart1Ptr_t me, /* in */ const UGUID* riid, /* out */ voidptr_t* ppv);
    uint32_t (ECOCALLMETHOD *AddRef)(/* in */ IEcoUart1Ptr_t me);
    uint32_t (ECOCALLMETHOD *Release)(/* in */ IEcoUart1Ptr_t me);

    /* 8 data bits, one stop bit, no parity. Input clock is in Hz. */
    int16_t (ECOCALLMETHOD *Configure)(IEcoUart1Ptr_t me, uint32_t clockHz, uint32_t baud);
    /* Return ECO_UART_AGAIN when the FIFO cannot transfer a byte yet. */
    int16_t (ECOCALLMETHOD *TryWrite)(IEcoUart1Ptr_t me, uint8_t value);
    int16_t (ECOCALLMETHOD *TryRead)(IEcoUart1Ptr_t me, uint8_t* value);

} IEcoUart1VTbl, *IEcoUart1VTblPtr;

interface IEcoUart1 {
    struct IEcoUart1VTbl *pVTbl;
} IEcoUart1;

#endif /* __I_ECO_UART_1_H__ */
