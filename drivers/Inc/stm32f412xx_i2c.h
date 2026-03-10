/*
 * stm32f412xx_i2c.h
 *
 * I2C driver header file for STM32F412.
 * Used for bare-metal driver development.
 */

#ifndef INC_STM32F412XX_I2C_H_
#define INC_STM32F412XX_I2C_H_

#include "stm32f412xx.h"

/* Configuration structure for I2Cx peripheral */
typedef struct {
	uint32_t I2C_SCLSpeed;
	uint8_t  I2C_DeviceAddress;
	uint8_t  I2C_AckControl;
	uint8_t  I2C_FMDutyCycle;

}I2C_Config_t;

/* Handle structure for I2Cx peripheral */
typedef struct {
	I2C_RegDef_t *pI2Cx;
	I2C_Config_t I2C_Config;
	uint8_t *pTxBuffer;
	uint8_t *pRxBuffer;
	uint32_t TxLen;
	uint32_t RxLen;
	uint8_t TxRxState;
	uint8_t DevAddr;
    uint32_t RxSize;
    uint8_t Sr;
}I2C_Handle_t;



/* Bit positions definitions of I2C peripheral */

#define I2C_CR1_PE					0
#define I2C_CR1_SMBUS				1
#define I2C_CR1_SMBTYPE				3
#define I2C_CR1_ENARP				4
#define I2C_CR1_ENPEC				5
#define I2C_CR1_ENGC				6
#define I2C_CR1_NOSTRETCH			7
#define I2C_CR1_START				8
#define I2C_CR1_STOP				9
#define I2C_CR1_ACK					10
#define I2C_CR1_POS					11
#define I2C_CR1_PEC					12
#define I2C_CR1_ALERT				13
#define I2C_CR1_SWRST				15

#define I2C_CR2_FREQ				0
#define I2C_CR2_ITERREN				8
#define I2C_CR2_ITEVTEN				9
#define I2C_CR2_ITBUFEN				10
#define I2C_CR2_DMAEN				11
#define I2C_CR2_LAST				12

#define I2C_OAR1_ADD0				0
#define I2C_OAR1_ADD7_1				1
#define I2C_OAR1_ADD9_8				8
#define I2C_OAR1_ADDMODE			15

#define I2C_SR1_SB					0
#define I2C_SR1_ADDR				1
#define I2C_SR1_BTF					2
#define I2C_SR1_ADD10				3
#define I2C_SR1_STOPF				4
#define I2C_SR1_RXNE				6
#define I2C_SR1_TXE					7
#define I2C_SR1_BERR				8
#define I2C_SR1_ARLO				9
#define I2C_SR1_AF					10
#define I2C_SR1_OVR					11
#define I2C_SR1_PECERR				12
#define I2C_SR1_TIMEOUT				14
#define I2C_SR1_SMBALERT			15

#define I2C_SR2_MSL					0
#define I2C_SR2_BUSY				1
#define I2C_SR2_TRA					2
#define I2C_SR2_GENCALL				4
#define I2C_SR2_SMBDEFAULT			5
#define I2C_SR2_SMBHOST				6
#define I2C_SR2_DUALF				7
#define I2C_SR2_PEC					8

#define I2C_CCR_CCR					0
#define I2C_CCR_DUTY				14
#define I2C_CCR_FS					15


/* I2C application states */
#define I2C_READY 					0
#define I2C_BUSY_IN_RX 				1
#define I2C_BUSY_IN_TX 				2

/* I2C_SCLSpeed */
#define I2C_SCL_SPEED_SM 	100000
#define I2C_SCL_SPEED_FM4K 	400000
#define I2C_SCL_SPEED_FM2K  200000


/* I2C_AckControl */
#define I2C_ACK_ENABLE        1
#define I2C_ACK_DISABLE       0


/* I2C_FMDutyCycle */
#define I2C_FM_DUTY_2        0
#define I2C_FM_DUTY_16_9     1

/*
 * Flag masks from bit positions
 */

/* I2C_CR1 flags */
#define I2C_FLAG_CR1_PE            (1U << I2C_CR1_PE)
#define I2C_FLAG_CR1_SMBUS         (1U << I2C_CR1_SMBUS)
#define I2C_FLAG_CR1_SMBTYPE       (1U << I2C_CR1_SMBTYPE)
#define I2C_FLAG_CR1_ENARP         (1U << I2C_CR1_ENARP)
#define I2C_FLAG_CR1_ENPEC         (1U << I2C_CR1_ENPEC)
#define I2C_FLAG_CR1_ENGC          (1U << I2C_CR1_ENGC)
#define I2C_FLAG_CR1_NOSTRETCH     (1U << I2C_CR1_NOSTRETCH)
#define I2C_FLAG_CR1_START         (1U << I2C_CR1_START)
#define I2C_FLAG_CR1_STOP          (1U << I2C_CR1_STOP)
#define I2C_FLAG_CR1_ACK           (1U << I2C_CR1_ACK)
#define I2C_FLAG_CR1_POS           (1U << I2C_CR1_POS)
#define I2C_FLAG_CR1_PEC           (1U << I2C_CR1_PEC)
#define I2C_FLAG_CR1_ALERT         (1U << I2C_CR1_ALERT)
#define I2C_FLAG_CR1_SWRST         (1U << I2C_CR1_SWRST)

/* I2C_CR2 flags */
#define I2C_FLAG_CR2_ITERREN       (1U << I2C_CR2_ITERREN)
#define I2C_FLAG_CR2_ITEVTEN       (1U << I2C_CR2_ITEVTEN)
#define I2C_FLAG_CR2_ITBUFEN       (1U << I2C_CR2_ITBUFEN)
#define I2C_FLAG_CR2_DMAEN         (1U << I2C_CR2_DMAEN)
#define I2C_FLAG_CR2_LAST          (1U << I2C_CR2_LAST)

/* FREQ is a field, not a single flag */
#define I2C_CR2_FREQ_MASK          0x3F

/* I2C_SR1 flags */
#define I2C_FLAG_SR1_SB            (1U << I2C_SR1_SB)
#define I2C_FLAG_SR1_ADDR          (1U << I2C_SR1_ADDR)
#define I2C_FLAG_SR1_BTF           (1U << I2C_SR1_BTF)
#define I2C_FLAG_SR1_ADD10         (1U << I2C_SR1_ADD10)
#define I2C_FLAG_SR1_STOPF         (1U << I2C_SR1_STOPF)
#define I2C_FLAG_SR1_RXNE          (1U << I2C_SR1_RXNE)
#define I2C_FLAG_SR1_TXE           (1U << I2C_SR1_TXE)
#define I2C_FLAG_SR1_BERR          (1U << I2C_SR1_BERR)
#define I2C_FLAG_SR1_ARLO          (1U << I2C_SR1_ARLO)
#define I2C_FLAG_SR1_AF            (1U << I2C_SR1_AF)
#define I2C_FLAG_SR1_OVR           (1U << I2C_SR1_OVR)
#define I2C_FLAG_SR1_PECERR        (1U << I2C_SR1_PECERR)
#define I2C_FLAG_SR1_TIMEOUT       (1U << I2C_SR1_TIMEOUT)
#define I2C_FLAG_SR1_SMBALERT      (1U << I2C_SR1_SMBALERT)

/* I2C_SR2 flags */
#define I2C_FLAG_SR2_MSL           (1U << I2C_SR2_MSL)
#define I2C_FLAG_SR2_BUSY          (1U << I2C_SR2_BUSY)
#define I2C_FLAG_SR2_TRA           (1U << I2C_SR2_TRA)
#define I2C_FLAG_SR2_GENCALL       (1U << I2C_SR2_GENCALL)
#define I2C_FLAG_SR2_SMBDEFAULT    (1U << I2C_SR2_SMBDEFAULT)
#define I2C_FLAG_SR2_SMBHOST       (1U << I2C_SR2_SMBHOST)
#define I2C_FLAG_SR2_DUALF         (1U << I2C_SR2_DUALF)

/* I2C_CCR flags */
#define I2C_FLAG_CCR_DUTY          (1U << I2C_CCR_DUTY)
#define I2C_FLAG_CCR_FS            (1U << I2C_CCR_FS)


/* I2C application events macros */
#define I2C_EV_TX_CMPLT  	 	0
#define I2C_EV_RX_CMPLT  	 	1
#define I2C_EV_STOP       		2
#define I2C_ERROR_BERR 	 		3
#define I2C_ERROR_ARLO  		4
#define I2C_ERROR_AF    		5
#define I2C_ERROR_OVR   		6
#define I2C_ERROR_TIMEOUT 		7
#define I2C_EV_DATA_REQ         8
#define I2C_EV_DATA_RCV         9

/* I2C ADDR macros */
#define I2C_ADDR_PHASE_OPERATION_WRITE  0
#define I2C_ADDR_PHASE_OPERATION_READ   1

/* I2C repeated start control macros */
#define I2C_SR_ENABLE           1
#define I2C_SR_DISABLE          0

/* Driver API */

/* Enables or disables the clock for the selected I2C peripheral */
void I2C_PeriClockControl(I2C_RegDef_t *pI2Cx, uint8_t State);

/* Initializes I2C with values from the handle configuration */
void I2C_Init(I2C_Handle_t *pI2CHandle);

/* Resets I2C registers to their default reset state */
void I2C_DeInit(I2C_RegDef_t *pI2Cx);


/* Sends bytes in master mode using polling (blocking) */
void I2C_MasterSendData(I2C_Handle_t *pI2CHandle, uint8_t *pTxbuffer, uint32_t Len, uint8_t SlaveAddr, uint8_t Sr);

/* Receives bytes in master mode using polling (blocking) */
void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuffer, uint8_t Len, uint8_t SlaveAddr, uint8_t Sr);

/* Starts non-blocking master transmit; returns current driver state */
uint8_t I2C_MasterSendDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pTxbuffer, uint32_t Len, uint8_t SlaveAddr, uint8_t Sr);

/* Starts non-blocking master receive; returns current driver state. */
uint8_t I2C_MasterReceiveDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuffer, uint8_t Len, uint8_t SlaveAddr, uint8_t Sr);

/* Finishes an active interrupt-based receive and clears handle state */
void I2C_CloseReceiveData(I2C_Handle_t *pI2CHandle);

/* Finishes an active interrupt-based transmit and clears handle state */
void I2C_CloseSendData(I2C_Handle_t *pI2CHandle);

/* Writes one byte to DR when acting as I2C slave transmitter */
void I2C_SlaveSendData(I2C_RegDef_t *pI2C, uint8_t data);

/* Reads one byte from DR when acting as I2C slave receiver */
uint8_t I2C_SlaveReceiveData(I2C_RegDef_t *pI2C);

/* Enables or disables a given NVIC IRQ line for I2C */
void I2C_IRQInterruptConfig(uint8_t IRQNumber, uint8_t State);

/* Sets NVIC priority for the selected I2C IRQ. */
void I2C_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);

/* Handles I2C event interrupts (SB/ADDR/TXE/RXNE/etc) */
void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle);

/* Handles I2C error interrupts (BERR/ARLO/AF/OVR/TIMEOUT) */
void I2C_ER_IRQHandling(I2C_Handle_t *pI2CHandle);


/* Turns the I2C peripheral on or off (PE bit) */
void I2C_PeripheralControl(I2C_RegDef_t *pI2Cx, uint8_t State);

/* Returns SR1 flag state (SET/RESET) */
uint8_t I2C_GetSR1FlagStatus(I2C_RegDef_t *pI2Cx , uint32_t FlagName);

/* Returns SR2 flag state (SET/RESET) */
uint8_t I2C_GetSR2FlagStatus(I2C_RegDef_t *pI2Cx , uint32_t FlagName);

/* Returns CR1 flag state (SET/RESET) */
uint8_t I2C_GetCR1FlagStatus(I2C_RegDef_t *pI2Cx , uint32_t FlagName);

/* Returns CR2 flag state (SET/RESET) */
uint8_t I2C_GetCR2FlagStatus(I2C_RegDef_t *pI2Cx, uint32_t FlagName);

/* Enables or disables hardware ACK generation */
void I2C_ManageAcking(I2C_RegDef_t *pI2Cx, uint8_t State);

/* Sets STOP bit to generate I2C stop condition on the bus */
void I2C_GenerateStopCondition(I2C_RegDef_t *pI2Cx);

/* Enables or disables event/error callback interrupts in slave mode */
void I2C_SlaveEnableDisableCallbackEvents(I2C_RegDef_t *pI2Cx, uint8_t State);

/* Weak callback hook for application-level I2C events/errors */
void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle, uint8_t AppEv);

#endif /* INC_STM32F412XX_I2C_H_ */
