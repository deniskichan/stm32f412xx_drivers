
#include "stm32f412xx_spi.h"
#include "stm32f412xx_gpio.h"
#include <string.h>
#include <stdio.h>



void SPI1_GPIO_Init(GPIO_RegDef_t *pGPIOx, uint8_t pinNumber) {
	GPIO_PinConfig_t pinConfig = {
			.GPIO_PinNumber = pinNumber,
			.GPIO_PinAltFunMode = 5,
			.GPIO_PinMode = GPIO_MODE_ALT_FN,
			.GPIO_PinOPtype = GPIO_OP_TYPE_PP,
			.GPIO_PinPuPdControl = GPIO_NO_PUPD,
			.GPIO_PinSpeed = GPIO_SPEED_FAST
	};

	GPIO_Handle_t gpio = {
			.pGPIOx = pGPIOx,
			.GPIO_PinConfig = pinConfig
	};

	GPIO_Init(&gpio);

}

void SPI_Inits(void) {
	SPI_Config_t SPI_config = {
			.SPI_BusConfig = SPI_BUS_CONFIG_FD,
			.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER,
			.SPI_SclkSpeed = SPI_SCLK_SPEED_DIV8,
			.SPI_DFF = SPI_DFF_8BITS,
			.SPI_CPOL = SPI_CPOL_LOW,
			.SPI_CPHA = SPI_CPHA_LOW,
			.SPI_SSM = SPI_SSM_DI
	};

	SPI_Handle_t SPI1_handle = {
			.pSPIx = SPI1,
			.SPIConfig = SPI_config
	};

	SPI_Init(&SPI1_handle);


	SPI_SSOEConfig(SPI1, ENABLE);

}

void GPIO_Inits() {

	GPIO_PinConfig_t pinConfig = {
			.GPIO_PinNumber = 14,
			.GPIO_PinMode = GPIO_MODE_OUT,
			.GPIO_PinOPtype = GPIO_OP_TYPE_PP,
			.GPIO_PinPuPdControl = GPIO_PIN_PU,
			.GPIO_PinSpeed = GPIO_SPEED_FAST
	};
	GPIO_Handle_t nss = {
			.pGPIOx = GPIOD,
			.GPIO_PinConfig = pinConfig
	};
	GPIO_Init(&nss);



	GPIO_Handle_t button = {
			.pGPIOx = GPIOC,
			.GPIO_PinConfig = {
					.GPIO_PinNumber = GPIO_PIN_13,
					.GPIO_PinMode = GPIO_MODE_IN,
					.GPIO_PinPuPdControl = GPIO_PIN_PD
			}
	};
	GPIO_Init(&button);
	SPI1_GPIO_Init(GPIOA, GPIO_PIN_5);
	SPI1_GPIO_Init(GPIOA, GPIO_PIN_7);
	SPI1_GPIO_Init(GPIOA, GPIO_PIN_6);
}

void SPI_Transmit(uint8_t *txBuffer, uint8_t *rxBuffer, uint8_t len) {
	SPI_StartTransaction();
    SPI_SendData(SPI1, txBuffer, len);
    SPI_ReceiveData(SPI1, rxBuffer, len);
    SPI_WaitTxComplete();
    SPI_WaitRxComplete();
	SPI_EndTransaction();
}


void SPI_TurnLedOn(uint8_t ledValue) {
	printf("Turn on led command...\n");
	uint8_t dummyBuffer = 0xFF;
	uint8_t txBuffer = COMMAND_LED_CTRL;
	uint8_t rxBuffer = 0;

	SPI_SendData(SPI1, &txBuffer, BYTE);
	SPI_ReceiveData(SPI1, &dummyBuffer, BYTE);

	SPI_SendData(SPI1, &dummyBuffer, BYTE);
    SPI_ReceiveData(SPI1, &rxBuffer, BYTE);
	printf("Received status from slave: 0x%x\n\n", rxBuffer);
	if (rxBuffer == ACK) {
	    uint8_t args[2];
	    args[0] = 19;
	    args[1] = ledValue;

	    SPI_SendData(SPI1, args, 2);
	    SPI_ReceiveData(SPI1, &dummyBuffer, BYTE);
	}
}

void SPI_ReadSensor(void) {
	printf("Read sensor command...\n");
	uint8_t dummyBuffer = 0xFF;
    uint8_t txBuffer = COMMAND_SENSOR_READ;
    uint8_t rxBuffer = 0;

    SPI_SendData(SPI1, &txBuffer, BYTE);
    SPI_ReceiveData(SPI1, &dummyBuffer, BYTE);

    SPI_SendData(SPI1, &dummyBuffer, BYTE);
    SPI_ReceiveData(SPI1, &rxBuffer, BYTE);

	printf("Received status from slave: %x\n", rxBuffer);
	if (rxBuffer == ACK) {
	    txBuffer = 1;
	    SPI_SendData(SPI1, &txBuffer, BYTE);
        SPI_ReceiveData(SPI1, &dummyBuffer, BYTE);

        delay(5000);

	    SPI_SendData(SPI1, &dummyBuffer, BYTE);
	    SPI_ReceiveData(SPI1, &rxBuffer, BYTE);
		printf("Sensor value is: %d\n\n", rxBuffer);
	}

}

uint8_t SPI_ReadLEDValue() {
	printf("Read LED value command...\n");
	uint8_t dummyBuffer = 0xFF;
    uint8_t txBuffer = COMMAND_LED_READ;
    uint8_t rxBuffer = 0;

    SPI_SendData(SPI1, &txBuffer, BYTE);
    SPI_ReceiveData(SPI1, &dummyBuffer, BYTE);

    SPI_SendData(SPI1, &dummyBuffer, BYTE);
    SPI_ReceiveData(SPI1, &rxBuffer, BYTE);

    printf("Received status from slave: %x\n", rxBuffer);
	if (rxBuffer == ACK) {
	    txBuffer = 19;
	    SPI_SendData(SPI1, &txBuffer, BYTE);
	    SPI_ReceiveData(SPI1, &dummyBuffer, BYTE);

	    SPI_SendData(SPI1, &dummyBuffer, BYTE);
        SPI_ReceiveData(SPI1, &rxBuffer, BYTE);
		printf("LED value is: %d\n\n", rxBuffer);
	}
	return rxBuffer;
}

void SPI_SlavePrint(uint8_t *pMessage, uint8_t len) {
	printf("Slave print command...\n");
	uint8_t dummyBuffer = 0xFF;
    uint8_t txBuffer = COMMAND_PRINT;
    uint8_t rxBuffer = 0;

    SPI_SendData(SPI1, &txBuffer, BYTE);
    SPI_ReceiveData(SPI1, &dummyBuffer, BYTE);

    SPI_SendData(SPI1, &dummyBuffer, BYTE);
    SPI_ReceiveData(SPI1, &rxBuffer, BYTE);
    printf("Received status from slave: %x\n", rxBuffer);

	if (rxBuffer == ACK) {

	    SPI_SendData(SPI1, &len, BYTE);
	    SPI_ReceiveData(SPI1, &dummyBuffer, BYTE);

	    SPI_SendData(SPI1, pMessage, len);
	    SPI_ReceiveData(SPI1, &dummyBuffer, BYTE);

	    printf("Transmission complete\n");
	}

}

void SPI_IDRead() {
    printf("Slave ID read command...\n");
    uint8_t dummyBuffer = 0xFF;
    uint8_t txBuffer = COMMAND_ID_READ;
    uint8_t rxBuffer = 0;

    SPI_SendData(SPI1, &txBuffer, BYTE);
    SPI_ReceiveData(SPI1, &dummyBuffer, BYTE);

    SPI_SendData(SPI1, &dummyBuffer, BYTE);
    SPI_ReceiveData(SPI1, &rxBuffer, BYTE);
    printf("Received status from slave: 0x%x\n", rxBuffer);

    if (rxBuffer == ACK) {

        delay(1000);

        SPI_SendData(SPI1, &dummyBuffer, BYTE);
        SPI_ReceiveData(SPI1, &rxBuffer, BYTE);
        printf("Slave id length is: %d\n", rxBuffer);

        uint8_t slaveIdLength = rxBuffer;
        uint8_t rxArray[slaveIdLength + 1];
        for (uint32_t i = 0; i < slaveIdLength; i++) {
            SPI_SendData(SPI1, &dummyBuffer, BYTE);
            SPI_ReceiveData(SPI1, &rxArray[i], BYTE);
        }
        rxArray[slaveIdLength] = '\0';




        printf("Received id: %s\n", rxArray);
    }

}

void GPIO_WaitForButton() {
	printf("Waiting for button to be pressed...\n");
	while (GPIO_ReadFromInputPin(GPIOC, GPIO_PIN_13) == RESET);
	delay(500000);
}

int main(void) {

	GPIO_Inits();

	SPI_Inits();

	SPI_PeripheralControl(SPI1, ENABLE);

	uint8_t ledValue = 0;
	while (1) {
		GPIO_WaitForButton();
		SPI_TurnLedOn(ledValue^1);

		GPIO_WaitForButton();
		SPI_ReadSensor();

		GPIO_WaitForButton();
		ledValue = SPI_ReadLEDValue();

		char message[] = "Hello World!";
		GPIO_WaitForButton();
        SPI_SlavePrint((uint8_t*)message, strlen(message));

        GPIO_WaitForButton();
        SPI_IDRead();
		printf("-----------------------------------------------------\n\n");
		delay(1000);

	}

	return 0;
}
