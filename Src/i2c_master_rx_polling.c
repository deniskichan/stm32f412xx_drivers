
#include "stm32f412xx_i2c.h"
#include "stm32f412xx_gpio.h"
#include <string.h>
#include <stdio.h>


#define MY_ADDR 0x61
#define SLAVE_ADDR 0x68

#define COMMAND_SLAVE_LENGTH       0x51
#define COMMAND_SLAVE_READ_DATA    0x52


I2C_Handle_t I2C2_Handle;

uint8_t txBuff[] = "This is a test of I2C master tx\n";
uint8_t rxBuff[256];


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


    I2C_PeripheralControl(I2C2, ENABLE);

    I2C_ManageAcking(I2C2_Handle.pI2Cx, I2C_ACK_ENABLE);


    uint8_t command;
    uint8_t Len;

    while (1) {

        GPIO_WaitForButton();
        command = COMMAND_SLAVE_LENGTH;
        I2C_MasterSendData(&I2C2_Handle, &command, BYTE, SLAVE_ADDR, I2C_SR_DISABLE);

        I2C_MasterReceiveData(&I2C2_Handle, &Len, BYTE, SLAVE_ADDR, I2C_SR_DISABLE);

        command = COMMAND_SLAVE_READ_DATA;
        I2C_MasterSendData(&I2C2_Handle, &command, BYTE, SLAVE_ADDR, I2C_SR_DISABLE);

        I2C_MasterReceiveData(&I2C2_Handle, rxBuff, Len, SLAVE_ADDR, I2C_SR_DISABLE);

        rxBuff[Len] = '\0';

        printf("%s", rxBuff);
    }

    return 0;
}

