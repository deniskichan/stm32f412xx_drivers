
#include "stm32f412xx_spi.h"
#include "stm32f412xx_gpio.h"
#include <string.h>
#include <stdio.h>




SPI_Handle_t SPI1Handle;

#define MAX_LEN 500

char rcvBuff[MAX_LEN];

volatile char readByte;

volatile uint8_t rcvStop = 0;

volatile uint8_t dataAvailable = 0;


void SPI1_GPIO_Init(GPIO_RegDef_t *pGPIOx, uint8_t pinNumber, uint8_t puPdConfig) {
    GPIO_PinConfig_t pinConfig = {
            .GPIO_PinNumber = pinNumber,
            .GPIO_PinAltFunMode = 5,
            .GPIO_PinMode = GPIO_MODE_ALT_FN,
            .GPIO_PinOPtype = GPIO_OP_TYPE_PP,
            .GPIO_PinPuPdControl = puPdConfig,
            .GPIO_PinSpeed = GPIO_SPEED_LOW
    };

    GPIO_Handle_t gpio = {
            .pGPIOx = pGPIOx,
            .GPIO_PinConfig = pinConfig
    };

    GPIO_Init(&gpio);

}

void SPI_Inits(void) {
    SPI1Handle.pSPIx = SPI1;
    SPI1Handle.SPIConfig.SPI_BusConfig = SPI_BUS_CONFIG_FD;
    SPI1Handle.SPIConfig.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
    SPI1Handle.SPIConfig.SPI_SclkSpeed = SPI_SCLK_SPEED_DIV256;
    SPI1Handle.SPIConfig.SPI_DFF = SPI_DFF_8BITS;
    SPI1Handle.SPIConfig.SPI_CPOL = SPI_CPOL_LOW;
    SPI1Handle.SPIConfig.SPI_CPHA = SPI_CPHA_LOW;
    SPI1Handle.SPIConfig.SPI_SSM = SPI_SSM_DI;

    SPI_Init(&SPI1Handle);

    SPI_SSOEConfig(SPI1, ENABLE);

}

void GPIO_Inits() {

    GPIO_PinConfig_t slave_GPIO_InterruptPinConfig = {
              .GPIO_PinNumber = 15,
              .GPIO_PinMode = GPIO_MODE_IT_FT,
              .GPIO_PinSpeed = GPIO_SPEED_LOW,
              .GPIO_PinPuPdControl = GPIO_PIN_PU
      };
    GPIO_Handle_t interruptPin = {
              .pGPIOx = GPIOD,
              .GPIO_PinConfig = slave_GPIO_InterruptPinConfig
      };
    GPIO_Init(&interruptPin);

    GPIO_IRQPriorityConfig(IRQ_NO_EXTI15_10, 15);
    GPIO_IRQInterruptConfig(IRQ_NO_EXTI15_10, ENABLE);

    SPI1_GPIO_Init(GPIOA, GPIO_PIN_5, GPIO_NO_PUPD);
    SPI1_GPIO_Init(GPIOA, GPIO_PIN_7, GPIO_NO_PUPD);
    SPI1_GPIO_Init(GPIOA, GPIO_PIN_6, GPIO_NO_PUPD);

    GPIO_PinConfig_t pinConfig = {
            .GPIO_PinNumber = GPIO_PIN_14,
            .GPIO_PinMode = GPIO_MODE_OUT,
            .GPIO_PinOPtype = GPIO_OP_TYPE_PP,
            .GPIO_PinSpeed = GPIO_SPEED_HIGH
    };

    GPIO_Handle_t nss = {
            .pGPIOx = GPIOD,
            .GPIO_PinConfig = pinConfig
    };

    GPIO_Init(&nss);
    GPIO_WriteToOutputPin(GPIOD, 14, HIGH);
}



int main(void) {


    GPIO_Inits();

    SPI_Inits();

    SPI_IRQInterruptConfig(IRQ_NO_SPI1, ENABLE);


    while (1) {

    	if(dataAvailable ) {
    		dataAvailable = 0;
    		GPIO_IRQInterruptConfig(IRQ_NO_EXTI15_10,DISABLE);
    		SPI_PeripheralControl(SPI1,ENABLE);
    		delay(1000);
    		GPIO_WriteToOutputPin(GPIOD, 14, LOW);
    		uint8_t dummy = 0xff;
    		while (SPI_SendDataIT(&SPI1Handle, &dummy, 1) == SPI_BUSY_IN_TX);
    		while (SPI_ReceiveDataIT(&SPI1Handle, (volatile uint8_t*)&readByte, 1) == SPI_BUSY_IN_RX);
    	}
    	if(rcvStop) {
    		rcvStop = 0;
    		while(SPI_GetSRFlagStatus(SPI1,SPI_BSY_FLAG));
    		GPIO_WriteToOutputPin(GPIOD, 14, HIGH);
    		SPI_PeripheralControl(SPI1,DISABLE);
    		printf("Rcvd data = %s\n",rcvBuff);
    		GPIO_IRQInterruptConfig(IRQ_NO_EXTI15_10,ENABLE);
    	}

    }

    return 0;
}

void SPI1_IRQHandler(void) {
    SPI_IRQHandling(&SPI1Handle);
}

void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle, uint8_t appEvent) {
    static uint8_t i = 0;
    uint8_t dummy = 0xff;

    if (appEvent == SPI_EVENT_RX_CMPLT) {
        rcvBuff[i++] = readByte;
        if (readByte == '\0' || (i == MAX_LEN)) {
            rcvStop = 1;
            rcvBuff[i - 1] = '\0';
            i = 0;
        }else{
        	while (SPI_SendDataIT(&SPI1Handle, &dummy, 1) == SPI_BUSY_IN_TX);
        	while (SPI_ReceiveDataIT(&SPI1Handle, (volatile uint8_t*)&readByte, 1) == SPI_BUSY_IN_RX);
        }
    }
}

void EXTI15_10_IRQHandler(void) {
    GPIO_IRQHandling(GPIO_PIN_15);
    dataAvailable = 1;
}
