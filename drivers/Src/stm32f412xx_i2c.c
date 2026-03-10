/*
 * I2C Peripheral Driver. Provides functions for peripheral clock control,
 * initialization, data transfer, and interrupt handling.
 */

#include "stm32f412xx_i2c.h"


static void I2C_GenerateStartCondition(I2C_RegDef_t *pI2Cx);

static void I2C_ExecuteAddressPhase(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr, uint8_t Operation);

static void I2C_ClearADDRFlag(I2C_Handle_t *pI2CHandle);

static void I2C_MasterHandleRXNEInterrupt(I2C_Handle_t *pI2CHandle);



static void I2C_GenerateStartCondition(I2C_RegDef_t *pI2Cx) {
    pI2Cx->CR1 |= (1 << I2C_CR1_START);
}

static void I2C_ExecuteAddressPhase(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr,
        uint8_t Operation) {
    SlaveAddr = SlaveAddr << 1;
    if (Operation == I2C_ADDR_PHASE_OPERATION_READ) {
        SlaveAddr |= (1 << 0);
    } else if (Operation == I2C_ADDR_PHASE_OPERATION_WRITE) {
        SlaveAddr &= ~(1 << 0);
    }
    pI2Cx->DR = SlaveAddr;
}

static void I2C_ClearADDRFlag(I2C_Handle_t *pI2CHandle) {

    uint32_t dummyRead;
    if ( I2C_GetSR2FlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SR2_MSL) ) {
        if (pI2CHandle->TxRxState == I2C_BUSY_IN_RX && pI2CHandle->RxSize == 1) {
            I2C_ManageAcking(pI2CHandle->pI2Cx, I2C_ACK_DISABLE);
        }
        /* Clear ADDR by reading SR1 then SR2 (reference manual sequence). */
        dummyRead = pI2CHandle->pI2Cx->SR1;
        dummyRead = pI2CHandle->pI2Cx->SR2;
        (void) dummyRead;

    }
}


static void I2C_MasterHandleRXNEInterrupt(I2C_Handle_t *pI2CHandle) {
    if (pI2CHandle->RxSize == 1) {
        *pI2CHandle->pRxBuffer = pI2CHandle->pI2Cx->DR;
        pI2CHandle->RxLen--;
    } else if (pI2CHandle->RxSize > 1) {
        if (pI2CHandle->RxLen == 2) {
            I2C_ManageAcking(pI2CHandle->pI2Cx, I2C_ACK_DISABLE);
        }
        *pI2CHandle->pRxBuffer = pI2CHandle->pI2Cx->DR;
        pI2CHandle->pRxBuffer++;
        pI2CHandle->RxLen--;
    }

    if (pI2CHandle->RxLen == 0) {
        if (pI2CHandle->I2C_Config.I2C_AckControl == I2C_SR_DISABLE) {
            I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
        }
        I2C_CloseReceiveData(pI2CHandle);
        I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_RX_CMPLT);
    }
}


void I2C_PeriClockControl(I2C_RegDef_t *pI2Cx, uint8_t State)
{
    if (State == ENABLE) {
        if (pI2Cx == I2C1)
            I2C1_PCLK_EN();
        else if (pI2Cx == I2C2)
            I2C2_PCLK_EN();
        else if (pI2Cx == I2C3)
            I2C3_PCLK_EN();
    } else {
        if (pI2Cx == I2C1)
            I2C1_PCLK_DI();
        else if (pI2Cx == I2C2)
            I2C2_PCLK_DI();
        else if (pI2Cx == I2C3)
            I2C3_PCLK_DI();
        }
}

void I2C_Init(I2C_Handle_t *pI2CHandle)
{

    I2C_PeriClockControl(pI2CHandle->pI2Cx, ENABLE);

    uint32_t tempReg = 0;
    tempReg = RCC_GetPCLK1Value() / 1000000U;
    pI2CHandle->pI2Cx->CR2 |= tempReg;

    tempReg = 0;
    tempReg = pI2CHandle->I2C_Config.I2C_DeviceAddress << 1;
    tempReg |= (1 << 14);
    pI2CHandle->pI2Cx->OAR1 |= tempReg;

    uint16_t ccrValue = 0;
    tempReg = 0;
    if (pI2CHandle->I2C_Config.I2C_SCLSpeed <= I2C_SCL_SPEED_SM) {
        ccrValue = RCC_GetPCLK1Value() / (2 * pI2CHandle->I2C_Config.I2C_SCLSpeed);
    } else {
        tempReg |= (1 << I2C_CCR_FS);
        tempReg |= (pI2CHandle->I2C_Config.I2C_FMDutyCycle << I2C_CCR_DUTY);
        if (pI2CHandle->I2C_Config.I2C_FMDutyCycle == I2C_FM_DUTY_2) {
            ccrValue = RCC_GetPCLK1Value() / (3 * pI2CHandle->I2C_Config.I2C_SCLSpeed);
        } else {
            ccrValue = RCC_GetPCLK1Value() / (25 * pI2CHandle->I2C_Config.I2C_SCLSpeed);
        }
    }
    tempReg |= ccrValue & 0xFFF;
    pI2CHandle->pI2Cx->CCR = tempReg;

    tempReg = 0;
    uint32_t pclk = RCC_GetPCLK1Value();
    if (pI2CHandle->I2C_Config.I2C_SCLSpeed <= I2C_SCL_SPEED_SM) {
        tempReg = (pclk * (1e-6)) + 1;

    } else {
        tempReg = (pclk * (300e-9)) + 1;
    }
    pI2CHandle->pI2Cx->TRISE = tempReg & 0x3F;
}

void I2C_DeInit(I2C_RegDef_t *pI2Cx)
{
    if (pI2Cx == I2C1)
        I2C1_REG_RESET();
    else if (pI2Cx == I2C2)
        I2C2_REG_RESET();
    else if (pI2Cx == I2C3)
        I2C3_REG_RESET();
}


void I2C_MasterSendData(I2C_Handle_t *pI2CHandle, uint8_t *pTxbuffer, uint32_t Len, uint8_t SlaveAddr, uint8_t Sr)
{
	I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

	while ( !I2C_GetSR1FlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SR1_SB));

	I2C_ExecuteAddressPhase(pI2CHandle->pI2Cx, SlaveAddr, I2C_ADDR_PHASE_OPERATION_WRITE);

	while (! I2C_GetSR1FlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SR1_ADDR) );

	I2C_ClearADDRFlag(pI2CHandle);

	while (Len > 0) {
        while (! I2C_GetSR1FlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SR1_TXE));
        pI2CHandle->pI2Cx->DR = *pTxbuffer;
        pTxbuffer++;
        Len--;
    }

	while (! I2C_GetSR1FlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SR1_TXE) );
	while (! I2C_GetSR1FlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SR1_BTF) );

    if (Sr == I2C_SR_DISABLE)
        I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
}

void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuffer, uint8_t Len, uint8_t SlaveAddr, uint8_t Sr)
{
   I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

   while ( !I2C_GetSR1FlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SR1_SB));

   I2C_ExecuteAddressPhase(pI2CHandle->pI2Cx, SlaveAddr, I2C_ADDR_PHASE_OPERATION_READ);

    while (! I2C_GetSR1FlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SR1_ADDR) );

    if (Len == 1) {
        I2C_ManageAcking(pI2CHandle->pI2Cx, I2C_ACK_DISABLE);


        I2C_ClearADDRFlag(pI2CHandle);

        while ( ! I2C_GetSR1FlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SR1_RXNE) );

        if (Sr == I2C_SR_DISABLE)
            I2C_GenerateStopCondition(pI2CHandle->pI2Cx);


        *pRxBuffer = pI2CHandle->pI2Cx->DR;

    }
    if (Len > 1) {
        I2C_ClearADDRFlag(pI2CHandle);

        for (uint32_t i = Len; i > 0; i--) {

            while ( ! I2C_GetSR1FlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SR1_RXNE) );

            if (i == 2) {
                I2C_ManageAcking(pI2CHandle->pI2Cx, I2C_ACK_DISABLE);

                if (Sr == I2C_SR_DISABLE)
                    I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
            }

            *pRxBuffer = pI2CHandle->pI2Cx->DR;

            pRxBuffer++;
        }
    }

    if(pI2CHandle->I2C_Config.I2C_AckControl == I2C_ACK_ENABLE)
    {
        I2C_ManageAcking(pI2CHandle->pI2Cx,I2C_ACK_ENABLE);
    }

}

uint8_t I2C_MasterSendDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pTxbuffer, uint32_t Len, uint8_t SlaveAddr, uint8_t Sr)
{
	uint8_t State = pI2CHandle->TxRxState;

    if( (State != I2C_BUSY_IN_TX) && (State != I2C_BUSY_IN_RX))
    {
        pI2CHandle->pTxBuffer = pTxbuffer;
        pI2CHandle->TxLen = Len;
        pI2CHandle->TxRxState = I2C_BUSY_IN_TX;;
        pI2CHandle->DevAddr = SlaveAddr;
        pI2CHandle->Sr = Sr;

        I2C_GenerateStartCondition(pI2CHandle->pI2Cx);


        I2C_SlaveEnableDisableCallbackEvents(pI2CHandle->pI2Cx, ENABLE);

    }

    return State;
}

uint8_t I2C_MasterReceiveDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuffer, uint8_t Len, uint8_t SlaveAddr, uint8_t Sr)
{
	uint8_t State = pI2CHandle->TxRxState;

    if( (State != I2C_BUSY_IN_TX) && (State != I2C_BUSY_IN_RX))
    {
        pI2CHandle->pRxBuffer = pRxBuffer;
        pI2CHandle->RxLen = Len;
        pI2CHandle->TxRxState = I2C_BUSY_IN_RX;
        pI2CHandle->RxSize = Len;
        pI2CHandle->DevAddr = SlaveAddr;
        pI2CHandle->Sr = Sr;

        I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

        I2C_SlaveEnableDisableCallbackEvents(pI2CHandle->pI2Cx, ENABLE);
    }

    return State;
}

void I2C_CloseReceiveData(I2C_Handle_t *pI2CHandle)
{
    pI2CHandle->pI2Cx->CR2 &= ~( 1 << I2C_CR2_ITBUFEN);

    pI2CHandle->pI2Cx->CR2 &= ~( 1 << I2C_CR2_ITEVTEN);

    pI2CHandle->TxRxState = I2C_READY;
    pI2CHandle->pRxBuffer = NULL;
    pI2CHandle->RxLen = 0;
    pI2CHandle->RxSize = 0;
    if (pI2CHandle->I2C_Config.I2C_AckControl == I2C_ACK_ENABLE) {
        I2C_ManageAcking(pI2CHandle->pI2Cx, I2C_ACK_ENABLE);
    }
}

void I2C_CloseSendData(I2C_Handle_t *pI2CHandle)
{
    pI2CHandle->pI2Cx->CR2 &= ~( 1 << I2C_CR2_ITBUFEN);

    pI2CHandle->pI2Cx->CR2 &= ~( 1 << I2C_CR2_ITEVTEN);

    pI2CHandle->TxRxState = I2C_READY;
    pI2CHandle->pTxBuffer = NULL;
    pI2CHandle->TxLen = 0;
    if (pI2CHandle->I2C_Config.I2C_AckControl == I2C_ACK_ENABLE) {
        I2C_ManageAcking(pI2CHandle->pI2Cx, I2C_ACK_ENABLE);
    }
}


void I2C_SlaveSendData(I2C_RegDef_t *pI2C, uint8_t data)
{
	pI2C->DR = data;
}

uint8_t I2C_SlaveReceiveData(I2C_RegDef_t *pI2C)
{
	return (uint8_t)pI2C->DR;
}


void I2C_IRQInterruptConfig(uint8_t IRQNumber, uint8_t State)
{
    uint8_t NVICEnOrDiRegIndex = IRQNumber / 32;
    uint8_t NVICEnOrDiRegShift = IRQNumber % 32;
    if (State == ENABLE) {
        NVIC_ISER->IxER[NVICEnOrDiRegIndex] = (1 << NVICEnOrDiRegShift);
    } else {
        NVIC_ICER->IxER[NVICEnOrDiRegIndex] = (1 << NVICEnOrDiRegShift);
    }
}

void I2C_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority)
{
    uint8_t irpx = IRQNumber / 4;
    uint8_t irpxSection = IRQNumber % 4;

    uint8_t shiftAmount = (8 *irpxSection) + (8 - NO_PR_BITS_IMPLEMENTED);
    *(NVIC_PR_BASE_ADDR + irpx) |= (IRQPriority << shiftAmount);
}

void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle) {
    uint8_t temp1, temp2, temp3;

    temp1 = I2C_GetCR2FlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_CR2_ITEVTEN);
    temp2 = I2C_GetCR2FlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_CR2_ITBUFEN);
    temp3 = I2C_GetSR1FlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SR1_SB);

    if (temp1 && temp3) {
        if (pI2CHandle->TxRxState == I2C_BUSY_IN_TX) {
            I2C_ExecuteAddressPhase(pI2CHandle->pI2Cx, pI2CHandle->DevAddr, I2C_ADDR_PHASE_OPERATION_WRITE);
        } else if (pI2CHandle->TxRxState == I2C_BUSY_IN_RX) {
            I2C_ExecuteAddressPhase(pI2CHandle->pI2Cx, pI2CHandle->DevAddr, I2C_ADDR_PHASE_OPERATION_READ);
        }
    }

    temp3 = I2C_GetSR1FlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SR1_ADDR);
    if (temp1 && temp3) {
        I2C_ClearADDRFlag(pI2CHandle);

    }

    temp3 = I2C_GetSR1FlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SR1_BTF);
    if (temp1 && temp3) {
        if (pI2CHandle->TxRxState == I2C_BUSY_IN_TX) {
            if (I2C_GetSR1FlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SR1_TXE)) {

                if (pI2CHandle->TxLen == 0) {
                    if (pI2CHandle->Sr == I2C_SR_DISABLE) {
                        I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
                    }

                    I2C_CloseSendData(pI2CHandle);

                    I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_TX_CMPLT);
                }
            }

        } else if (pI2CHandle->TxRxState == I2C_BUSY_IN_RX) {
        }
    }

    temp3 = I2C_GetSR1FlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SR1_STOPF);
    if (temp1 && temp3) {
        pI2CHandle->pI2Cx->CR1 |= 0x0000;
        I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_STOP);
    }

    temp3 = I2C_GetSR1FlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SR1_TXE);
    if (temp1 && temp2 && temp3) {
        if (I2C_GetSR2FlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SR2_MSL)) {

            if (pI2CHandle->TxRxState == I2C_BUSY_IN_TX) {
                if (pI2CHandle->TxLen > 0) {
                    pI2CHandle->pI2Cx->DR = *pI2CHandle->pTxBuffer;
                    pI2CHandle->TxLen--;
                    pI2CHandle->pTxBuffer++;
                }
            }
        } else {
           if ( I2C_GetSR2FlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SR2_TRA) ) {
               I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_DATA_REQ);
           }
        }
    }

    temp3 = I2C_GetSR1FlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SR1_RXNE);
    if (temp1 && temp2 && temp3) {
        if (I2C_GetSR2FlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SR2_MSL)) {
            if (pI2CHandle->TxRxState == I2C_BUSY_IN_RX) {
                I2C_MasterHandleRXNEInterrupt(pI2CHandle);
            }
        } else {
           if ( I2C_GetSR2FlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SR2_TRA) ) {
               I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_DATA_RCV);
           }
        }
    }
}


void I2C_ER_IRQHandling(I2C_Handle_t *pI2CHandle)
{

    uint32_t temp1,temp2;

    temp2 = (pI2CHandle->pI2Cx->CR2) & ( 1 << I2C_CR2_ITERREN);


    /* Bus error. */
    temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1 << I2C_SR1_BERR);
    if(temp1 && temp2)
    {

        pI2CHandle->pI2Cx->SR1 &= ~( 1 << I2C_SR1_BERR);

       I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_BERR);
    }

    /* Arbitration lost. */
    temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1 << I2C_SR1_ARLO );
    if(temp1 && temp2)
    {

        pI2CHandle->pI2Cx->SR1 &= ~( 1 << I2C_SR1_ARLO);



        I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_ARLO);

    }

    /* ACK failure. */
    temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1 << I2C_SR1_AF);
    if(temp1 && temp2)
    {

        pI2CHandle->pI2Cx->SR1 &= ~( 1 << I2C_SR1_AF);

        I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_AF);
    }

    /* Overrun/underrun. */
    temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1 << I2C_SR1_OVR);
    if(temp1  && temp2)
    {

        pI2CHandle->pI2Cx->SR1 &= ~( 1 << I2C_SR1_OVR);

        I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_OVR);
    }

    /* Timeout. */
    temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1 << I2C_SR1_TIMEOUT);
    if(temp1  && temp2)
    {

        pI2CHandle->pI2Cx->SR1 &= ~( 1 << I2C_SR1_TIMEOUT);

        I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_TIMEOUT);
    }

}


void I2C_PeripheralControl(I2C_RegDef_t *pI2Cx, uint8_t State)
{
    if (State)
        pI2Cx->CR1 |= (1 << I2C_CR1_PE);
    else
        pI2Cx->CR1 &= ~(1 << I2C_CR1_PE);
}

uint8_t I2C_GetSR1FlagStatus(I2C_RegDef_t *pI2Cx , uint32_t FlagName)
{
    if(pI2Cx->SR1 & FlagName) {
        return FLAG_SET;
    }
    return FLAG_RESET;
}

uint8_t I2C_GetSR2FlagStatus(I2C_RegDef_t *pI2Cx , uint32_t FlagName)
{
    if(pI2Cx->SR2 & FlagName) {
        return FLAG_SET;
    }
    return FLAG_RESET;
}

uint8_t I2C_GetCR1FlagStatus(I2C_RegDef_t *pI2Cx , uint32_t FlagName)
{
    if(pI2Cx->CR1 & FlagName) {
        return FLAG_SET;
    }
    return FLAG_RESET;
}

uint8_t I2C_GetCR2FlagStatus(I2C_RegDef_t *pI2Cx , uint32_t FlagName)
{
    if(pI2Cx->CR2 & FlagName) {
        return FLAG_SET;
    }
    return FLAG_RESET;
}

void I2C_ManageAcking(I2C_RegDef_t *pI2Cx, uint8_t ACK_Status) {
    if (ACK_Status == I2C_ACK_ENABLE) {
        pI2Cx->CR1 |= (1 << I2C_CR1_ACK);
    } else {
        pI2Cx->CR1 &= ~(1 << I2C_CR1_ACK);
    }
}


void I2C_GenerateStopCondition(I2C_RegDef_t *pI2Cx)
{
	pI2Cx->CR1 |= (1 << I2C_CR1_STOP);
}

void I2C_SlaveEnableDisableCallbackEvents(I2C_RegDef_t *pI2Cx, uint8_t State)
{
	if (State == ENABLE) {
        pI2Cx->CR2 |= ( 1 << I2C_CR2_ITBUFEN);

        pI2Cx->CR2 |= ( 1 << I2C_CR2_ITEVTEN);

        pI2Cx->CR2 |= ( 1 << I2C_CR2_ITERREN);
	} else {
	    pI2Cx->CR2 &= ~( 1 << I2C_CR2_ITBUFEN);

        pI2Cx->CR2 &= ~( 1 << I2C_CR2_ITEVTEN);

        pI2Cx->CR2 &= ~( 1 << I2C_CR2_ITERREN);
	}
}

__attribute__((weak)) void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle,uint8_t AppEv)
{
    /* Weak default callback. Application may override. */
}
