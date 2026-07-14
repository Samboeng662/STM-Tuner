/*
 * lcd.c
 *
 *  Created on: May 25, 2026
 *      Author: tmsse
 */
#include "lcd.h"
#include <stdint.h>
#include "main.h"

void send_bytes(uint8_t data){

	//Write the data bytes
	//If the corresponding bit is one, set that data pin to high
	//Else it is low
	HAL_GPIO_WritePin(D0_GPIO_Port, D0_Pin, (data & (1<<0)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
	HAL_GPIO_WritePin(D1_GPIO_Port, D1_Pin, (data & (1<<1)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
	HAL_GPIO_WritePin(D2_GPIO_Port, D2_Pin, (data & (1<<2)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
	HAL_GPIO_WritePin(D3_GPIO_Port, D3_Pin, (data & (1<<3)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
	HAL_GPIO_WritePin(D4_GPIO_Port, D4_Pin, (data & (1<<4)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
	HAL_GPIO_WritePin(D5_GPIO_Port, D5_Pin, (data & (1<<5)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
	HAL_GPIO_WritePin(D6_GPIO_Port, D6_Pin, (data & (1<<6)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
	HAL_GPIO_WritePin(D7_GPIO_Port, D7_Pin, (data & (1<<7)) ? GPIO_PIN_SET : GPIO_PIN_RESET);

	//latch data
	LCD_E(1);
	HAL_Delay(1);
	LCD_E(0);
	HAL_Delay(1);
}

void lcd_init(){

	//Delay 20ms on startup
	HAL_Delay(20);

	//Set RS and RW for initialization
	LCD_RS(0);
	LCD_RW(0);

	//First Reset
	send_bytes(0b00110000);
	HAL_Delay(5);

	//Second Reset
	send_bytes(0b00110000);
	HAL_Delay(5);

	//Third Reset
	send_bytes(0b00110000);
	HAL_Delay(5);

	//Eight bit interface. Two Lines and Big font
	send_bytes(0b00111100);
	HAL_Delay(5);

	//Display Off
	send_bytes(0b00001000);
	HAL_Delay(5);

	//Display Clear
	send_bytes(0b00000001);
	HAL_Delay(5);

	//To the right and move cursor
	send_bytes(0b00010100);
	HAL_Delay(5);

	//Finally, turn lcd on
	send_bytes(0b00001111);
	HAL_Delay(5);
}
