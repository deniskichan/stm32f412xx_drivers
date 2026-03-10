
#include "stm32f412xx.h"

void delay(void) {
	for (uint32_t i = 0; i < 50000; i++);
}

int main(void) {

	GPIO_Handle_t gpioLed;
	gpioLed.pGPIOx = GPIOB;
	gpioLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_0;
	gpioLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	gpioLed.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;
	gpioLed.GPIO_PinConfig.GPIO_PinOPtype= GPIO_OP_TYPE_OD;
	gpioLed.GPIO_PinConfig.GPIO_PinPuPdControl= GPIO_PIN_PU;

	GPIO_Handle_t button = {
			.pGPIOx=GPIOC,
			.GPIO_PinConfig = {
					.GPIO_PinNumber = GPIO_PIN_13,
					.GPIO_PinMode = GPIO_MODE_IT_FT,
					.GPIO_PinPuPdControl = GPIO_PIN_PD
			}
	};


	GPIO_PeriClockControl(GPIOB, ENABLE);
	GPIO_Init(&gpioLed);

	GPIO_PeriClockControl(GPIOC, ENABLE);
	GPIO_Init(&button);

	while (1) {
		uint8_t buttonValue = GPIO_ReadFromInputPin(GPIOC, GPIO_PIN_13);
		GPIO_WriteToOutputPin(GPIOB, GPIO_PIN_0, buttonValue);
		delay();
	}

	return 0;
}
