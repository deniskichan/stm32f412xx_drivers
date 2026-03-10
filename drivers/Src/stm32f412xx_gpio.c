/*
 * GPIO Peripheral Driver. Provides functions for GPIO peripheral clock control,
 * initialization, de-initialization, data read/write, and IRQ handling
 */


#include "stm32f412xx_gpio.h"


void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint8_t State) {
	if (State == ENABLE) {
		if (pGPIOx == GPIOA)
			GPIOA_PCLK_EN();
		else if (pGPIOx == GPIOB)
			GPIOB_PCLK_EN();
		else if (pGPIOx == GPIOC)
			GPIOC_PCLK_EN();
		else if (pGPIOx == GPIOD)
			GPIOD_PCLK_EN();
		else if (pGPIOx == GPIOE)
			GPIOE_PCLK_EN();
		else if (pGPIOx == GPIOF)
			GPIOF_PCLK_EN();
		else if (pGPIOx == GPIOG)
			GPIOG_PCLK_EN();
		else if (pGPIOx == GPIOH)
			GPIOH_PCLK_EN();
	} else {
		if (pGPIOx == GPIOA)
			GPIOA_PCLK_DI();
		else if (pGPIOx == GPIOB)
			GPIOB_PCLK_DI();
		else if (pGPIOx == GPIOC)
			GPIOC_PCLK_DI();
		else if (pGPIOx == GPIOD)
			GPIOD_PCLK_DI();
		else if (pGPIOx == GPIOE)
			GPIOE_PCLK_DI();
		else if (pGPIOx == GPIOF)
			GPIOF_PCLK_DI();
		else if (pGPIOx == GPIOG)
			GPIOG_PCLK_DI();
		else if (pGPIOx == GPIOH)
			GPIOH_PCLK_DI();
	}
}

void GPIO_Init(GPIO_Handle_t *pGPIOHandle) {

	GPIO_PeriClockControl(pGPIOHandle->pGPIOx, ENABLE);

	uint32_t temp = 0;
	uint8_t twoBitPinNumberShift = 2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber;
	if (pGPIOHandle->GPIO_PinConfig.GPIO_PinMode <= GPIO_MODE_ANALOG) {
		temp = pGPIOHandle->GPIO_PinConfig.GPIO_PinMode << twoBitPinNumberShift;
		pGPIOHandle->pGPIOx->MODER &= ~(0x3 << twoBitPinNumberShift);
		pGPIOHandle->pGPIOx->MODER |= temp;

	} else {
		if (pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_FT) {
			EXTI->FTSR |= (0x1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
			EXTI->RTSR &= ~(0x1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
		} else if (pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_RT) {
			EXTI->RTSR |= (0x1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
			EXTI->FTSR &= ~(0x1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
		}else if (pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_RFT) {
			EXTI->RTSR |= (0x1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
			EXTI->FTSR |= (0x1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
		}

		if (pGPIOHandle->pGPIOx == GPIOA)
			temp = EXTI_GPIOA;
		else if (pGPIOHandle->pGPIOx == GPIOB)
			temp = EXTI_GPIOB;
		else if (pGPIOHandle->pGPIOx == GPIOC)
			temp = EXTI_GPIOC;
		else if (pGPIOHandle->pGPIOx == GPIOD)
			temp = EXTI_GPIOD;
		else if (pGPIOHandle->pGPIOx == GPIOE)
			temp = EXTI_GPIOE;
		else if (pGPIOHandle->pGPIOx == GPIOF)
			temp = EXTI_GPIOF;
		else if (pGPIOHandle->pGPIOx == GPIOG)
			temp = EXTI_GPIOG;

		uint8_t extiCrRegIndex = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber / 4;
		uint8_t extiCrRegShift = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber % 4;

		SYSCFG_PCLK_EN();
		SYSCFG->EXTICR[extiCrRegIndex] |= (temp << (extiCrRegShift * 4));

		EXTI->IMR |= (0x1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
	}

	temp = pGPIOHandle->GPIO_PinConfig.GPIO_PinSpeed << twoBitPinNumberShift;
	pGPIOHandle->pGPIOx->OSPEEDR &= ~(0x3 << twoBitPinNumberShift);
	pGPIOHandle->pGPIOx->OSPEEDR |= temp;

	temp = pGPIOHandle->GPIO_PinConfig.GPIO_PinPuPdControl << twoBitPinNumberShift;
	pGPIOHandle->pGPIOx->PUPDR &= ~(0x3 << twoBitPinNumberShift);
	pGPIOHandle->pGPIOx->PUPDR |= temp;

	temp = pGPIOHandle->GPIO_PinConfig.GPIO_PinOPtype << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber;
	pGPIOHandle->pGPIOx->OTYPER &= ~(0x1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
	pGPIOHandle->pGPIOx->OTYPER |= temp;

	if (pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_ALT_FN) {
		uint8_t AFRegIndex = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber / 8;
		uint8_t pinNumber = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber % 8;
		pGPIOHandle->pGPIOx->AFR[AFRegIndex] &= ~(0xF << (4 * pinNumber));
		pGPIOHandle->pGPIOx->AFR[AFRegIndex] |= (pGPIOHandle->GPIO_PinConfig.GPIO_PinAltFunMode << (4 * pinNumber));
	}
}


void GPIO_DeInit(GPIO_RegDef_t *pGPIOx) {
	if (pGPIOx == GPIOA)
		GPIOA_REG_RESET();
	else if (pGPIOx == GPIOB)
		GPIOB_REG_RESET();
	else if (pGPIOx == GPIOC)
		GPIOC_REG_RESET();
	else if (pGPIOx == GPIOD)
		GPIOD_REG_RESET();
	else if (pGPIOx == GPIOE)
		GPIOE_REG_RESET();
	else if (pGPIOx == GPIOF)
		GPIOF_REG_RESET();
	else if (pGPIOx == GPIOG)
		GPIOG_REG_RESET();
	else if (pGPIOx == GPIOH)
		GPIOH_REG_RESET();
}


uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t pinNumber) {
	return (uint8_t)((pGPIOx->IDR >> pinNumber) & 0x1);
}



uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx) {
	return (uint16_t)pGPIOx->IDR;
}


void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t pinNumber, uint8_t value){
	if (value == GPIO_PIN_SET) {
		pGPIOx->ODR |= (0x1 << pinNumber);
	} else {
		pGPIOx->ODR &= ~(0x1 << pinNumber);
	}
}


void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t value) {
	pGPIOx->ODR = value;
}


void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t pinNumber) {
	pGPIOx->ODR ^= (0x1 << pinNumber);
}


void GPIO_IRQInterruptConfig(uint8_t IRQNumber, uint8_t State) {
	uint8_t NVICEnOrDiRegIndex = IRQNumber / 32;
	uint8_t NVICEnOrDiRegShift = IRQNumber % 32;
	if (State == ENABLE) {
		NVIC_ISER->IxER[NVICEnOrDiRegIndex] = (1 << NVICEnOrDiRegShift);
	} else {
		NVIC_ICER->IxER[NVICEnOrDiRegIndex] = (1 << NVICEnOrDiRegShift);
	}
}


void GPIO_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority) {
	uint8_t irpx = IRQNumber / 4;
	uint8_t irpxSection = IRQNumber % 4;

	uint8_t shiftAmount = (8 *irpxSection) + (8 - NO_PR_BITS_IMPLEMENTED);
	*(NVIC_PR_BASE_ADDR + irpx) |= (IRQPriority << shiftAmount);
}


void GPIO_IRQHandling(uint8_t pinNumber) {
	if (EXTI->PR & (1 << pinNumber)) {
		EXTI->PR |= (1 << pinNumber);
	}
}



