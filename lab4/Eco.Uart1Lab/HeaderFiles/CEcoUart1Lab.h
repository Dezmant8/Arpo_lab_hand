/*
 * <кодировка символов>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </кодировка символов>
 *
 * <сводка>
 *   CEcoUart1Lab
 * </сводка>
 *
 * <описание>
 *   Данный заголовок описывает реализацию компонента CEcoUart1Lab
 * </описание>
 *
 * <автор>
 *   Copyright (c) 2018 Vladimir Bashev. All rights reserved.
 * </автор>
 *
 */

#ifndef __C_ECO_UART_1_LAB_H__
#define __C_ECO_UART_1_LAB_H__

#include "IEcoUart1.h"

typedef struct CEcoUart1Lab_52B8C41D {

    /* Таблица функций интерфейса IEcoUart1 */
    IEcoUart1VTbl* m_pVTblIUart;

    /* Счетчик ссылок */
    uint32_t m_cRef;

    /* Готовность порта после Configure */
    bool_t m_ready;


} CEcoUart1Lab_52B8C41D, *CEcoUart1Lab_52B8C41DPtr;

/* Инициализация экземпляра */
int16_t ECOCALLMETHOD initCEcoUart1Lab_52B8C41D(void* me, void* pIUnkSystem);
/* Создание экземпляра */
int16_t ECOCALLMETHOD createCEcoUart1Lab_52B8C41D(void* pIUnkSystem, void* pIUnkOuter, void** ppIUart);
#endif /* __C_ECO_UART_1_LAB_H__ */
