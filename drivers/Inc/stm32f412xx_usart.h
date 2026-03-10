/*
 * stm32f412xx_usart.h
 *
 * USART driver header file for STM32F412.
 * Used for bare-metal driver development.
 */

#ifndef STM32F412XX_USART_H_
#define STM32F412XX_USART_H_

#include "stm32f412xx.h"


/* Configuration structure for USARTx peripheral */
typedef struct
{
	uint8_t USART_Mode;
	uint32_t USART_Baud;
	uint8_t USART_NoOfStopBits;
	uint8_t USART_WordLength;
	uint8_t USART_ParityControl;
	uint8_t USART_HWFlowControl;
}USART_Config_t;


/* Handle structure for USARTx peripheral */
typedef struct
{
	USART_RegDef_t *pUSARTx;
	USART_Config_t   USART_Config;
	__vo uint8_t *pTxBuffer;
	__vo uint8_t *pRxBuffer;
	__vo uint32_t TxLen;
	__vo uint32_t RxLen;
	__vo uint8_t TxBusyState;
	__vo uint8_t RxBusyState;
}USART_Handle_t;


/* Bit position definitions of USART peripheral */
#define USART_CR1_SBK					0
#define USART_CR1_RWU 					1
#define USART_CR1_RE  					2
#define USART_CR1_TE 					3
#define USART_CR1_IDLEIE 				4
#define USART_CR1_RXNEIE  				5
#define USART_CR1_TCIE					6
#define USART_CR1_TXEIE					7
#define USART_CR1_PEIE 					8
#define USART_CR1_PS 					9
#define USART_CR1_PCE 					10
#define USART_CR1_WAKE  				11
#define USART_CR1_M 					12
#define USART_CR1_UE 					13
#define USART_CR1_OVER8  				15



#define USART_CR2_ADD   				0
#define USART_CR2_LBDL   				5
#define USART_CR2_LBDIE  				6
#define USART_CR2_LBCL   				8
#define USART_CR2_CPHA   				9
#define USART_CR2_CPOL   				10
#define USART_CR2_CLKEN   				11
#define USART_CR2_STOP   				12
#define USART_CR2_LINEN   				14


#define USART_CR3_EIE   				0
#define USART_CR3_IREN   				1
#define USART_CR3_IRLP  				2
#define USART_CR3_HDSEL   				3
#define USART_CR3_NACK   				4
#define USART_CR3_SCEN   				5
#define USART_CR3_DMAR  				6
#define USART_CR3_DMAT   				7
#define USART_CR3_RTSE   				8
#define USART_CR3_CTSE   				9
#define USART_CR3_CTSIE   				10
#define USART_CR3_ONEBIT   				11

#define USART_SR_PE        				0
#define USART_SR_FE        				1
#define USART_SR_NE        				2
#define USART_SR_ORE       				3
#define USART_SR_IDLE       			4
#define USART_SR_RXNE        			5
#define USART_SR_TC        				6
#define USART_SR_TXE        			7
#define USART_SR_LBD        			8
#define USART_SR_CTS        			9

/* USART_Mode */
#define USART_MODE_ONLY_TX 				0
#define USART_MODE_ONLY_RX 				1
#define USART_MODE_TXRX  				2

/* USART_Baud */
#define USART_STD_BAUD_1200					1200
#define USART_STD_BAUD_2400					2400
#define USART_STD_BAUD_9600					9600
#define USART_STD_BAUD_19200 				19200
#define USART_STD_BAUD_38400 				38400
#define USART_STD_BAUD_57600 				57600
#define USART_STD_BAUD_115200 				115200
#define USART_STD_BAUD_230400 				230400
#define USART_STD_BAUD_460800 				460800
#define USART_STD_BAUD_921600 				921600
#define USART_STD_BAUD_2M 					2000000
#define USART_STD_BAUD_3M 					3000000


/* USART_ParityControl */
#define USART_PARITY_EN_ODD   			2
#define USART_PARITY_EN_EVEN  			1
#define USART_PARITY_DISABLE   			0

/* USART_WordLength */
#define USART_WORDLEN_8BITS  			0
#define USART_WORDLEN_9BITS  			1

/* USART_NoOfStopBits */
#define USART_STOPBITS_1    			 0
#define USART_STOPBITS_0_5  			 1
#define USART_STOPBITS_2     			 2
#define USART_STOPBITS_1_5   			 3


/* USART_HWFlowControl */
#define USART_HW_FLOW_CTRL_NONE    		0
#define USART_HW_FLOW_CTRL_CTS    		1
#define USART_HW_FLOW_CTRL_RTS    		2
#define USART_HW_FLOW_CTRL_CTS_RTS		3


/* USART flags */
#define USART_FLAG_SR_PE 			(1U << USART_SR_PE)
#define USART_FLAG_SR_FE 			(1U << USART_SR_FE)
#define USART_FLAG_SR_NE 			(1U << USART_SR_NE)
#define USART_FLAG_SR_ORE 			(1U << USART_SR_ORE)
#define USART_FLAG_SR_IDLE 			(1U << USART_SR_IDLE)
#define USART_FLAG_SR_RXNE 			(1U << USART_SR_RXNE)
#define USART_FLAG_SR_TC 			(1U << USART_SR_TC)
#define USART_FLAG_SR_TXE 			(1U << USART_SR_TXE)
#define USART_FLAG_SR_LBD 			(1U << USART_SR_LBD)
#define USART_FLAG_SR_CTS 			(1U << USART_SR_CTS)

#define USART_FLAG_CR1_SBK          (1U << USART_CR1_SBK)
#define USART_FLAG_CR1_RWU          (1U << USART_CR1_RWU)
#define USART_FLAG_CR1_RE           (1U << USART_CR1_RE)
#define USART_FLAG_CR1_TE           (1U << USART_CR1_TE)
#define USART_FLAG_CR1_IDLEIE       (1U << USART_CR1_IDLEIE)
#define USART_FLAG_CR1_RXNEIE       (1U << USART_CR1_RXNEIE)
#define USART_FLAG_CR1_TCIE         (1U << USART_CR1_TCIE)
#define USART_FLAG_CR1_TXEIE        (1U << USART_CR1_TXEIE)
#define USART_FLAG_CR1_PEIE         (1U << USART_CR1_PEIE)
#define USART_FLAG_CR1_PS           (1U << USART_CR1_PS)
#define USART_FLAG_CR1_PCE          (1U << USART_CR1_PCE)
#define USART_FLAG_CR1_WAKE         (1U << USART_CR1_WAKE)
#define USART_FLAG_CR1_M            (1U << USART_CR1_M)
#define USART_FLAG_CR1_UE           (1U << USART_CR1_UE)

#define USART_FLAG_CR2_ADD          (1U << USART_CR2_ADD)
#define USART_FLAG_CR2_LBDL         (1U << USART_CR2_LBDL)
#define USART_FLAG_CR2_LBDIE        (1U << USART_CR2_LBDIE)
#define USART_FLAG_CR2_LBCL         (1U << USART_CR2_LBCL)
#define USART_FLAG_CR2_CPHA         (1U << USART_CR2_CPHA)
#define USART_FLAG_CR2_CPOL         (1U << USART_CR2_CPOL)
#define USART_FLAG_CR2_CLKEN        (1U << USART_CR2_CLKEN)
#define USART_FLAG_CR2_STOP         (1U << USART_CR2_STOP)
#define USART_FLAG_CR2_LINEN        (1U << USART_CR2_LINEN)

#define USART_FLAG_CR3_EIE          (1U << USART_CR3_EIE)
#define USART_FLAG_CR3_IREN         (1U << USART_CR3_IREN)
#define USART_FLAG_CR3_IRLP         (1U << USART_CR3_IRLP)
#define USART_FLAG_CR3_HDSEL        (1U << USART_CR3_HDSEL)
#define USART_FLAG_CR3_NACK         (1U << USART_CR3_NACK)
#define USART_FLAG_CR3_SCEN         (1U << USART_CR3_SCEN)
#define USART_FLAG_CR3_DMAR         (1U << USART_CR3_DMAR)
#define USART_FLAG_CR3_DMAT         (1U << USART_CR3_DMAT)
#define USART_FLAG_CR3_RTSE         (1U << USART_CR3_RTSE)
#define USART_FLAG_CR3_CTSE         (1U << USART_CR3_CTSE)
#define USART_FLAG_CR3_CTSIE        (1U << USART_CR3_CTSIE)



/* Application states */
#define USART_BUSY_IN_RX 1
#define USART_BUSY_IN_TX 2
#define USART_READY 0


/* USART event macros */
#define 	USART_EVENT_TX_CMPLT   0
#define		USART_EVENT_RX_CMPLT   1
#define		USART_EVENT_IDLE        2
#define		USART_EVENT_CTS       3
#define		USART_EVENT_PE        4
#define		USART_ERR_FE     	5
#define		USART_ERR_NE    	 6
#define		USART_ERR_ORE    	7

/* Driver API */


/* Enables or disables the clock for the selected USART peripheral */
void USART_PeriClockControl(USART_RegDef_t *pUSARTx, uint8_t State);

/* Initializes USART registers from the handle configuration */
void USART_Init(USART_Handle_t *pUSARTHandle);

/* Resets USART registers to default reset values */
void USART_DeInit(USART_RegDef_t *pUSARTx);

/* Sends data in polling mode (blocking) */
void USART_SendData(USART_Handle_t *pUSARTHandle, uint8_t *pTxBuffer, uint32_t Len);

/* Receives data in polling mode (blocking) */
void USART_ReceiveData(USART_Handle_t *pUSARTHandle, uint8_t *pRxBuffer, uint32_t Len);

/* Starts interrupt-based transmit and returns current state */
uint8_t USART_SendDataIT(USART_Handle_t *pUSARTHandle, uint8_t *pTxBuffer, uint32_t Len);

/* Starts interrupt-based receive and returns current state */
uint8_t USART_ReceiveDataIT(USART_Handle_t *pUSARTHandle, uint8_t *pRxBuffer, uint32_t Len);

/* Enables or disables a given NVIC IRQ line for USART */
void USART_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);

/* Sets NVIC priority for the selected USART IRQ */
void USART_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);

/* Main USART interrupt handler */
void USART_IRQHandling(USART_Handle_t *pUSARTHandle);

/* Returns SR flag state (SET/RESET) */
uint8_t USART_GetSRFlagStatus(USART_RegDef_t *pUSARTx, uint32_t StatusFlagName);

/* Returns CR1 flag state (SET/RESET) */
uint8_t USART_GetCR1FlagStatus(USART_RegDef_t *pUSARTx, uint32_t StatusFlagName);

/* Returns CR2 flag state (SET/RESET) */
uint8_t USART_GetCR2FlagStatus(USART_RegDef_t *pUSARTx, uint32_t StatusFlagName);

/* Returns CR3 flag state (SET/RESET) */
uint8_t USART_GetCR3FlagStatus(USART_RegDef_t *pUSARTx, uint32_t StatusFlagName);


/* Clears selected USART status flag bit */
void USART_ClearFlag(USART_RegDef_t *pUSARTx, uint16_t StatusFlagName);

/* Turns USART peripheral on or off (UE bit) */
void USART_PeripheralControl(USART_RegDef_t *pUSARTx, uint8_t State);

/* Calculates and writes BRR for the requested baud rate */
void USART_SetBaudRate(USART_RegDef_t *pUSARTx, uint32_t BaudRate);


/* Weak callback hook for USART application events/errors. */
void USART_ApplicationEventCallback(USART_Handle_t *pUSARTHandle, uint8_t ApEv);




#endif /* STM32F412XX_USART_H_ */



