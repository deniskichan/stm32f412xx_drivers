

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
						.GPIO_PinOPtype = GPIO_OP_TYPE_PP
				}
		};
	GPIO_Handle_t button_d15 = {
			.pGPIOx=GPIOB,
			.GPIO_PinConfig = {
					.GPIO_PinNumber = GPIO_PIN_8,
					.GPIO_PinMode = GPIO_MODE_IN,
					.GPIO_PinPuPdControl = GPIO_PIN_PD
			}
	};


	GPIO_PeriClockControl(GPIOB, ENABLE);
	GPIO_Init(&gpioLed);

	GPIO_PeriClockControl(GPIOC, ENABLE);
	GPIO_Init(&button_d15);

	while (1) {
		uint8_t buttonValue = GPIO_ReadFromInputPin(GPIOB, GPIO_PIN_8);
		if (buttonValue) {
			delay();
			GPIO_ToggleOutputPin(GPIOB, GPIO_PIN_0);
		}
	}

	return 0;
}

