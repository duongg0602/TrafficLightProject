/*
 * led_display.c
 *
 *  Created on: 29 thg 10, 2025
 *      Author: ASUS_PC
 */
#include "global.h"
#include "led_display.h"
#include "timer.h"
#include "stdio.h"

uint16_t buffer_1[17];
uint16_t buffer_2[17];
uint16_t buffY[17];
uint16_t buffR[17];
uint16_t buffG[17];

int status1 = 1;
int status2 = 2;
int a = 0;
int b = 0;

void init_counter(){

	counter_1 = red_time;
	counter_2 = green_time;

	status1 = RED;
	status2 = GREEN;
}

void normalMode(){
	switch(status1){
	case RED:
		counter_1--;
		HAL_GPIO_WritePin(R1_GPIO_Port, R1_Pin, SET);
		HAL_GPIO_WritePin(Y1_GPIO_Port, Y1_Pin, RESET);
		HAL_GPIO_WritePin(G1_GPIO_Port, G1_Pin, RESET);
		if(counter_1 <= 0){
			counter_1 = green_time;
			status1 = GREEN;
		}
		break;
	case GREEN:
		counter_1--;
		HAL_GPIO_WritePin(G1_GPIO_Port, G1_Pin, SET);
		HAL_GPIO_WritePin(Y1_GPIO_Port, Y1_Pin, RESET);
		HAL_GPIO_WritePin(R1_GPIO_Port, R1_Pin, RESET);
		if(counter_1 <= 0){
			counter_1 = amber_time;
			status1 = AMBER;
		}
		break;
	case AMBER:
		counter_1--;
		HAL_GPIO_WritePin(Y1_GPIO_Port, Y1_Pin, SET);
		HAL_GPIO_WritePin(R1_GPIO_Port, R1_Pin, RESET);
		HAL_GPIO_WritePin(G1_GPIO_Port, G1_Pin, RESET);
		if(counter_1 <= 0){
			counter_1 = red_time;
			status1 = RED;
		}

		break;
	default:
		break;
	}

	switch(status2){
	case RED:
		counter_2--;
		HAL_GPIO_WritePin(R2_GPIO_Port, R2_Pin, SET);
		HAL_GPIO_WritePin(G2_GPIO_Port, G2_Pin, RESET);
		HAL_GPIO_WritePin(Y2_GPIO_Port, Y2_Pin, RESET);
		if(counter_2 <= 0){
			counter_2 = green_time;
			status2 = GREEN;
		}

		break;
	case GREEN:
		counter_2--;
		HAL_GPIO_WritePin(G2_GPIO_Port, G2_Pin, SET);
		HAL_GPIO_WritePin(R2_GPIO_Port, R2_Pin, RESET);
		HAL_GPIO_WritePin(Y2_GPIO_Port, Y2_Pin, RESET);
		if(counter_2 <= 0){
			counter_2 = amber_time;
			status2 = AMBER;
		}

		break;
	case AMBER:
		counter_2--;
		HAL_GPIO_WritePin(G2_GPIO_Port, G2_Pin, RESET);
		HAL_GPIO_WritePin(R2_GPIO_Port, R2_Pin, RESET);
		HAL_GPIO_WritePin(Y2_GPIO_Port, Y2_Pin, SET);
		if(counter_2 <= 0){
			counter_2 = red_time;
			status2 = RED;
		}

		break;
	default:
		break;
	}
}

void LedDisplay(){
	switch(mode){
			case 1:
				if(flagForB1 == 0){
					normalMode();
					LCDforNM(counter_1, counter_2);
				}
				break;
			case 2:
				HAL_GPIO_WritePin(G1_GPIO_Port, G1_Pin, RESET);
				HAL_GPIO_WritePin(G2_GPIO_Port, G2_Pin, RESET);
				HAL_GPIO_WritePin(Y1_GPIO_Port, Y1_Pin, RESET);
				HAL_GPIO_WritePin(Y2_GPIO_Port, Y2_Pin, RESET);
				HAL_GPIO_TogglePin(R1_GPIO_Port, R1_Pin);
				HAL_GPIO_TogglePin(R2_GPIO_Port, R2_Pin);
				b = dur;
				LCDforRed(b);
				break;
			case 3:
				HAL_GPIO_WritePin(G1_GPIO_Port, G1_Pin, RESET);
				HAL_GPIO_WritePin(G2_GPIO_Port, G2_Pin, RESET);
				HAL_GPIO_WritePin(R1_GPIO_Port, R1_Pin, RESET);
				HAL_GPIO_WritePin(R2_GPIO_Port, R2_Pin, RESET);
				HAL_GPIO_TogglePin(Y1_GPIO_Port, Y1_Pin);
				HAL_GPIO_TogglePin(Y2_GPIO_Port, Y2_Pin);
				b = dur;
				LCDforYellow(b);
				break;
			case 4:
				HAL_GPIO_WritePin(R1_GPIO_Port, R1_Pin, RESET);
				HAL_GPIO_WritePin(R2_GPIO_Port, R2_Pin, RESET);
				HAL_GPIO_WritePin(Y1_GPIO_Port, Y1_Pin, RESET);
				HAL_GPIO_WritePin(Y2_GPIO_Port, Y2_Pin, RESET);
				HAL_GPIO_TogglePin(G1_GPIO_Port, G1_Pin);
				HAL_GPIO_TogglePin(G2_GPIO_Port, G2_Pin);
				b = dur;
				LCDforGreen(b);
				break;
		}
}


void LCDforNM(int a, int b){
	lcd_goto_XY(1, 0);
	lcd_send_string("MODE: AUTO     ");
	lcd_goto_XY(0, 0);
	sprintf(buffer_1, "T1: %02d ", a);
	lcd_send_string(buffer_1);
	lcd_goto_XY(0, 7);
	sprintf(buffer_2, "T2: %02d ", b);
	lcd_send_string(buffer_2);
}

void LCDforYellow(int a){
	lcd_goto_XY(1, 0);
	lcd_send_string("TUNE: YELLOW LED");
	lcd_goto_XY(0, 0);
	sprintf(buffY, "Duration: %02d ", a);
	lcd_send_string(buffY);
}

void LCDforGreen(int a){
	lcd_goto_XY(1, 0);
	lcd_send_string("TUNE: GREEN LED ");
	lcd_goto_XY(0, 0);
	sprintf(buffG, "Duration: %02d ", a);
	lcd_send_string(buffG);
}

void LCDforRed(int a){
	lcd_goto_XY(1, 0);
	lcd_send_string("TUNE: RED LED ");
	lcd_goto_XY(0, 0);
	sprintf(buffR, "Duration: %02d ", a);
	lcd_send_string(buffR);
}
