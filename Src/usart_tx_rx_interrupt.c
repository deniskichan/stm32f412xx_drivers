#include "stm32f412xx_usart.h"
#include "stm32f412xx_gpio.h"
#include <string.h>
#include <stdio.h>

USART_Handle_t usart2_handle;
USART_Handle_t usart3_handle;

static char *messages[3] = {"This is USART test message!\n", "Hello World\n", "all lowercase\n"};
static uint8_t rx_buff[256];

static uint8_t rx_received = FALSE;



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

    handle.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_8;
    GPIO_Init(&handle);

    handle.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_9;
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
    usart2_handle.pUSARTx = USART2;
    usart2_handle.USART_Config.USART_Baud = USART_STD_BAUD_115200;
    usart2_handle.USART_Config.USART_HWFlowControl = USART_HW_FLOW_CTRL_NONE;
    usart2_handle.USART_Config.USART_Mode = USART_MODE_TXRX;
    usart2_handle.USART_Config.USART_NoOfStopBits = USART_STOPBITS_1;
    usart2_handle.USART_Config.USART_ParityControl = USART_PARITY_DISABLE;
    usart2_handle.USART_Config.USART_WordLength = USART_WORDLEN_8BITS;

    USART_Init(&usart2_handle);

    usart3_handle.pUSARTx = USART3;
    usart3_handle.USART_Config.USART_Baud = USART_STD_BAUD_115200;
    usart3_handle.USART_Config.USART_HWFlowControl = USART_HW_FLOW_CTRL_NONE;
    usart3_handle.USART_Config.USART_Mode = USART_MODE_TXRX;
    usart3_handle.USART_Config.USART_NoOfStopBits = USART_STOPBITS_1;
    usart3_handle.USART_Config.USART_ParityControl = USART_PARITY_DISABLE;
    usart3_handle.USART_Config.USART_WordLength = USART_WORDLEN_8BITS;

    USART_Init(&usart3_handle);
}

int main(void) {
    USART_GPIO_Init();

    USART_Button_Init();

    USART_Inits();

    USART_PeripheralControl(usart2_handle.pUSARTx, ENABLE);
    USART_PeripheralControl(usart3_handle.pUSARTx, ENABLE);

    USART_IRQInterruptConfig(IRQ_NO_USART2, ENABLE);




    while (1) {

        for (uint8_t i = 0; i < sizeof(messages) / sizeof(messages[0]); i++) {
            rx_received = FALSE;

            GPIO_WaitForButton();

            USART_SendData(&usart3_handle, (uint8_t*)messages[i], (uint32_t)strlen(messages[i]));

            while ( USART_ReceiveDataIT(&usart2_handle, rx_buff, (uint32_t)strlen(messages[i])) != USART_READY );

            USART_SendData(&usart2_handle, (uint8_t*)messages[i], (uint32_t)strlen(messages[i]));


            while (!rx_received);
            rx_buff[(uint32_t)strlen(messages[i])] = '\0';
            printf("%s", rx_buff);
            USART_SendData(&usart3_handle, (uint8_t*)rx_buff, (uint32_t)strlen((char*)rx_buff));
        }
    }
}


void USART2_IRQHandler(void)
{
    USART_IRQHandling(&usart2_handle);
}


void USART_ApplicationEventCallback(USART_Handle_t *pUSARTHandle, uint8_t event)
{

    if (event == USART_EVENT_RX_CMPLT) {

        rx_received = TRUE;
    }
}
