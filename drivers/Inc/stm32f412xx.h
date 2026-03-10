/*
 * stm32f412xx.h
 *
 * Register definitions and memory map for STM32F412.
 * Used for bare-metal driver development.
 */

#ifndef INC_STM32F412XX_H_
#define INC_STM32F412XX_H_

#include <stdint.h>
#include <stddef.h>


#define __vo                        volatile
#define __weak                      __attribute__((weak))


/* NVIC register addresses */
#define NVIC_ISER_BASEADDR			0xE000E100U
#define NVIC_ICER_BASEADDR			0XE000E180U

typedef struct {
	__vo uint32_t IxER[8];
}NVIC_IxER_RegDef_t;


#define NVIC_ISER					((NVIC_IxER_RegDef_t*) NVIC_ISER_BASEADDR)
#define NVIC_ICER					((NVIC_IxER_RegDef_t*) NVIC_ICER_BASEADDR)


#define NVIC_PR_BASE_ADDR			( (__vo uint32_t*) 0xE000E400U)

#define NO_PR_BITS_IMPLEMENTED		4



/* Memory base addresses */
#define FLASH_BASEADDR							0x08000000U
#define SRAM1_BASEADDR							0x20000000U
#define SRAM 									SRAM1_BASEADDR
#define ROM_BASEADDR							0x1FFF0000U

/* Bus domains */
#define PERIPH_BASEADDR							0x40000000U
#define APB1PERIPH_BASEADDR						PERIPH_BASEADDR
#define APB2PERIPH_BASEADDR						0x40010000U
#define AHB1PERIPH_BASEADDR						0x40020000U
#define AHB2PERIPH_BASEADDR						0x50000000U


/* AHB1 peripherals */
#define GPIOA_BASEADDR							(AHB1PERIPH_BASEADDR + 0x0000)
#define GPIOB_BASEADDR							(AHB1PERIPH_BASEADDR + 0x0400)
#define GPIOC_BASEADDR							(AHB1PERIPH_BASEADDR + 0x0800)
#define GPIOD_BASEADDR							(AHB1PERIPH_BASEADDR + 0x0C00)
#define GPIOE_BASEADDR							(AHB1PERIPH_BASEADDR + 0x1000)
#define GPIOF_BASEADDR							(AHB1PERIPH_BASEADDR + 0x1400)
#define GPIOG_BASEADDR							(AHB1PERIPH_BASEADDR + 0x1800)
#define GPIOH_BASEADDR							(AHB1PERIPH_BASEADDR + 0x1C00)
#define CRC_BASEADDR							(AHB1PERIPH_BASEADDR + 0x3000)
#define RCC_BASEADDR							(AHB1PERIPH_BASEADDR + 0x3800)
#define FLASH_INTERFACE_BASEADDR				(AHB1PERIPH_BASEADDR + 0x3C00)
#define DMA1_BASEADDR							(AHB1PERIPH_BASEADDR + 0x6000)
#define DMA2_BASEADDR							(AHB1PERIPH_BASEADDR + 0x6400)

/* APB1 peripherals */
#define TIM2_BASEADDR							(APB1PERIPH_BASEADDR + 0x0000)
#define TIM3_BASEADDR							(APB1PERIPH_BASEADDR + 0x0400)
#define TIM4_BASEADDR							(APB1PERIPH_BASEADDR + 0x0800)
#define TIM5_BASEADDR							(APB1PERIPH_BASEADDR + 0x0C00)
#define TIM6_BASEADDR							(APB1PERIPH_BASEADDR + 0x1000)
#define TIM7_BASEADDR							(APB1PERIPH_BASEADDR + 0x1400)
#define TIM12_BASEADDR							(APB1PERIPH_BASEADDR + 0x1800)
#define TIM13_BASEADDR							(APB1PERIPH_BASEADDR + 0x1C00)
#define TIM14_BASEADDR							(APB1PERIPH_BASEADDR + 0x2000)
#define RTC_BKP_BASEADDR						(APB1PERIPH_BASEADDR + 0x2800)
#define WWDG_BASEADDR							(APB1PERIPH_BASEADDR + 0x2C00)
#define IWDG_BASEADDR							(APB1PERIPH_BASEADDR + 0x3000)
#define I2S2EXT_BASEADDR						(APB1PERIPH_BASEADDR + 0x3400)
#define SPI2_I2S2_BASEADDR						(APB1PERIPH_BASEADDR + 0x3800)
#define SPI3_I2S3_BASEADDR						(APB1PERIPH_BASEADDR + 0x3C00)
#define I2S3EXT_BASEADDR						(APB1PERIPH_BASEADDR + 0x4000)
#define USART2_BASEADDR							(APB1PERIPH_BASEADDR + 0x4400)
#define USART3_BASEADDR							(APB1PERIPH_BASEADDR + 0x4800)
#define I2C1_BASEADDR							(APB1PERIPH_BASEADDR + 0x5400)
#define I2C2_BASEADDR							(APB1PERIPH_BASEADDR + 0x5800)
#define I2C3_BASEADDR							(APB1PERIPH_BASEADDR + 0x5C00)



/* APB2 peripherals */
#define TIM1_BASEADDR							(APB2PERIPH_BASEADDR + 0x0000)
#define TIM8_BASEADDR							(APB2PERIPH_BASEADDR + 0x0400)
#define USART1_BASEADDR							(APB2PERIPH_BASEADDR + 0x1000)
#define USART6_BASEADDR							(APB2PERIPH_BASEADDR + 0x1400)
#define ADC1_BASEADDR							(APB2PERIPH_BASEADDR + 0x2000)
#define SDIO_BASEADDR							(APB2PERIPH_BASEADDR + 0x2C00)
#define SPI1_I2S1_BASEADDR						(APB2PERIPH_BASEADDR + 0x3000)
#define SPI4_I2S4_BASEADDR						(APB2PERIPH_BASEADDR + 0x3400)
#define SYSCFG_BASEADDR							(APB2PERIPH_BASEADDR + 0x3800)
#define EXTI_BASEADDR							(APB2PERIPH_BASEADDR + 0x3C00)
#define TIM9_BASEADDR							(APB2PERIPH_BASEADDR + 0x4000)
#define TIM10_BASEADDR							(APB2PERIPH_BASEADDR + 0x4400)
#define TIM11_BASEADDR							(APB2PERIPH_BASEADDR + 0x4800)
#define SPI5_I2S5_BASEADDR						(APB2PERIPH_BASEADDR + 0x5000)
#define DFSDM1_BASEADDR							(APB2PERIPH_BASEADDR + 0x6000)

/* Peripheral register definition structures */

/* Peripheral register definition structure for GPIO */
typedef struct
{
    __vo uint32_t MODER;
    __vo uint32_t OTYPER;
    __vo uint32_t OSPEEDR;
    __vo uint32_t PUPDR;
    __vo uint32_t IDR;
    __vo uint32_t ODR;
    __vo uint32_t BSRR;
    __vo uint32_t LCKR;
    __vo uint32_t AFR[2];
} GPIO_RegDef_t;


/* Peripheral register definition structure for RCC */
typedef struct
{
	__vo uint32_t CR;
	__vo uint32_t PLLCFGR;
	__vo uint32_t CFGR;
	__vo uint32_t CIR;
	__vo uint32_t AHB1RSTR;
	__vo uint32_t AHB2RSTR;
	__vo uint32_t AHB3RSTR;
	uint32_t RESERVED_1;
	__vo uint32_t APB1RSTR;
	__vo uint32_t APB2RSTR;
	uint32_t RESERVED_2[2];
	__vo uint32_t AHB1ENR;
	__vo uint32_t AHB2ENR;
	__vo uint32_t AHB3ENR;
	uint32_t RESERVED_3;
	__vo uint32_t APB1ENR;
	__vo uint32_t APB2ENR;
	uint32_t RESERVED_4[2];
	__vo uint32_t AHB1LPENR;
	__vo uint32_t AHB2LPENR;
	__vo uint32_t AHB3LPENR;
	__vo uint32_t RESERVED_5;
	__vo uint32_t APB1LPENR;
	__vo uint32_t APB2LPENR;
	uint32_t RESERVED_6[2];
	__vo uint32_t BDCR;
	__vo uint32_t CSR;
	uint32_t RESERVED_7[2];
	__vo uint32_t SSCGR;
	__vo uint32_t PLLI2SCFGR;
	__vo uint32_t RESERVED_8;
	__vo uint32_t DCKCFGR;
	__vo uint32_t CKGATENR;
	__vo uint32_t DCKCFGR2;
} RCC_RegDef_t;


/*Peripheral register definition structure for SPI */
typedef struct
{
    __vo uint32_t CR1;
    __vo uint32_t CR2;
    __vo uint32_t SR;
    __vo uint32_t DR;
    __vo uint32_t CRCPR;
    __vo uint32_t RXCRCR;
    __vo uint32_t TXCRCR;
    __vo uint32_t I2SCFGR;
    __vo uint32_t I2SPR;
} SPI_RegDef_t;

/* Peripheral register definition structure for I2C */
typedef struct
{
  __vo uint32_t CR1;
  __vo uint32_t CR2;
  __vo uint32_t OAR1;
  __vo uint32_t OAR2;
  __vo uint32_t DR;
  __vo uint32_t SR1;
  __vo uint32_t SR2;
  __vo uint32_t CCR;
  __vo uint32_t TRISE;
  __vo uint32_t FLTR;
} I2C_RegDef_t;

/* Peripheral register definition structure for USART */
typedef struct
{
	__vo uint32_t SR;
	__vo uint32_t DR;
	__vo uint32_t BRR;
	__vo uint32_t CR1;
	__vo uint32_t CR2;
	__vo uint32_t CR3;
	__vo uint32_t GTPR;
} USART_RegDef_t;

/* Peripheral register definition structure for EXTI */
typedef struct {
	__vo uint32_t IMR;
	__vo uint32_t EMR;
	__vo uint32_t RTSR;
	__vo uint32_t FTSR;
	__vo uint32_t SWIER;
	__vo uint32_t PR;
} EXTI_RegDef_t;

/* Peripheral register definition structure for SYSCFG */
typedef struct {
	__vo uint32_t MEMRMP;
	__vo uint32_t PMC;
	__vo uint32_t EXTICR[4];
	uint32_t RESERVED;
	__vo uint32_t CFGR2;
	__vo uint32_t CMPCR;
	__vo uint32_t CFGR;
} SYSCFG_RegDef_t;


/* EXTI GPIO Ports */
#define EXTI_GPIOA 			0x0
#define EXTI_GPIOB 			0x1
#define EXTI_GPIOC 			0x2
#define EXTI_GPIOD 			0x3
#define EXTI_GPIOE 			0x4
#define EXTI_GPIOF 			0x5
#define EXTI_GPIOG 			0x6
#define EXTI_GPIOH 			0x7


/* Peripheral definitions (Peripheral base addresses typecasted to xxx_RegDef_t) */
#define GPIOA				((GPIO_RegDef_t*) GPIOA_BASEADDR)
#define GPIOB				((GPIO_RegDef_t*) GPIOB_BASEADDR)
#define GPIOC				((GPIO_RegDef_t*) GPIOC_BASEADDR)
#define GPIOD				((GPIO_RegDef_t*) GPIOD_BASEADDR)
#define GPIOE				((GPIO_RegDef_t*) GPIOE_BASEADDR)
#define GPIOF				((GPIO_RegDef_t*) GPIOF_BASEADDR)
#define GPIOG				((GPIO_RegDef_t*) GPIOG_BASEADDR)
#define GPIOH				((GPIO_RegDef_t*) GPIOH_BASEADDR)

#define RCC 				((RCC_RegDef_t*) RCC_BASEADDR)

#define EXTI				((EXTI_RegDef_t*) EXTI_BASEADDR)

#define SYSCFG				((SYSCFG_RegDef_t*) SYSCFG_BASEADDR)

#define SPI1				((SPI_RegDef_t*) SPI1_I2S1_BASEADDR)
#define SPI2				((SPI_RegDef_t*) SPI2_I2S2_BASEADDR)
#define SPI3				((SPI_RegDef_t*) SPI3_I2S3_BASEADDR)
#define SPI4				((SPI_RegDef_t*) SPI4_I2S4_BASEADDR)
#define SPI5				((SPI_RegDef_t*) SPI5_I2S5_BASEADDR)

#define I2C1                ((I2C_RegDef_t*)I2C1_BASEADDR)
#define I2C2                ((I2C_RegDef_t*)I2C2_BASEADDR)
#define I2C3                ((I2C_RegDef_t*)I2C3_BASEADDR)

#define USART1  			((USART_RegDef_t*)USART1_BASEADDR)
#define USART2  			((USART_RegDef_t*)USART2_BASEADDR)
#define USART3  			((USART_RegDef_t*)USART3_BASEADDR)
#define USART6  			((USART_RegDef_t*)USART6_BASEADDR)


/* Clock enable macros for GPIOx peripherals */
#define GPIOA_PCLK_EN()							( RCC->AHB1ENR |= (1 << 0) )
#define GPIOB_PCLK_EN()							( RCC->AHB1ENR |= (1 << 1) )
#define GPIOC_PCLK_EN()							( RCC->AHB1ENR |= (1 << 2) )
#define GPIOD_PCLK_EN()							( RCC->AHB1ENR |= (1 << 3) )
#define GPIOE_PCLK_EN()							( RCC->AHB1ENR |= (1 << 4) )
#define GPIOF_PCLK_EN()							( RCC->AHB1ENR |= (1 << 5) )
#define GPIOG_PCLK_EN()							( RCC->AHB1ENR |= (1 << 6) )
#define GPIOH_PCLK_EN()							( RCC->AHB1ENR |= (1 << 7) )


/* Clock enable macros for I2Cx peripherals */
#define I2C1_PCLK_EN()							( RCC->APB1ENR |= (1 << 21) )
#define I2C2_PCLK_EN()							( RCC->APB1ENR |= (1 << 22) )
#define I2C3_PCLK_EN()							( RCC->APB1ENR |= (1 << 23) )


/* Clock enable macros for SPIx peripherals */
#define SPI1_PCLK_EN()							( RCC->APB2ENR |= (1 << 12) )
#define SPI2_PCLK_EN()							( RCC->APB1ENR |= (1 << 14) )
#define SPI3_PCLK_EN()							( RCC->APB1ENR |= (1 << 15) )
#define SPI4_PCLK_EN()							( RCC->APB2ENR |= (1 << 13) )
#define SPI5_PCLK_EN()							( RCC->APB2ENR |= (1 << 20) )

/* Clock enable macros for USARTx peripherals */
#define USART1_PCLK_EN()						( RCC->APB2ENR |= (1 << 4) )
#define USART2_PCLK_EN()						( RCC->APB1ENR |= (1 << 17) )
#define USART3_PCLK_EN()						( RCC->APB1ENR |= (1 << 18) )
#define USART6_PCLK_EN()						( RCC->APB2ENR |= (1 << 5) )

/* Clock enable macros for SYSCFG peripheral*/
#define SYSCFG_PCLK_EN()						( RCC->APB2ENR |= (1 << 14) )


/* Clock disable macros for GPIOx peripherals */
#define GPIOA_PCLK_DI()							( RCC->AHB1ENR &= ~(1 << 0) )
#define GPIOB_PCLK_DI()							( RCC->AHB1ENR &= ~(1 << 1) )
#define GPIOC_PCLK_DI()							( RCC->AHB1ENR &= ~(1 << 2) )
#define GPIOD_PCLK_DI()							( RCC->AHB1ENR &= ~(1 << 3) )
#define GPIOE_PCLK_DI()							( RCC->AHB1ENR &= ~(1 << 4) )
#define GPIOF_PCLK_DI()							( RCC->AHB1ENR &= ~(1 << 5) )
#define GPIOG_PCLK_DI()							( RCC->AHB1ENR &= ~(1 << 6) )
#define GPIOH_PCLK_DI()							( RCC->AHB1ENR &= ~(1 << 7) )


/* Clock disable macros for I2Cx peripherals */
#define I2C1_PCLK_DI()							( RCC->APB1ENR &= ~(1 << 21) )
#define I2C2_PCLK_DI()							( RCC->APB1ENR &= ~(1 << 22) )
#define I2C3_PCLK_DI()							( RCC->APB1ENR &= ~(1 << 23) )


/* Clock disable macros for SPIx peripherals */
#define SPI1_PCLK_DI()							( RCC->APB2ENR &= ~(1 << 12) )
#define SPI2_PCLK_DI()							( RCC->APB1ENR &= ~(1 << 14) )
#define SPI3_PCLK_DI()							( RCC->APB1ENR &= ~(1 << 15) )
#define SPI4_PCLK_DI()							( RCC->APB2ENR &= ~(1 << 13) )
#define SPI5_PCLK_DI()							( RCC->APB2ENR &= ~(1 << 20) )


/* Clock disable macros for USARTx peripherals */
#define USART1_PCLK_DI()						( RCC->APB2ENR &= ~(1 << 4) )
#define USART2_PCLK_DI()						( RCC->APB1ENR &= ~(1 << 17) )
#define USART3_PCLK_DI()						( RCC->APB1ENR &= ~(1 << 18) )
#define USART6_PCLK_DI()						( RCC->APB2ENR &= ~(1 << 5) )

/* Clock disable macros for SYSCFG peripherals */
#define SYSCFG_PCLK_DI()						( RCC->APB2ENR &= ~(1 << 14) )


/* Macros to reset GPIOx peripherals */
#define GPIOA_REG_RESET()						do{ ( RCC->AHB1RSTR |= (1 << 0) ); ( RCC->AHB1RSTR &= ~(1 << 0) ); } while(0)
#define GPIOB_REG_RESET()						do{ ( RCC->AHB1RSTR |= (1 << 1) ); ( RCC->AHB1RSTR &= ~(1 << 1) ); } while(0)
#define GPIOC_REG_RESET()						do{ ( RCC->AHB1RSTR |= (1 << 2) ); ( RCC->AHB1RSTR &= ~(1 << 2) ); } while(0)
#define GPIOD_REG_RESET()						do{ ( RCC->AHB1RSTR |= (1 << 3) ); ( RCC->AHB1RSTR &= ~(1 << 3) ); } while(0)
#define GPIOE_REG_RESET()						do{ ( RCC->AHB1RSTR |= (1 << 4) ); ( RCC->AHB1RSTR &= ~(1 << 4) ); } while(0)
#define GPIOF_REG_RESET()						do{ ( RCC->AHB1RSTR |= (1 << 5) ); ( RCC->AHB1RSTR &= ~(1 << 5) ); } while(0)
#define GPIOG_REG_RESET()						do{ ( RCC->AHB1RSTR |= (1 << 6) ); ( RCC->AHB1RSTR &= ~(1 << 6) ); } while(0)
#define GPIOH_REG_RESET()						do{ ( RCC->AHB1RSTR |= (1 << 7) ); ( RCC->AHB1RSTR &= ~(1 << 7) ); } while(0)


/* Macros to reset SPI peripherals */
#define SPI1_REG_RESET()						do{ ( RCC->APB2RSTR |= (1 << 12) ); ( RCC->APB2RSTR &= ~(1 << 12) ); } while(0)
#define SPI2_REG_RESET()						do{ ( RCC->APB1RSTR |= (1 << 14) ); ( RCC->APB1RSTR &= ~(1 << 14) ); } while(0)
#define SPI3_REG_RESET()						do{ ( RCC->APB1RSTR |= (1 << 15) ); ( RCC->APB1RSTR &= ~(1 << 15) ); } while(0)
#define SPI4_REG_RESET()						do{ ( RCC->APB2RSTR |= (1 << 13) ); ( RCC->APB2RSTR &= ~(1 << 13) ); } while(0)
#define SPI5_REG_RESET()						do{ ( RCC->APB2RSTR |= (1 << 20) ); ( RCC->APB2RSTR &= ~(1 << 20) ); } while(0)

/* Macros to reset I2Cx peripherals */
#define I2C1_REG_RESET()               			do{ (RCC->APB1RSTR |= (1 << 21)); (RCC->APB1RSTR &= ~(1 << 21)); }while(0)
#define I2C2_REG_RESET()               			do{ (RCC->APB1RSTR |= (1 << 22)); (RCC->APB1RSTR &= ~(1 << 22)); }while(0)
#define I2C3_REG_RESET()               			do{ (RCC->APB1RSTR |= (1 << 23)); (RCC->APB1RSTR &= ~(1 << 23)); }while(0)


/* Macros to reset USARTx peripherals */

#define USART1_REG_RESET()             			do{ (RCC->APB2RSTR |= (1 << 4));  (RCC->APB2RSTR &= ~(1 << 4));  }while(0)
#define USART6_REG_RESET()             			do{ (RCC->APB2RSTR |= (1 << 5));  (RCC->APB2RSTR &= ~(1 << 5));  }while(0)

#define USART2_REG_RESET()             			do{ (RCC->APB1RSTR |= (1 << 17)); (RCC->APB1RSTR &= ~(1 << 17)); }while(0)
#define USART3_REG_RESET()             			do{ (RCC->APB1RSTR |= (1 << 18)); (RCC->APB1RSTR &= ~(1 << 18)); }while(0)

/* IRQ(Interrupt Request) Number */
#define IRQ_NO_EXTI0		    6
#define IRQ_NO_EXTI1		    7
#define IRQ_NO_EXTI2		    8
#define IRQ_NO_EXTI3		    9
#define IRQ_NO_EXTI4		    10
#define IRQ_NO_EXTI9_5		    23
#define IRQ_NO_EXTI15_10	    40
#define IRQ_NO_SPI1     	    35
#define IRQ_NO_SPI2     	    36
#define IRQ_NO_SPI3     	    51
#define IRQ_NO_SPI4     	    84
#define IRQ_NO_SPI5     	    85
#define IRQ_NO_I2C1_EVT     	31
#define IRQ_NO_I2C1_ERR     	32
#define IRQ_NO_I2C2_EVT         33
#define IRQ_NO_I2C2_ERR         34
#define IRQ_NO_I2C3_EVT         73
#define IRQ_NO_I2C3_ERR         74
#define IRQ_NO_USART1	        37
#define IRQ_NO_USART2	        38
#define IRQ_NO_USART3	        39
#define IRQ_NO_USART6	        71



/* Generic macros for enable/disable and set/reset states */
#define HIGH                1
#define LOW                 0
#define TRUE				1
#define FALSE				0
#define ENABLE 				1
#define DISABLE 			0
#define SET					ENABLE
#define RESET				DISABLE
#define GPIO_PIN_SET		SET
#define GPIO_PIN_RESET		RESET
#define FLAG_SET			SET
#define FLAG_RESET			RESET
#define FLAG_BUSY			SET
#define BYTE				1


#include "stm32f412xx_gpio.h"
#include "stm32f412xx_spi.h"
#include "stm32f412xx_i2c.h"
#include "stm32f412xx_usart.h"
#include "stm32f412xx_rcc.h"




#endif /* INC_STM32F412XX_H_ */
