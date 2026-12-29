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
// checkerboard
//i2c1_start();
//	int r = i2c1_writeAdd(0x3C);
//
//	if (r==0){
//		const uint8_t commands[] = {0xAE, //display off
//				0x8D, 0X14,//charge pump
//				0X20, 0X00,//hzontal adresses
//				0X21, 0, 127,//columns
//				0X22, 0, 7, //rows/pages
//				0XA4,//display ram contents
//				0XA6, //normal display
//				0XAF/*display on*/};
//		for (unsigned int i = 0; i<sizeof(commands);i++){
//			i2c1_writeData(0x80);
//			i2c1_writeData(commands[i]);
//		}
//		i2c1_writeData(0x40);
//		for (int page = 0; page<8; page++){
//			for (int col = 0; col < 128; col++){
//				uint8_t data = ((col/8  + page)%2 == 0)? 0xFF :0X00;
//
//				i2c1_writeData(data);
//			}
//		}
//		i2c1_stop();
//	}

//	ssd1306_init();
//	ssd1306_clear();
//	ssd1306_drawLine(10,10,110,60);
//	ssd1306_drawLine(10,10,20,20);
//	ssd1306_drawLine(110,50,10,10);
//	ssd1306_drawLine(10,60,110,10);
//	ssd1306_drawLine(64,0,64,63);
//	ssd1306_drawLine(0,32,127,32);
	ssd1306_drawLine(50,50,50,50);

	ssd1306_update();
	for(;;);
}
