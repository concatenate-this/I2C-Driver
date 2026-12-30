/**
 ******************************************************************************
 * @file           : main.c
 * @author         : shreya@shreya
 * @brief          : Main program body
 ******************************************************************************
 * @README:
 *
 ******************************************************************************
 */

#include <stdint.h>
#include "i2c.h"
#include "ssd1306.h"

int main(void){
	i2c1_init();

	//heart <3
	ssd1306_init();
	ssd1306_clear();

	ssd1306_drawSemicircle(49, 25, 15, -1);
	ssd1306_drawSemicircle(79, 25, 15, -1);

	ssd1306_drawLine(34, 25, 64, 55);
	ssd1306_drawLine(94, 25, 64, 55);

	ssd1306_update();

	for(;;);
}
