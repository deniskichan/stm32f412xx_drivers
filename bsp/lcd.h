/*
 * lcd.h
 *
 * 16x2 HD44780-compatible LCD board support package API (4-bit mode).
 */

#ifndef LCD_H_
#define LCD_H_

#include "stm32f412xx.h"

/* Application configurable items */

#define LCD_GPIO_PORT   GPIOD
#define LCD_GPIO_RS     GPIO_PIN_0
#define LCD_GPIO_RW     GPIO_PIN_1
#define LCD_GPIO_EN     GPIO_PIN_2
#define LCD_GPIO_D4     GPIO_PIN_3
#define LCD_GPIO_D5     GPIO_PIN_4
#define LCD_GPIO_D6     GPIO_PIN_5
#define LCD_GPIO_D7     GPIO_PIN_6

/* LCD commands */
#define LCD_CMD_4DL_2N_5K8F         0x28
#define LCD_CMD_DON_CURON           0x0E
#define LCD_CMD_DON_CUROFF          0x0C
#define LCD_CMD_INCADD              0x06
#define LCD_CMD_DIS_CLEAR           0x01
#define LCD_CMD_DIS_RETURN_HOME     0x02

/* Initializes LCD GPIO and controller in 4-bit mode. */
void lcd_init(void);

/* Sends a raw command byte to LCD controller. */
void lcd_send_command(uint8_t cmd);

/* Prints a single character at current cursor position. */
void lcd_print_char(uint8_t data);

/* Prints a zero-terminated string at current cursor position. */
void lcd_print_string(char *message);

/* Clears display and moves cursor to home position. */
void lcd_display_clear(void);

/* Returns cursor to home position. */
void lcd_display_return_home(void);

/* Sets cursor position (row: 1..2, column: 1..16). */
void lcd_set_cursor(uint8_t row, uint8_t column);

#endif /* LCD_H_ */
