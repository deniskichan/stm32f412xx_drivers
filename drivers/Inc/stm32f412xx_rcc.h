/*
 * stm32f412xx_rcc.h
 *
 * RCC helper API for computing peripheral clock values.
 */

#ifndef INC_STM32F412XX_RCC_H_
#define INC_STM32F412XX_RCC_H_

#include "stm32f412xx.h"

/* Returns current APB1 peripheral clock value (Hz). */
uint32_t RCC_GetPCLK1Value(void);

/* Returns current APB2 peripheral clock value (Hz). */
uint32_t RCC_GetPCLK2Value(void);

#endif /* INC_STM32F412XX_RCC_H_ */
