/*
 * stm32f412xx_usart.c
 *
 * USART peripheral driver implementation for STM32F412.
 * Provides initialization, configuration, polling and interrupt-based
 * transmit/receive operations.
 */

#include "stm32f412xx_usart.h"




void USART_SetBaudRate(USART_RegDef_t *pUSARTx, uint32_t BaudRate) {
	uint32_t PCLKx;
	uint32_t usartdiv;
	uint32_t M_part, F_part;
	uint32_t tempreg = 0;

	if (pUSARTx == USART1 || pUSARTx == USART6) {
		PCLKx = RCC_GetPCLK2Value();
	} else {
		PCLKx = RCC_GetPCLK1Value();
	}

	if (pUSARTx->CR1 & (1 << USART_CR1_OVER8)) {
		usartdiv = ((25 * PCLKx) / (2 * BaudRate));
	} else {
		usartdiv = ((25 * PCLKx) / (4 * BaudRate));
	}
	M_part = usartdiv / 100;
	tempreg |= M_part << 4;
	F_part = usartdiv % 100;

	if (pUSARTx->CR1 & (1 << USART_CR1_OVER8)) {
		F_part = (((F_part * 8) + 50) / 100) & ((uint8_t) 0x07);

	} else {
		F_part = (((F_part * 16) + 50) / 100) & ((uint8_t) 0x0F);
	}
	tempreg |= F_part;

	pUSARTx->BRR = tempreg;
}

void USART_Init(USART_Handle_t *pUSARTHandle) {

	uint32_t tempreg = 0;

	USART_PeriClockControl(pUSARTHandle->pUSARTx, ENABLE);

	if (pUSARTHandle->USART_Config.USART_Mode == USART_MODE_ONLY_RX) {
		tempreg |= (1 << USART_CR1_RE);
	} else if (pUSARTHandle->USART_Config.USART_Mode == USART_MODE_ONLY_TX) {
		tempreg |= (1 << USART_CR1_TE);
	} else if (pUSARTHandle->USART_Config.USART_Mode == USART_MODE_TXRX) {
		tempreg |= ((1 << USART_CR1_RE) | (1 << USART_CR1_TE));
	}

	tempreg |= pUSARTHandle->USART_Config.USART_WordLength << USART_CR1_M;

	if (pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_EN_EVEN) {
		tempreg |= (1 << USART_CR1_PCE);

	} else if (pUSARTHandle->USART_Config.USART_ParityControl
			== USART_PARITY_EN_ODD) {
		tempreg |= (1 << USART_CR1_PCE);

		tempreg |= (1 << USART_CR1_PS);

	}
	pUSARTHandle->pUSARTx->CR1 = tempreg;
	tempreg = 0;
	tempreg |= pUSARTHandle->USART_Config.USART_NoOfStopBits << USART_CR2_STOP;
	pUSARTHandle->pUSARTx->CR2 = tempreg;
	tempreg = 0;

	if (pUSARTHandle->USART_Config.USART_HWFlowControl == USART_HW_FLOW_CTRL_CTS) {
		tempreg |= (1 << USART_CR3_CTSE);
	} else if (pUSARTHandle->USART_Config.USART_HWFlowControl
			== USART_HW_FLOW_CTRL_RTS) {
		tempreg |= (1 << USART_CR3_RTSE);
	} else if (pUSARTHandle->USART_Config.USART_HWFlowControl
			== USART_HW_FLOW_CTRL_CTS_RTS) {
		tempreg |= ((1 << USART_CR3_CTSE) | (1 << USART_CR3_RTSE));
	}
	pUSARTHandle->pUSARTx->CR3 = tempreg;

	USART_SetBaudRate(pUSARTHandle->pUSARTx, pUSARTHandle->USART_Config.USART_Baud);
}

void USART_DeInit(USART_RegDef_t *pUSARTx) {
    if (pUSARTx == USART1)
        USART1_REG_RESET();
    else if (pUSARTx == USART2)
        USART2_REG_RESET();
    else if (pUSARTx == USART3)
        USART3_REG_RESET();
    else if (pUSARTx == USART6)
        USART6_REG_RESET();
}

void USART_PeripheralControl(USART_RegDef_t *pUSARTx, uint8_t State) {
    if (State == ENABLE)
        pUSARTx->CR1 |= (1 << 13);
    else if (State == DISABLE)
        pUSARTx->CR1 &= ~(1 << 13);
}

void USART_PeriClockControl(USART_RegDef_t *pUSARTx, uint8_t State) {
    if (State == ENABLE) {
        if (pUSARTx == USART1)
            USART1_PCLK_EN();
        else if (pUSARTx == USART2)
            USART2_PCLK_EN();
        else if (pUSARTx == USART3)
            USART3_PCLK_EN();
        else if (pUSARTx == USART6)
            USART6_PCLK_EN();
    } else {
         if (pUSARTx == USART1)
            USART1_PCLK_DI();
        else if (pUSARTx == USART2)
            USART2_PCLK_DI();
        else if (pUSARTx == USART3)
            USART3_PCLK_DI();
        else if (pUSARTx == USART6)
            USART6_PCLK_DI();
    }

}
uint8_t USART_GetSRFlagStatus(USART_RegDef_t *pUSARTx, uint32_t StatusFlagName) {
    return pUSARTx->SR & StatusFlagName ? ENABLE : DISABLE;
}

uint8_t USART_GetCR1FlagStatus(USART_RegDef_t *pUSARTx, uint32_t StatusFlagName) {
    return pUSARTx->CR1 & StatusFlagName ? ENABLE : DISABLE;
}

uint8_t USART_GetCR2FlagStatus(USART_RegDef_t *pUSARTx, uint32_t StatusFlagName) {
    return pUSARTx->CR2 & StatusFlagName ? ENABLE : DISABLE;
}

uint8_t USART_GetCR3FlagStatus(USART_RegDef_t *pUSARTx, uint32_t StatusFlagName) {
    return pUSARTx->CR3 & StatusFlagName ? ENABLE : DISABLE;
}

void USART_SendData(USART_Handle_t *pUSARTHandle, uint8_t *pTxBuffer, uint32_t Len) {
	uint16_t *pdata;
	for (uint32_t i = 0; i < Len; i++) {
		while (!USART_GetSRFlagStatus(pUSARTHandle->pUSARTx, USART_FLAG_SR_TXE));

		if (pUSARTHandle->USART_Config.USART_WordLength == USART_WORDLEN_9BITS) {
			pdata = (uint16_t*) pTxBuffer;
			pUSARTHandle->pUSARTx->DR = (*pdata & (uint16_t) 0x01FF);

			if (pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE) {
				pTxBuffer += 2;
			} else {
				pTxBuffer++;
			}
		} else {
			if (pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE) {
				pUSARTHandle->pUSARTx->DR = (*pTxBuffer & (uint8_t) 0xFF);
			} else {
				pUSARTHandle->pUSARTx->DR = (*pTxBuffer & (uint8_t) 0x7F);
			}
			pTxBuffer++;
		}
	}
	while (!USART_GetSRFlagStatus(pUSARTHandle->pUSARTx, USART_FLAG_SR_TC));
}


void USART_ReceiveData(USART_Handle_t *pUSARTHandle, uint8_t *pRxBuffer, uint32_t Len) {
	for (uint32_t i = 0; i < Len; i++) {
		while (!USART_GetSRFlagStatus(pUSARTHandle->pUSARTx, USART_FLAG_SR_RXNE));

		if (pUSARTHandle->USART_Config.USART_WordLength == USART_WORDLEN_9BITS) {
			if (pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE) {
				*((uint16_t*) pRxBuffer) = (pUSARTHandle->pUSARTx->DR & (uint16_t) 0x01FF);
				(uint16_t*) pRxBuffer++;
			} else {
				*pRxBuffer = (pUSARTHandle->pUSARTx->DR & (uint8_t) 0xFF);
				pRxBuffer++;
			}
		} else {
			if (pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE) {
				*pRxBuffer = (pUSARTHandle->pUSARTx->DR & (uint8_t) 0xFF);
			}
			else {
				*pRxBuffer = (pUSARTHandle->pUSARTx->DR & (uint8_t) 0x7F);
			}
			pRxBuffer++;
		}
	}
}

uint8_t USART_SendDataIT(USART_Handle_t *pUSARTHandle,uint8_t *pTxBuffer, uint32_t Len)
{
    uint8_t txstate = pUSARTHandle->TxBusyState;

    if(txstate != USART_BUSY_IN_TX)
    {
        pUSARTHandle->TxLen = Len;
        pUSARTHandle->pTxBuffer = pTxBuffer;
        pUSARTHandle->TxBusyState = USART_BUSY_IN_TX;
        pUSARTHandle->pUSARTx->CR1 |= (1 << USART_CR1_TXEIE);
        pUSARTHandle->pUSARTx->CR1 |= (1 << USART_CR1_TCIE);
    }
    return txstate;
}


uint8_t USART_ReceiveDataIT(USART_Handle_t *pUSARTHandle, uint8_t *pRxBuffer, uint32_t Len)
{
    uint8_t rxstate = pUSARTHandle->RxBusyState;

    if(rxstate != USART_BUSY_IN_RX)
    {
        pUSARTHandle->RxLen = Len;
        pUSARTHandle->pRxBuffer = pRxBuffer;
        pUSARTHandle->RxBusyState = USART_BUSY_IN_RX;

        pUSARTHandle->pUSARTx->CR1 |= (1 << USART_CR1_RXNEIE);
    }
    return rxstate;
}


void USART_ClearFlag(USART_RegDef_t *pUSARTx, uint16_t StatusFlagName) {
    pUSARTx->SR &= ~(1 << StatusFlagName);
}

void USART_IRQInterruptConfig(uint8_t IRQNumber, uint8_t State) {
    uint8_t NVICEnOrDiRegIndex = IRQNumber / 32;
    uint8_t NVICEnOrDiRegShift = IRQNumber % 32;
    if (State == ENABLE) {
        NVIC_ISER->IxER[NVICEnOrDiRegIndex] = (1 << NVICEnOrDiRegShift);
    } else {
        NVIC_ICER->IxER[NVICEnOrDiRegIndex] = (1 << NVICEnOrDiRegShift);
    }
}


void USART_IRQPriorityConfig(uint8_t IRQNumber,uint32_t IRQPriority) {
    uint8_t irpx = IRQNumber / 4;
    uint8_t irpxSection = IRQNumber % 4;

    uint8_t shiftAmount = (8 *irpxSection) + (8 - NO_PR_BITS_IMPLEMENTED);
    *(NVIC_PR_BASE_ADDR + irpx) |= (IRQPriority << shiftAmount);
}

void USART_IRQHandling(USART_Handle_t *pUSARTHandle) {
	uint32_t temp1, temp2;
	temp1 = USART_GetSRFlagStatus(pUSARTHandle->pUSARTx, USART_FLAG_SR_TC);
	temp2 = USART_GetCR1FlagStatus(pUSARTHandle->pUSARTx, USART_FLAG_CR1_TCIE);

	if (temp1 && temp2) {
		if (pUSARTHandle->TxBusyState == USART_BUSY_IN_TX) {
			if (!pUSARTHandle->TxLen) {
				pUSARTHandle->pUSARTx->SR &= ~(1 << USART_SR_TC);
				pUSARTHandle->pUSARTx->CR1 &= ~(1 << USART_CR1_TCIE);
				pUSARTHandle->TxBusyState = USART_READY;
				pUSARTHandle->pTxBuffer = NULL;
				pUSARTHandle->TxLen = 0;
				USART_ApplicationEventCallback(pUSARTHandle, USART_EVENT_TX_CMPLT);
			}
		}
	}
	temp1 = USART_GetSRFlagStatus(pUSARTHandle->pUSARTx, USART_FLAG_SR_TXE);
	temp2 = USART_GetCR1FlagStatus(pUSARTHandle->pUSARTx, USART_FLAG_CR1_TXEIE);

	if (temp1 && temp2) {
		if (pUSARTHandle->TxBusyState == USART_BUSY_IN_TX) {
			if (pUSARTHandle->TxLen > 0) {
				if (pUSARTHandle->USART_Config.USART_WordLength == USART_WORDLEN_9BITS) {
					uint16_t *pdata = (uint16_t*) pUSARTHandle->pTxBuffer;
					pUSARTHandle->pUSARTx->DR = (*pdata & (uint16_t) 0x01FF);

					if (pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE) {
						pUSARTHandle->pTxBuffer++;
						pUSARTHandle->pTxBuffer++;
						pUSARTHandle->TxLen--;
					} else {
						pUSARTHandle->pTxBuffer++;
						pUSARTHandle->TxLen--;
					}
				} else {
					pUSARTHandle->pUSARTx->DR = (*pUSARTHandle->pTxBuffer & (uint8_t) 0xFF);
					pUSARTHandle->pTxBuffer++;
					pUSARTHandle->TxLen--;
				}
			}
			if (pUSARTHandle->TxLen == 0) {
				pUSARTHandle->pUSARTx->CR1 &= ~(1 << USART_CR1_TXEIE);
			}
		}
	}
	temp1 = USART_GetSRFlagStatus(pUSARTHandle->pUSARTx, USART_FLAG_SR_RXNE);
	temp2 = USART_GetCR1FlagStatus(pUSARTHandle->pUSARTx, USART_FLAG_CR1_RXNEIE);

	if (temp1 && temp2) {
		if (pUSARTHandle->RxBusyState == USART_BUSY_IN_RX) {
			if (pUSARTHandle->RxLen > 0) {
				if (pUSARTHandle->USART_Config.USART_WordLength == USART_WORDLEN_9BITS) {

					if (pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE) {
						*((uint16_t*) pUSARTHandle->pRxBuffer) = (pUSARTHandle->pUSARTx->DR & (uint16_t) 0x01FF);

						pUSARTHandle->pRxBuffer++;
						pUSARTHandle->pRxBuffer++;
						pUSARTHandle->RxLen--;
					} else {
						*pUSARTHandle->pRxBuffer = (pUSARTHandle->pUSARTx->DR & (uint8_t) 0xFF);
						pUSARTHandle->pRxBuffer++;
						pUSARTHandle->RxLen--;
					}
				} else {
					if (pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE) {
						*pUSARTHandle->pRxBuffer =
								(uint8_t) (pUSARTHandle->pUSARTx->DR & (uint8_t) 0xFF);
					}
					else {
						*pUSARTHandle->pRxBuffer =(uint8_t) (pUSARTHandle->pUSARTx->DR & (uint8_t) 0x7F);
					}
					pUSARTHandle->pRxBuffer++;
					pUSARTHandle->RxLen--;
				}
			}
			if (!pUSARTHandle->RxLen) {
				pUSARTHandle->pUSARTx->CR1 &= ~(1 << USART_CR1_RXNEIE);
				pUSARTHandle->RxBusyState = USART_READY;
				USART_ApplicationEventCallback(pUSARTHandle,
						USART_EVENT_RX_CMPLT);
			}
		}
	}

	temp1 = USART_GetSRFlagStatus(pUSARTHandle->pUSARTx, USART_FLAG_SR_CTS);
	temp2 = USART_GetCR3FlagStatus(pUSARTHandle->pUSARTx, USART_FLAG_CR3_CTSE);
	if (temp1 && temp2) {
		pUSARTHandle->pUSARTx->SR &= ~(1 << USART_SR_CTS);
		USART_ApplicationEventCallback(pUSARTHandle, USART_EVENT_CTS);
	}

	temp1 = USART_GetSRFlagStatus(pUSARTHandle->pUSARTx, USART_FLAG_SR_IDLE);
	temp2 = USART_GetCR1FlagStatus(pUSARTHandle->pUSARTx, USART_FLAG_CR1_IDLEIE);

	if (temp1 && temp2) {
		uint8_t dummy = pUSARTHandle->pUSARTx->SR;
		dummy = pUSARTHandle->pUSARTx->DR;
		(void) dummy;
		USART_ApplicationEventCallback(pUSARTHandle, USART_EVENT_IDLE);
	}
	temp2 = USART_GetCR3FlagStatus(pUSARTHandle->pUSARTx, USART_FLAG_CR3_EIE);

	if (temp2) {
		temp1 = pUSARTHandle->pUSARTx->SR;
		if (USART_GetSRFlagStatus(pUSARTHandle->pUSARTx, USART_FLAG_SR_FE)) {
			uint8_t dummy = pUSARTHandle->pUSARTx->SR;
			dummy = pUSARTHandle->pUSARTx->DR;
			(void) dummy;
			USART_ApplicationEventCallback(pUSARTHandle, USART_ERR_FE);
		}

		if (USART_GetSRFlagStatus(pUSARTHandle->pUSARTx, USART_FLAG_SR_NE)) {
			uint8_t dummy = pUSARTHandle->pUSARTx->SR;
			dummy = pUSARTHandle->pUSARTx->DR;
			(void) dummy;
			USART_ApplicationEventCallback(pUSARTHandle, USART_ERR_NE);
		}
		if (USART_GetSRFlagStatus(pUSARTHandle->pUSARTx, USART_FLAG_SR_ORE)) {
			USART_ApplicationEventCallback(pUSARTHandle, USART_ERR_ORE);
		}
	}
}


__weak void USART_ApplicationEventCallback(USART_Handle_t *pUSARTHandle,uint8_t event)
{

}

