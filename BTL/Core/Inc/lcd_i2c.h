/*
 * lcd_i2c.h
 *
 *  Created on: Dec 10, 2025
 *      Author: ASUS_PC
 */

#ifndef INC_LCD_I2C_H_
#define INC_LCD_I2C_H_

#include "stm32f1xx_hal.h"
#include "global.h"

void lcd_init(void);

void lcd_send_cmd (char cmd);

void lcd_send_data (char data);

void lcd_send_string (char *str);

void clear_display_display (void);

void lcd_goto_XY (int row, int col);

#endif /* INC_LCD_I2C_H_ */
