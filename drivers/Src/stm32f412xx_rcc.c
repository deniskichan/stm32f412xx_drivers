/*
 * RCC Clock Driver. Provides functions for retrieving the current
 * APB1 and APB2 peripheral clock frequencies based on RCC configuration.
 */

#include "stm32f412xx_rcc.h"



const uint16_t AHB_Prescaler[8] = {2, 4, 8, 16, 64, 128, 256, 512};

const uint16_t APB_Prescaler[4] = {2, 4, 8, 16};



uint32_t RCC_GetPCLK1Value(void) {
    uint32_t sysClk, ahbp, apb1p;

    uint8_t clockSource = (RCC->CFGR >> 2) & 0x3;
    if (clockSource == 0) {
        sysClk = 16000000;
    } else if (clockSource == 1) {
        sysClk = 8000000;
    }

    uint8_t temp = (RCC->CFGR >> 4) & 0xF;
    if (temp < 8) {
        ahbp = 1;
    } else {
        ahbp = AHB_Prescaler[temp - 8];
    }
    temp = (RCC->CFGR >> 10) & 0x7;
    if (temp < 4) {
        apb1p = 1;
    } else {
        apb1p = APB_Prescaler[temp - 4];
    }

    return (sysClk / ahbp) / apb1p;

}

uint32_t RCC_GetPCLK2Value(void) {
    uint32_t sysClk, ahbp, apb2p;

    uint8_t clockSource = (RCC->CFGR >> 2) & 0x3;
    if (clockSource == 0) {
        sysClk = 16000000;
    } else if (clockSource == 1) {
        sysClk = 8000000;
    }

    uint8_t temp = (RCC->CFGR >> 4) & 0xF;
    if (temp < 8) {
        ahbp = 1;
    } else {
        ahbp = AHB_Prescaler[temp - 8];
    }
    temp = (RCC->CFGR >> 13) & 0x7;
    if (temp < 4) {
        apb2p = 1;
    } else {
        apb2p = APB_Prescaler[temp - 4];
    }

    return (sysClk / ahbp) / apb2p;

}
