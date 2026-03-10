#include <stdio.h>
#include "ds1307.h"
#include "lcd.h"

#define SYSTICK_TIM_CLK 16000000UL

RTC_time_t current_time;
RTC_date_t current_date;

static void mdelay(uint32_t cnt)
{
    for (uint32_t i = 0; i < (cnt * 1000); i++);
}

void init_systick_timer(uint32_t tick_hz)
{
    uint32_t *pSRVR = (uint32_t*)0xE000E014;
    uint32_t *pSCSR = (uint32_t*)0xE000E010;

    /* calculation of reload value */
    uint32_t count_value = (SYSTICK_TIM_CLK / tick_hz) - 1;

    *pSRVR &= ~(0x00FFFFFFFF);

    *pSRVR |= count_value;

    *pSCSR |= ( 1 << 1);
    *pSCSR |= ( 1 << 2);

    *pSCSR |= ( 1 << 0);

}

static void number_to_string(uint8_t num, char* buf)
{
    buf[0] = (num / 10) + 48;
    buf[1] = (num % 10) + 48;
}

static char* time_to_string(RTC_time_t *rtc_time)
{
    static char buf[9];
    buf[2]= ':';
    buf[5]= ':';

    number_to_string(rtc_time->hours, buf);
    number_to_string(rtc_time->minutes, &buf[3]);
    number_to_string(rtc_time->seconds, &buf[6]);

    buf[8] = '\0';
    return buf;
}

static char* date_to_string(RTC_date_t *rtc_date)
{
    static char buf[9];
    buf[2]= '/';
    buf[5]= '/';

    number_to_string(rtc_date->date, buf);
    number_to_string(rtc_date->month, &buf[3]);
    number_to_string(rtc_date->year, &buf[6]);

    buf[8] = '\0';
    return buf;
}

static char* get_day_of_week(uint8_t day)
{
    char* days[] = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};
    return days[day - 1];
}

void update_and_print_datetime(RTC_date_t *current_date, RTC_time_t *current_time) {
    ds1307_get_current_date(current_date);
    ds1307_get_current_time(current_time);
    char *am_pm = "";
    if (current_time->time_format != TIME_FORMAT_24HRS) {
        am_pm = (current_time->time_format) ? "PM" : "AM";
    }

    lcd_set_cursor(1, 1);
    lcd_print_string(time_to_string(current_time));
    lcd_print_char(' ');
    lcd_print_string(am_pm);

    lcd_set_cursor(2, 1);
    lcd_print_string(date_to_string(current_date));
    lcd_print_char(' ');
    lcd_print_char('<');
    lcd_print_string(get_day_of_week(current_date->day));
    lcd_print_char('>');

}

int main(void)
{

    printf("RTC test\n");

    lcd_init();

    lcd_print_string("RTC test...");

    mdelay(1000);

    if (ds1307_init()) {
        printf("RTC init has failed\n");
        while(1);
    }

    init_systick_timer(1);

    current_date.day = SATURDAY;
    current_date.date = 6;
    current_date.month = 12;
    current_date.year = 25;

    current_time.hours = 3;
    current_time.minutes = 55;
    current_time.seconds = 10;
    current_time.time_format = TIME_FORMAT_12HRS_PM;

    ds1307_set_current_date(&current_date);
    ds1307_set_current_time(&current_time);

    update_and_print_datetime(&current_date, &current_time);
    while (1);


    return 0;
}

void SysTick_Handler(void)
{
     update_and_print_datetime(&current_date, &current_time);
}



