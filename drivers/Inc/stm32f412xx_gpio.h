/*
 * stm32f412xx_gpio.h
 *
 * GPIO driver header file for STM32F412.
 * Used for bare-metal driver development.
 */

#ifndef INC_STM32F412XX_GPIO_H_
#define INC_STM32F412XX_GPIO_H_

#include "stm32f412xx.h"

/* Configuration structure for a GPIO pin */
typedef struct {
	uint8_t GPIO_PinNumber;
	uint8_t GPIO_PinMode;
	uint8_t GPIO_PinSpeed;
	uint8_t GPIO_PinPuPdControl;
	uint8_t GPIO_PinOPtype;
	uint8_t GPIO_PinAltFunMode;
}GPIO_PinConfig_t;

/* Handle structure for a GPIO pin */
typedef struct {
	GPIO_RegDef_t *pGPIOx;
	GPIO_PinConfig_t GPIO_PinConfig;
}GPIO_Handle_t;

/* GPIO pin possible numbers */
#define GPIO_PIN_0			0
#define GPIO_PIN_1			1
#define GPIO_PIN_2			2
#define GPIO_PIN_3			3
#define GPIO_PIN_4			4
#define GPIO_PIN_5			5
#define GPIO_PIN_6			6
#define GPIO_PIN_7			7
#define GPIO_PIN_8			8
#define GPIO_PIN_9			9
#define GPIO_PIN_10			10
#define GPIO_PIN_11			11
#define GPIO_PIN_12			12
#define GPIO_PIN_13			13
#define GPIO_PIN_14			14
#define GPIO_PIN_15			15

/* GPIO pin possible modes */
#define GPIO_MODE_IN 			0
#define GPIO_MODE_OUT 			1
#define GPIO_MODE_ALT_FN 		2
#define GPIO_MODE_ANALOG 		3
#define GPIO_MODE_IT_FT 		4
#define GPIO_MODE_IT_RT 		5
#define GPIO_MODE_IT_RFT 		6

/* GPIO pin possible output types */
#define GPIO_OP_TYPE_PP			0
#define GPIO_OP_TYPE_OD			1

/* GPIO pin possible speeds */
#define GPIO_SPEED_LOW			0
#define GPIO_SPEED_MEDIUM		1
#define GPIO_SPEED_FAST			2
#define GPIO_SPEED_HIGH			3

/* GPIO pin possible pull-up and pull-down configurations */
#define GPIO_NO_PUPD			0
#define GPIO_PIN_PU				1
#define GPIO_PIN_PD				2


/* Driver API */

/* Enables or disables the peripheral clock for the selected GPIO port. */
void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint8_t State);

/* Init and De-init */
/* Initializes a GPIO pin according to the configuration in the handle. */
void GPIO_Init(GPIO_Handle_t *pGPIOHandle);

/* Resets the selected GPIO port registers to their default values. */
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx);

/* Data read and write */
/* Reads the logic state of a single GPIO input pin. */
uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t pinNumber);

/* Reads the 16-bit input data register of a GPIO port. */
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx);

/* Writes a logic value to a single GPIO output pin. */
void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t pinNumber, uint8_t value);

/* Writes a 16-bit value to the GPIO output data register. */
void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t value);

/* Toggles the current logic state of a GPIO output pin. */
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t pinNumber);


/* IRQ configuration and ISR handling */
/* Enables or disables an IRQ line in the NVIC for GPIO interrupts. */
void GPIO_IRQInterruptConfig(uint8_t IRQNumber, uint8_t State);

/* Sets the priority level of a GPIO IRQ in the NVIC. */
void GPIO_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);

/* Clears the pending EXTI interrupt flag for the selected pin. */
void GPIO_IRQHandling(uint8_t pinNumber);


#endif /* INC_STM32F412XX_GPIO_H_ */
