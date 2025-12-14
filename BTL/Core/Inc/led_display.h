/*
 * led_display.h
 *
 *  Created on: 29 thg 10, 2025
 *      Author: ASUS_PC
 */

#ifndef INC_LED_DISPLAY_H_
#define INC_LED_DISPLAY_H_
#include "global.h"

void normalMode();
void init_counter();
void updateBufferStatus();
void LCDforNM();
void LedDisplay();
void LCDforYellow();
void LCDforGreen();
void LCDforRed();

#endif /* INC_LED_DISPLAY_H_ */
