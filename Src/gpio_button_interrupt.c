#include <stdio.h>
#include <stdint.h>
#include "stm32f412xx.h"

void delay(void) {
	for (uint32_t i = 0; i < 500000/2; i++);
}

int main(void) {


	GPIO_Handle_t gpioLed = {
				.pGPIOx=GPIOB,
				.GPIO_PinConfig = {
						.GPIO_PinNumber = GPIO_PIN_0,
						.GPIO_PinMode = GPIO_MODE_OUT,
						.GPIO_PinPuPdControl = GPIO_NO_PUPD,
						.GPIO_PinOPtype = GPIO_OP_TYPE_PP,
						.GPIO_PinSpeed = GPIO_SPEED_FAST
				}
		};

	GPIO_Handle_t button_d14 = {
			.pGPIOx=GPIOB,
			.GPIO_PinConfig = {
					.GPIO_PinNumber = GPIO_PIN_9,
					.GPIO_PinMode = GPIO_MODE_IT_FT,
					.GPIO_PinPuPdControl = GPIO_PIN_PU,
					.GPIO_PinSpeed = GPIO_SPEED_FAST
			}
	};


	GPIO_PeriClockControl(GPIOB, ENABLE);
	GPIO_Init(&gpioLed);
	GPIO_Init(&button_d14);

	GPIO_IRQInterruptConfig(IRQ_NO_EXTI9_5, ENABLE);

	GPIO_IRQPriorityConfig(IRQ_NO_EXTI9_5, 15);


	while (1) {

	}

	return 0;
}


void EXTI9_5_IRQHandler(void) {
	delay();
	GPIO_IRQHandling(9);
	GPIO_ToggleOutputPin(GPIOB, GPIO_PIN_0);
}
