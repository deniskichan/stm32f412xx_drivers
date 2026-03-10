#include "stm32f412xx_usart.h"
#include "stm32f412xx_gpio.h"
#include <string.h>
#include <stdio.h>

USART_Handle_t handle;

static char* message = "This is USART test message!\n";




void GPIO_WaitForButton() {
    printf("Waiting for button to be pressed...\n");
    while (GPIO_ReadFromInputPin(GPIOC, GPIO_PIN_13) == RESET);
    delay(500000);
}

void USART_GPIO_Init() {
    GPIO_Handle_t handle;
    handle.pGPIOx = GPIOD;
    handle.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALT_FN;
    handle.GPIO_PinConfig.GPIO_PinAltFunMode = 7;
    handle.GPIO_PinConfig.GPIO_PinOPtype = GPIO_OP_TYPE_PP;
    handle.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;
    handle.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

    handle.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_5;
    GPIO_Init(&handle);

    handle.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_6;
    GPIO_Init(&handle);
}

void USART_Button_Init() {
    GPIO_Handle_t button = {
            .pGPIOx = GPIOC,
            .GPIO_PinConfig = {
                    .GPIO_PinNumber = GPIO_PIN_13,
                    .GPIO_PinMode = GPIO_MODE_IN,
                    .GPIO_PinPuPdControl = GPIO_NO_PUPD
            }
    };
    GPIO_Init(&button);
}


void USART_Inits() {
    handle.pUSARTx = USART2;
    handle.USART_Config.USART_Baud = USART_STD_BAUD_115200;
    handle.USART_Config.USART_HWFlowControl = USART_HW_FLOW_CTRL_NONE;
    handle.USART_Config.USART_Mode = USART_MODE_ONLY_TX;
    handle.USART_Config.USART_NoOfStopBits = USART_STOPBITS_1;
    handle.USART_Config.USART_ParityControl = USART_PARITY_DISABLE;
    handle.USART_Config.USART_WordLength = USART_WORDLEN_8BITS;

    USART_Init(&handle);
}

int main(void) {
    USART_GPIO_Init();

    USART_Button_Init();

    USART_Inits();

    USART_PeripheralControl(handle.pUSARTx, ENABLE);

    while (1) {
        GPIO_WaitForButton();

        USART_SendData(&handle, (uint8_t*)message, (uint32_t)strlen(message));
    }
}
