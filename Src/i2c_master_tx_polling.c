
#include "stm32f412xx_i2c.h"
#include "stm32f412xx_gpio.h"
#include <string.h>
#include <stdio.h>


#define MY_ADDR 0x61
#define SLAVE_ADDR 0x68


I2C_Handle_t I2C2_Handle;

uint8_t txBuff[] = "This is a test of I2C master tx\n";


void I2C2_GPIO_Init(GPIO_RegDef_t *pGPIOx, uint8_t pinNumber) {
    GPIO_PinConfig_t pinConfig = {
            .GPIO_PinNumber = pinNumber,
            .GPIO_PinAltFunMode = 4,
            .GPIO_PinMode = GPIO_MODE_ALT_FN,
            .GPIO_PinOPtype = GPIO_OP_TYPE_OD,
            .GPIO_PinPuPdControl = GPIO_NO_PUPD,
            .GPIO_PinSpeed = GPIO_SPEED_FAST
    };

    GPIO_Handle_t gpio = {
            .pGPIOx = pGPIOx,
            .GPIO_PinConfig = pinConfig
    };

    GPIO_Init(&gpio);

}

void I2C2_Inits(void) {
    I2C2_Handle.pI2Cx = I2C2;
    I2C2_Handle.I2C_Config.I2C_AckControl = I2C_ACK_ENABLE;
    I2C2_Handle.I2C_Config.I2C_DeviceAddress = MY_ADDR;
    I2C2_Handle.I2C_Config.I2C_FMDutyCycle = I2C_FM_DUTY_2;
    I2C2_Handle.I2C_Config.I2C_SCLSpeed = I2C_SCL_SPEED_SM;

    I2C_Init(&I2C2_Handle);
}

void GPIO_Inits() {
    GPIO_Handle_t button = {
            .pGPIOx = GPIOC,
            .GPIO_PinConfig = {
                    .GPIO_PinNumber = GPIO_PIN_13,
                    .GPIO_PinMode = GPIO_MODE_IN,
                    .GPIO_PinPuPdControl = GPIO_NO_PUPD
            }
    };
    GPIO_Init(&button);
    I2C2_GPIO_Init(GPIOF, GPIO_PIN_1);
    I2C2_GPIO_Init(GPIOF, GPIO_PIN_0);
}



void GPIO_WaitForButton() {
    printf("Waiting for button to be pressed...\n");
    while (GPIO_ReadFromInputPin(GPIOC, GPIO_PIN_13) == RESET);
    delay(500000);
}

int main(void) {

    GPIO_Inits();

    I2C2_Inits();



    while (1) {

        GPIO_WaitForButton();
        I2C_MasterSendData(&I2C2_Handle, txBuff, strlen((char*)txBuff), SLAVE_ADDR, 0);
    }

    return 0;
}
