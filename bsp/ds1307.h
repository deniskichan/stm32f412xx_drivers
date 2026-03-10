/*
 * ds1307.h
 *
 * DS1307 RTC board support package API.
 */

#ifndef DS1307_H_
#define DS1307_H_

#include "stm32f412xx.h"


/* Application configurable items */
#define DS1307_I2C                      I2C2
#define DS1307_I2C_GPIO_PORT            GPIOF
#define DS1307_I2C_GPIO_ALT_FN_MODE     4
#define DS1307_I2C_SDA_PIN              GPIO_PIN_0
#define DS1307_I2C_SCL_PIN              GPIO_PIN_1
#define DS1307_I2C_SPEED                I2C_SCL_SPEED_SM
#define DS1307_I2C_PUPD                 GPIO_PIN_PU

/* Register addresses */
#define DS1307_ADDR_SEC          0x00
#define DS1307_ADDR_MIN          0x01
#define DS1307_ADDR_HRS          0x02
#define DS1307_ADDR_DAY          0x03
#define DS1307_ADDR_DATE         0x04
#define DS1307_ADDR_MONTH        0x05
#define DS1307_ADDR_YEAR         0x06

#define TIME_FORMAT_12HRS_AM     0
#define TIME_FORMAT_12HRS_PM     1
#define TIME_FORMAT_24HRS        2

#define DS1307_I2C_ADDRESS       0x68

#define MONDAY                   1
#define TUESDAY                  2
#define WEDNESDAY                3
#define THURSDAY                 4
#define FRIDAY                   5
#define SATURDAY                 6
#define SUNDAY                   7

/* RTC date container used by DS1307 APIs. */
typedef struct
{
    uint8_t date;
    uint8_t month;
    uint8_t year;
    uint8_t day;
}RTC_date_t;

/* RTC time container used by DS1307 APIs. */
typedef struct
{
    uint8_t seconds;
    uint8_t minutes;
    uint8_t hours;
    uint8_t time_format;
}RTC_time_t;


/* Initializes DS1307 interface and starts RTC oscillator. Returns 0 on success. */
uint8_t ds1307_init(void);

/* Writes current time values to DS1307 registers. */
void ds1307_set_current_time(RTC_time_t *);

/* Reads current time values from DS1307 registers. */
void ds1307_get_current_time(RTC_time_t *);

/* Writes current date values to DS1307 registers. */
void ds1307_set_current_date(RTC_date_t *);

/* Reads current date values from DS1307 registers. */
void ds1307_get_current_date(RTC_date_t *);


#endif /* DS1307_H_ */
