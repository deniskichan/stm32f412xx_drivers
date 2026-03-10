/*
 * SPI Peripheral Driver. Provides configuration, data transfer,
 * interrupt handling, and control functions for SPI peripherals.
 */


#ifndef INC_STM32F412XX_SPI_H_
#define INC_STM32F412XX_SPI_H_

#include "stm32f412xx.h"


/* Configuration structure for SPIx peripheral */
typedef struct {
	uint8_t SPI_DeviceMode;
	uint8_t SPI_BusConfig;
	uint8_t SPI_SclkSpeed;
	uint8_t SPI_DFF;
	uint8_t SPI_CPOL;
	uint8_t SPI_CPHA;
	uint8_t SPI_SSM;
}SPI_Config_t;


/* Handle structure for SPIx peripheral */
typedef struct {
	SPI_RegDef_t *pSPIx;
	SPI_Config_t SPIConfig;
	volatile uint8_t *pTxBuffer;
	volatile uint8_t *pRxBuffer;
	uint32_t txLen;
	uint32_t rxLen;
	uint8_t txState;
	uint8_t rxState;
} SPI_Handle_t;


/* Bit positions definitions of SPI peripheral */
#define SPI_CR1_CPHA        0
#define SPI_CR1_CPOL        1
#define SPI_CR1_MSTR        2
#define SPI_CR1_BR          3
#define SPI_CR1_SPE         6
#define SPI_CR1_LSBFIRST    7
#define SPI_CR1_SSI         8
#define SPI_CR1_SSM         9
#define SPI_CR1_RXONLY      10
#define SPI_CR1_DFF         11
#define SPI_CR1_BIDIOE      14
#define SPI_CR1_BIDIMODE    15

#define SPI_CR2_RXDMAEN     0
#define SPI_CR2_TXDMAEN     1
#define SPI_CR2_SSOE        2
#define SPI_CR2_FRF         4
#define SPI_CR2_ERRIE       5
#define SPI_CR2_RXNEIE      6
#define SPI_CR2_TXEIE       7

#define SPI_SR_RXNE         0
#define SPI_SR_TXE          1
#define SPI_SR_CHSIDE       2
#define SPI_SR_UDR          3
#define SPI_SR_CRCERR       4
#define SPI_SR_MODF         5
#define SPI_SR_OVR          6
#define SPI_SR_BSY          7
#define SPI_SR_FRE          8


/* SPI_DeviceMode */
#define SPI_DEVICE_MODE_MASTER				1
#define SPI_DEVICE_MODE_SLAVE				0

/* SPI_BusConfig */
#define SPI_BUS_CONFIG_FD					1
#define SPI_BUS_CONFIG_HDF					2
#define SPI_BUS_CONFIG_SIMPLEX_RXONLY		3

/* SPI_SclkSpeed */
#define SPI_SCLK_SPEED_DIV2					0
#define SPI_SCLK_SPEED_DIV4					1
#define SPI_SCLK_SPEED_DIV8					2
#define SPI_SCLK_SPEED_DIV16				3
#define SPI_SCLK_SPEED_DIV32				4
#define SPI_SCLK_SPEED_DIV64				5
#define SPI_SCLK_SPEED_DIV128				6
#define SPI_SCLK_SPEED_DIV256				7

/* SPI_DFF */
#define SPI_DFF_8BITS						0
#define SPI_DFF_16BITS						1


/* SPI_CPOL */
#define SPI_CPOL_HIGH						1
#define SPI_CPOL_LOW						0

/* SPI_CPHA */
#define SPI_CPHA_HIGH						1
#define SPI_CPHA_LOW						0

/* SPI_SSM */
#define SPI_SSM_EN							1
#define SPI_SSM_DI							0

/* SPI related status flags */
#define SPI_RXNE_FLAG   					(1U << SPI_SR_RXNE)
#define SPI_TXE_FLAG    					(1U << SPI_SR_TXE)
#define SPI_CHSIDE_FLAG 					(1U << SPI_SR_CHSIDE)
#define SPI_UDR_FLAG    					(1U << SPI_SR_UDR)
#define SPI_CRCERR_FLAG 					(1U << SPI_SR_CRCERR)
#define SPI_MODF_FLAG   					(1U << SPI_SR_MODF)
#define SPI_OVR_FLAG    					(1U << SPI_SR_OVR)
#define SPI_BSY_FLAG    					(1U << SPI_SR_BSY)
#define SPI_FRE_FLAG    					(1U << SPI_SR_FRE)


/*
 * Possible SPI Application States
 */
#define SPI_READY                           1
#define SPI_BUSY_IN_RX                      2
#define SPI_BUSY_IN_TX                      3


/* Possible SPI Application events */

#define SPI_EVENT_TX_CMPLT                  1
#define SPI_EVENT_RX_CMPLT                  2
#define SPI_EVENT_OVR_ERR                   3
#define SPI_EVENT_CRC_ERR                   4

/* Driver API */

/* Enables or disables the clock for the selected SPI peripheral */
void SPI_PeriClockControl(SPI_RegDef_t *pSPIx, uint8_t State);

/* Initializes SPI registers from the handle configuration */
void SPI_Init(SPI_Handle_t *pSPIHandle);

/* Resets SPI registers to default reset values */
void SPI_DeInit(SPI_RegDef_t *pSPIx);


/* Sends bytes in polling mode (blocking) */
void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t len);

/* Receives bytes in polling mode (blocking) */
void SPI_ReceiveData(SPI_RegDef_t *pSPIx, uint8_t *pRxBuffer, uint32_t len);

/* Starts non-blocking transmit and returns current SPI state */
uint8_t SPI_SendDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pTxBuffer, uint32_t len);

/* Starts non-blocking receive and returns current SPI state */
uint8_t SPI_ReceiveDataIT(SPI_Handle_t *pSPIHandle, volatile uint8_t *pRxBuffer, uint32_t len);



/* Enables or disables a given NVIC IRQ line for SPI */
void SPI_IRQInterruptConfig(uint8_t IRQNumber, uint8_t State);

/* Sets NVIC priority for the selected SPI IRQ */
void SPI_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);

/* Main IRQ handler for TXE, RXNE and OVR events */
void SPI_IRQHandling(SPI_Handle_t *pSPIHandle);


/* Turns SPI peripheral on or off (SPE bit) */
void SPI_PeripheralControl(SPI_RegDef_t *pSPIx, uint8_t State);

/* Controls SSI bit for software slave management */
void SPI_SSIConfig(SPI_RegDef_t *pSPIx, uint8_t State);

/* Controls SSOE bit for hardware NSS output behavior */
void SPI_SSOEConfig(SPI_RegDef_t *pSPIx, uint8_t State);

/* Returns SR flag state (SET/RESET) */
uint8_t SPI_GetSRFlagStatus(SPI_RegDef_t *pSPIx, uint32_t flagName);

/* Returns whether SPI is enabled (SPE bit state) */
uint8_t SPI_CheckPeripheralControl(SPI_RegDef_t *pSPIx);

/* Clears SPI overrun flag by DR/SR read sequence */
void SPI_ClearOVRFlag(SPI_RegDef_t *pSPIx);

/* Finishes interrupt-driven transmit and resets TX state */
void SPI_CloseTransmission(SPI_Handle_t *pSPIHandle);

/* Finishes interrupt-driven receive and resets RX state */
void SPI_CloseReception(SPI_Handle_t *pSPIHandle);


/* Weak callback hook for SPI application events/errors */
void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle, uint8_t appEvent);


/* Asserts NSS line for app-level SPI transaction framing */
void SPI_StartTransaction();

/* De-asserts NSS line for app-level SPI transaction framing */
void SPI_EndTransaction();

/* Waits until SPI transmit buffer becomes empty */
void SPI_WaitTxComplete();

/* Waits until SPI receive buffer has data */
void SPI_WaitRxComplete();

/* Busy-wait delay helper used by simple demos */
void delay(uint32_t cycles);



#define NACK 					0xA5
#define ACK  					0xF5

#define COMMAND_LED_CTRL   		0x50
#define COMMAND_SENSOR_READ 	0x51
#define COMMAND_LED_READ    	0x52
#define COMMAND_PRINT       	0x53
#define COMMAND_ID_READ     	0x54



#endif /* INC_STM32F412XX_SPI_H_ */
