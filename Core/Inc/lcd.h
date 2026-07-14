/*
 * lcd.h
 *
 *  Created on: May 25, 2026
 *      Author: tmsse
 */

#include <stdint.h>

#define LCD_RS(x) HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, (x))
#define LCD_RW(x) HAL_GPIO_WritePin(LCD_RW_GPIO_Port, LCD_RW_Pin, (x))
#define LCD_E(x)  HAL_GPIO_WritePin(LCD_E_GPIO_Port,  LCD_E_Pin,  (x))

void send_bytes(uint8_t data);

void lcd_init();
