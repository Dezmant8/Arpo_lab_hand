/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   IdEcoUart1Lab
 * </сводка>
 *
 * <описание>
 *   Данный заголовок описывает интерфейс IdEcoUart1Lab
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

#ifndef __ID_ECO_UART_1_LAB_H__
#define __ID_ECO_UART_1_LAB_H__

#include "IEcoBase1.h"
#include "IEcoUart1.h"

/* EcoUart1Lab CID = {ABEAF600-61DB-4BD9-9069-992F52B8C41D} */
#ifndef __CID_EcoUart1Lab
static const UGUID CID_EcoUart1Lab = {0x01, 0x10, {0xAB, 0xEA, 0xF6, 0x00, 0x61, 0xDB, 0x4B, 0xD9, 0x90, 0x69, 0x99, 0x2F, 0x52, 0xB8, 0xC4, 0x1D} };
#endif /* __CID_EcoUart1Lab */

/* Фабрика компонента для динамической и статической компановки */
#ifdef ECO_DLL
ECO_EXPORT IEcoComponentFactory* ECOCALLMETHOD GetIEcoComponentFactoryPtr();
#elif ECO_LIB
extern IEcoComponentFactory* GetIEcoComponentFactoryPtr_ABEAF60061DB4BD99069992F52B8C41D;
#endif

#endif /* __ID_ECO_UART_1_LAB_H__ */
