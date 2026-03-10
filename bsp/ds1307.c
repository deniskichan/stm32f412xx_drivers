/*
 * ds1307.c
 *
 * DS1307 RTC board support package implementation.
 */

#include "ds1307.h"
#include <string.h>


static void ds1307_i2c_pin_config(void);
static void ds1307_i2c_config(void);
static void ds1307_write(uint8_t value, uint8_t reg_addr);
static uint8_t ds1307_read(uint8_t reg_addr);
static uint8_t binary_to_bcd(uint8_t value);
static uint8_t bcd_to_binary(uint8_t value);

I2C_Handle_t ds1307_i2c_handle;


uint8_t ds1307_init(void)
{
    ds1307_i2c_pin_config();
    ds1307_i2c_config();
    I2C_PeripheralControl(DS1307_I2C, ENABLE);

    /* Clear CH bit to start oscillator (bit 7 of seconds register). */
    ds1307_write(0, DS1307_ADDR_SEC);

    uint8_t clock_state = ds1307_read(DS1307_ADDR_SEC);

    return (clock_state >> 7) & 0x1;
}

void ds1307_set_current_time(RTC_time_t *rtc_time)
{
    uint8_t secs, mins, hrs;
    secs = binary_to_bcd(rtc_time->seconds);
    secs &= ~(1 << 7);
    ds1307_write(secs, DS1307_ADDR_SEC);

    mins = binary_to_bcd(rtc_time->minutes);
    ds1307_write(mins, DS1307_ADDR_MIN);

    hrs = binary_to_bcd(rtc_time->hours);
    /* Hour register uses mode bits for 12/24h and AM/PM. */
    if (rtc_time->time_format == TIME_FORMAT_24HRS) {
        hrs &= ~(1 << 6);
    } else {
        hrs |= (1 << 6);
        hrs = (rtc_time->time_format == TIME_FORMAT_12HRS_PM) ? hrs | (1 << 5) : hrs & ~(1 << 5);
    }
    ds1307_write(hrs, DS1307_ADDR_HRS);

}

void ds1307_get_current_time(RTC_time_t *rtc_time)
{
    uint8_t secs, hrs;
    secs = ds1307_read(DS1307_ADDR_SEC);
    secs &= ~(1 << 7);

    rtc_time->seconds = bcd_to_binary(secs);
    rtc_time->minutes = bcd_to_binary(ds1307_read(DS1307_ADDR_MIN));

    hrs = ds1307_read(DS1307_ADDR_HRS);
    /* Decode hour mode bits before BCD conversion. */
    if (hrs & (1 << 6)) {
        rtc_time->time_format = (hrs >> 5) & 0x1;
        hrs &= ~(0x3 << 5);
    } else {
        rtc_time->time_format = TIME_FORMAT_24HRS;
    }
    rtc_time->hours = bcd_to_binary(hrs);

}

void ds1307_get_current_date(RTC_date_t *rtc_date)
{
    rtc_date->day = bcd_to_binary(ds1307_read(DS1307_ADDR_DAY));
    rtc_date->date = bcd_to_binary(ds1307_read(DS1307_ADDR_DATE));
    rtc_date->month = bcd_to_binary(ds1307_read(DS1307_ADDR_MONTH));
    rtc_date->year = bcd_to_binary(ds1307_read(DS1307_ADDR_YEAR));
}

void ds1307_set_current_date(RTC_date_t *rtc_date)
{
    ds1307_write(binary_to_bcd(rtc_date->date), DS1307_ADDR_DATE);

    ds1307_write(binary_to_bcd(rtc_date->month), DS1307_ADDR_MONTH);

    ds1307_write(binary_to_bcd(rtc_date->year), DS1307_ADDR_YEAR);

    ds1307_write(binary_to_bcd(rtc_date->day), DS1307_ADDR_DAY);
}


static void ds1307_i2c_pin_config(void)
{
    GPIO_Handle_t i2c_sda, i2c_scl;

    memset(&i2c_sda, 0, sizeof(i2c_sda));
    memset(&i2c_scl, 0, sizeof(i2c_scl));

    i2c_sda.pGPIOx = DS1307_I2C_GPIO_PORT;
    i2c_sda.GPIO_PinConfig.GPIO_PinAltFunMode = DS1307_I2C_GPIO_ALT_FN_MODE;
    i2c_sda.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALT_FN;
    i2c_sda.GPIO_PinConfig.GPIO_PinNumber = DS1307_I2C_SDA_PIN;
    i2c_sda.GPIO_PinConfig.GPIO_PinOPtype = GPIO_OP_TYPE_OD;
    i2c_sda.GPIO_PinConfig.GPIO_PinPuPdControl = DS1307_I2C_PUPD;
    i2c_sda.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

    GPIO_Init(&i2c_sda);

    i2c_scl.pGPIOx = DS1307_I2C_GPIO_PORT;
    i2c_scl.GPIO_PinConfig.GPIO_PinAltFunMode = DS1307_I2C_GPIO_ALT_FN_MODE;
    i2c_scl.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALT_FN;
    i2c_scl.GPIO_PinConfig.GPIO_PinNumber = DS1307_I2C_SCL_PIN;
    i2c_scl.GPIO_PinConfig.GPIO_PinOPtype = GPIO_OP_TYPE_OD;
    i2c_scl.GPIO_PinConfig.GPIO_PinPuPdControl = DS1307_I2C_PUPD;
    i2c_scl.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_FAST;

    GPIO_Init(&i2c_scl);
}

static void ds1307_i2c_config(void)
{
    ds1307_i2c_handle.pI2Cx = DS1307_I2C;
    ds1307_i2c_handle.I2C_Config.I2C_AckControl = I2C_ACK_ENABLE;
    ds1307_i2c_handle.I2C_Config.I2C_SCLSpeed = DS1307_I2C_SPEED;

    I2C_Init(&ds1307_i2c_handle);
}

static void ds1307_write(uint8_t value, uint8_t reg_addr)
{
    uint8_t tx[2];
    tx[0] = reg_addr;
    tx[1] = value;
    I2C_MasterSendData(&ds1307_i2c_handle, tx, 2, DS1307_I2C_ADDRESS, I2C_SR_DISABLE);
}

static uint8_t ds1307_read(uint8_t reg_addr)
{
    uint8_t data;
    /* Repeated start keeps bus ownership between register select and read. */
    I2C_MasterSendData(&ds1307_i2c_handle, &reg_addr, BYTE, DS1307_I2C_ADDRESS, I2C_SR_ENABLE);
    I2C_MasterReceiveData(&ds1307_i2c_handle, &data, BYTE, DS1307_I2C_ADDRESS, I2C_SR_DISABLE);

    return data;
}

static uint8_t binary_to_bcd(uint8_t value)
{
    return ((value / 10) << 4) | (value % 10);
}

static uint8_t bcd_to_binary(uint8_t value)
{
    return ((value >> 4) * 10) + (value & 0xF);
}
