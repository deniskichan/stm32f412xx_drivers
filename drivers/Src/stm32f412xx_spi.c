/*
 * stm32f412xx_spi.c
 *
 * SPI peripheral driver implementation for STM32F412.
 */

#include "stm32f412xx_spi.h"


void SPI_PeriClockControl(SPI_RegDef_t *pSPIx, uint8_t State) {
	if (State == ENABLE) {
		if (pSPIx == SPI1)
			SPI1_PCLK_EN();
		else if (pSPIx == SPI2)
			SPI2_PCLK_EN();
		else if (pSPIx == SPI3)
			SPI3_PCLK_EN();
		else if (pSPIx == SPI4)
			SPI4_PCLK_EN();
		else if (pSPIx == SPI5)
			SPI5_PCLK_EN();
	} else {
		if (pSPIx == SPI1)
			SPI1_PCLK_DI();
		else if (pSPIx == SPI2)
			SPI2_PCLK_DI();
		else if (pSPIx == SPI3)
			SPI3_PCLK_DI();
		else if (pSPIx == SPI4)
			SPI4_PCLK_DI();
		else if (pSPIx == SPI5)
			SPI5_PCLK_DI();
	}
}



void SPI_Init(SPI_Handle_t *pSPIHandle) {

	/* Enable peripheral clock before register access. */
	SPI_PeriClockControl(pSPIHandle->pSPIx, ENABLE);

    uint32_t tempReg = 0;

    /* Device mode: master/slave. */
    tempReg |= (pSPIHandle->SPIConfig.SPI_DeviceMode << SPI_CR1_MSTR);

    /* Bus configuration: full-duplex / half-duplex / simplex RX. */
    if (pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_FD) {
        tempReg &= ~(1 << SPI_CR1_BIDIMODE);
    } else if (pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_HDF) {
        tempReg |= (1 << SPI_CR1_BIDIMODE);
    } else if (pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_SIMPLEX_RXONLY) {
        tempReg &= ~(1 << SPI_CR1_BIDIMODE);
        tempReg |= (1 << SPI_CR1_RXONLY);
    }

    /* Serial clock prescaler. */
    tempReg |= (pSPIHandle->SPIConfig.SPI_SclkSpeed << SPI_CR1_BR);

    /* Data frame format. */
    tempReg |= (pSPIHandle->SPIConfig.SPI_DFF << SPI_CR1_DFF);

    /* Clock polarity. */
    tempReg |= (pSPIHandle->SPIConfig.SPI_CPOL << SPI_CR1_CPOL);

    /* Clock phase. */
    tempReg |= (pSPIHandle->SPIConfig.SPI_CPHA << SPI_CR1_CPHA);

    /* Software slave management. */
    tempReg |= (pSPIHandle->SPIConfig.SPI_SSM << SPI_CR1_SSM);

    pSPIHandle->pSPIx->CR1 = tempReg;
}


void SPI_DeInit(SPI_RegDef_t *pSPIx) {
	if (pSPIx == SPI1)
	    SPI1_REG_RESET();
	else if (pSPIx == SPI2)
	    SPI2_REG_RESET();
	else if (pSPIx == SPI3)
	    SPI3_REG_RESET();
	else if (pSPIx == SPI4)
	    SPI4_REG_RESET();
	else if (pSPIx == SPI5)
	    SPI5_REG_RESET();
}


uint8_t SPI_GetSRFlagStatus(SPI_RegDef_t *pSPIx, uint32_t flagName) {
	if(pSPIx->SR & flagName) {
		return FLAG_SET;
	}
	return FLAG_RESET;
}


void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t len){

	while (len > 0) {
		/* Wait until TX buffer is empty. */
		while (SPI_GetSRFlagStatus(pSPIx, SPI_TXE_FLAG) == FLAG_RESET);
		if (pSPIx->CR1 & (1 << SPI_CR1_DFF)) {
			/* 16-bit frame. */
			pSPIx->DR = *((uint16_t*)pTxBuffer);
			len -= 2;
			pTxBuffer += 2;
		} else {
			/* 8-bit frame. */
			pSPIx->DR = *pTxBuffer;
			len--;
			pTxBuffer++;
		}
	}
}


void SPI_ReceiveData(SPI_RegDef_t *pSPIx, uint8_t *pRxBuffer, uint32_t len) {
    while (len > 0) {
        /* Wait until RX buffer has data. */
        while (SPI_GetSRFlagStatus(pSPIx, SPI_RXNE_FLAG) == FLAG_RESET);

        if (pSPIx->CR1 & (1 << SPI_CR1_DFF)) {
            /* 16-bit frame. */
            *((uint16_t*)pRxBuffer) = (uint16_t)pSPIx->DR;
            len -= 2;
            pRxBuffer += 2;
        } else {
            /* 8-bit frame. */
            *pRxBuffer = (uint8_t)pSPIx->DR;
            len--;
            pRxBuffer++;
        }
    }
}


void SPI_IRQInterruptConfig(uint8_t IRQNumber, uint8_t State) {
    uint8_t NVICEnOrDiRegIndex = IRQNumber / 32;
    uint8_t NVICEnOrDiRegShift = IRQNumber % 32;
    if (State == ENABLE) {
        /* Enable NVIC line via ISER. */
        NVIC_ISER->IxER[NVICEnOrDiRegIndex] = (1 << NVICEnOrDiRegShift);
    } else {
        /* Disable NVIC line via ICER. */
        NVIC_ICER->IxER[NVICEnOrDiRegIndex] = (1 << NVICEnOrDiRegShift);
    }
}


void SPI_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority) {
    uint8_t irpx = IRQNumber / 4;
    uint8_t irpxSection = IRQNumber % 4;

    uint8_t shiftAmount = (8 *irpxSection) + (8 - NO_PR_BITS_IMPLEMENTED);
    *(NVIC_PR_BASE_ADDR + irpx) |= (IRQPriority << shiftAmount);
}

void SPI_CloseTransmission(SPI_Handle_t *pSPIHandle) {
    pSPIHandle->pSPIx->CR2 &= ~(1 << SPI_CR2_TXEIE);
    pSPIHandle->pTxBuffer = NULL;
    pSPIHandle->txLen = 0;
    pSPIHandle->txState = SPI_READY;
    SPI_ApplicationEventCallback(pSPIHandle, SPI_EVENT_TX_CMPLT);
}

void SPI_CloseReception(SPI_Handle_t *pSPIHandle) {
    pSPIHandle->pSPIx->CR2 &= ~(1 << SPI_CR2_RXNEIE);
    pSPIHandle->pRxBuffer = NULL;
    pSPIHandle->rxLen = 0;
    pSPIHandle->rxState = SPI_READY;
    SPI_ApplicationEventCallback(pSPIHandle, SPI_EVENT_RX_CMPLT);
}


static void SPI_TXE_Handle(SPI_Handle_t *pSPIHandle) {
    if (pSPIHandle->pSPIx->CR1 & (1 << SPI_CR1_DFF)) {
        /* 16-bit frame. */
        pSPIHandle->pSPIx->DR = *((uint16_t*)pSPIHandle->pTxBuffer);
        pSPIHandle->txLen -= 2;
        pSPIHandle->pTxBuffer += 2;
    } else {
        /* 8-bit frame. */
        pSPIHandle->pSPIx->DR = *pSPIHandle->pTxBuffer;
        pSPIHandle->txLen--;
        pSPIHandle->pTxBuffer++;
    }
    if (!pSPIHandle->txLen) {
        /* Transfer complete: close TX path and notify application. */
        SPI_CloseTransmission(pSPIHandle);
    }
}

static void SPI_RXNE_Handle(SPI_Handle_t *pSPIHandle) {
    if (pSPIHandle->pSPIx->CR1 & (1 << SPI_CR1_DFF)) {
        /* 16-bit frame. */
        *((uint16_t*)pSPIHandle->pRxBuffer) = (uint16_t)pSPIHandle->pSPIx->DR;
        pSPIHandle->rxLen -= 2;
        pSPIHandle->pRxBuffer += 2;
    } else {
        /* 8-bit frame. */
        *pSPIHandle->pRxBuffer = (uint8_t)pSPIHandle->pSPIx->DR;
        pSPIHandle->rxLen--;
        pSPIHandle->pRxBuffer++;
    }
    if (!pSPIHandle->rxLen) {
        /* Transfer complete: close RX path and notify application. */
        SPI_CloseReception(pSPIHandle);
    }
}

static void SPI_OVR_ERR_Handle(SPI_Handle_t *pSPIHandle) {
    /* Clear OVR by reading DR then SR (RM-defined sequence). */
    uint8_t temp;
    if (pSPIHandle->txState != SPI_BUSY_IN_TX) {
        temp = pSPIHandle->pSPIx->DR;
        temp = pSPIHandle->pSPIx->SR;
    }
    (void)temp;

    SPI_ApplicationEventCallback(pSPIHandle, SPI_EVENT_OVR_ERR);
}


void SPI_IRQHandling(SPI_Handle_t *pSPIHandle) {
    /* Check TXE interrupt source. */
    uint8_t temp1;
    uint8_t temp2;

    temp1 = pSPIHandle->pSPIx->SR & (1 << SPI_SR_TXE);
    temp2 = pSPIHandle->pSPIx->CR2 & (1 << SPI_CR2_TXEIE);
    if (temp1 && temp2) {
        SPI_TXE_Handle(pSPIHandle);
    }

    temp1 = pSPIHandle->pSPIx->SR & (1 << SPI_SR_RXNE);
    temp2 = pSPIHandle->pSPIx->CR2 & (1 << SPI_CR2_RXNEIE);
    if (temp1 && temp2) {
        SPI_RXNE_Handle(pSPIHandle);
    }
    /* Check OVR error interrupt source. */
    temp1 = pSPIHandle->pSPIx->SR & (1 << SPI_SR_OVR);
    temp2 = pSPIHandle->pSPIx->CR2 & (1 << SPI_CR2_ERRIE);
    if (temp1 && temp2) {
        SPI_OVR_ERR_Handle(pSPIHandle);
    }
}

void SPI_PeripheralControl(SPI_RegDef_t *pSPIx, uint8_t State) {
	if (State == ENABLE) {
		pSPIx->CR1 |= (1 << SPI_CR1_SPE);
	} else {
		pSPIx->CR1 &= ~(1 << SPI_CR1_SPE);
	}
}

void SPI_SSIConfig(SPI_RegDef_t *pSPIx, uint8_t State) {
	if (State == ENABLE) {
		pSPIx->CR1 |= (1 << SPI_CR1_SSI);
	} else {
		pSPIx->CR1 &= ~(1 << SPI_CR1_SSI);
	}
}


void SPI_SSOEConfig(SPI_RegDef_t *pSPIx, uint8_t State) {
	if (State == ENABLE) {
		pSPIx->CR2 |= (1 << SPI_CR2_SSOE);
	} else {
		pSPIx->CR2 &= ~(1 << SPI_CR2_SSOE);
	}
}


uint8_t SPI_CheckPeripheralControl(SPI_RegDef_t *pSPIx) {
	if(pSPIx->CR1 & (1 << SPI_CR1_SPE)) {
		return FLAG_SET;
	}
	return FLAG_RESET;
}

void delay(uint32_t cycles) {
    for (uint32_t i = 0; i < cycles; i++);
}


void SPI_StartTransaction() {
	GPIO_WriteToOutputPin(GPIOD, 14, RESET);
}

void SPI_EndTransaction() {
	GPIO_WriteToOutputPin(GPIOD, 14, SET);
}

void SPI_WaitTxComplete() {
	while (!SPI_GetSRFlagStatus(SPI1, SPI_TXE_FLAG));
}

void SPI_WaitRxComplete() {
	while (!SPI_GetSRFlagStatus(SPI1, SPI_RXNE_FLAG));
}


uint8_t SPI_SendDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pTxBuffer, uint32_t len) {
    uint8_t state = pSPIHandle->txState;
    if (state != SPI_BUSY_IN_TX) {
        pSPIHandle->pTxBuffer = pTxBuffer;
        pSPIHandle->txLen = len;
        pSPIHandle->txState = SPI_BUSY_IN_TX;
        /* Enable TXE interrupt; ISR drains the TX buffer. */
        pSPIHandle->pSPIx->CR2 |= (1 << SPI_CR2_TXEIE);
    }
    return state;
}

uint8_t SPI_ReceiveDataIT(SPI_Handle_t *pSPIHandle, volatile uint8_t *pRxBuffer, uint32_t len) {
    uint8_t state = pSPIHandle->rxState;
    if (state != SPI_BUSY_IN_RX) {
        pSPIHandle->pRxBuffer = pRxBuffer;
        pSPIHandle->rxLen = len;
        pSPIHandle->rxState = SPI_BUSY_IN_RX;
        /* Enable RXNE interrupt; ISR fills the RX buffer. */
        pSPIHandle->pSPIx->CR2 |= (1 << SPI_CR2_RXNEIE);
    }
    return state;
}


void SPI_ClearOVRFlag(SPI_RegDef_t *pSPIx) {
    uint8_t temp;
    temp = pSPIx->DR;
    temp = pSPIx->SR;
    (void)temp;
}


__weak void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle, uint8_t appEvent) {
    /* Weak default callback. Application may override. */
}






