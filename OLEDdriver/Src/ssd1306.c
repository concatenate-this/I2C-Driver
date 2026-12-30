/*
 * ssd1306.c
 *
 *  Created on: 20 Sept 2026
 *      Author: shreya
 *      void i2c1_init(void);
void i2c1_start(void);
void i2c1_stop(void);
void i2c1_writeAdd(uint8_t add);
void i2c1_writeData(uint8_t data);
 *
 */
#include "ssd1306.h"
#include "i2c.h"
#include <stdlib.h>

#define OLED_WIDTH 128
#define OLED_HEIGHT 64

static uint8_t framebuffer[1024]={0};

void send_cmd(uint8_t cmd){
	i2c1_start();
	i2c1_writeAdd(SSD1306_ADDR);
	i2c1_writeData(SSD1306_CMD);
	i2c1_writeData(cmd);
	i2c1_stop();
}


void ssd1306_init(void){
    static const uint8_t seq[] = {
    		0xAE,             // display OFF
			0xD5, 0x80,       // clock divide ratio / oscillator frequency
			0xA8, 0x3F,       // multiplex ratio = 64-1
			0xD3, 0x00,       // display offset = 0
			0x40,             // start line = 0
			0x8D, 0x14,       // charge pump ENABLE (skip this and the screen stays dead)
			0x20, 0x00,       // horizontal addressing mode
			0xA1,             // segment re-map (column 127 -> SEG0)
			0xC8,             // COM scan direction re-mapped
			0xDA, 0x12,       // COM pins hardware config (128x64)
			0x81, 0xCF,       // contrast
			0xD9, 0xF1,       // pre-charge period
			0xDB, 0x40,       // VCOMH de-select level
			0xA4,             // output follows GDDRAM
			0xA6,             // normal (not inverted) display
			0x2E,             // scrolling off
			0xAF              // display ON
    };
    i2c1_start();
    if(i2c1_writeAdd(SSD1306_ADDR) !=0) return;
    i2c1_writeData(SSD1306_CMD);
    for (uint32_t i = 0; i<sizeof(seq);i++){
    	i2c1_writeData(seq[i]);
    }
    //i2c1_writeData(0xAE);
    i2c1_stop();
}

void ssd1306_drawPixel(uint8_t x, uint8_t y){
	//check coordinate boundary
	if (x>=OLED_WIDTH || y>= OLED_HEIGHT)		return;
	//byte index  = (y/8) *128 + x
	uint16_t byteIndex = (y/8) *128 +x;
	//bit posn  = y%8
	uint8_t bitPosn = y%8;
	//set da bits BITWISE OR ALWAYS BITWISE OPS NEVER MANUAL SHIT
	framebuffer[byteIndex] |= (1U<<bitPosn);
}

int ssd1306_update(void){
	const uint8_t commands[]={
			0x21,0,127,  //columns
			0x22,0,7  //rows
	};
	i2c1_start();
	int status = i2c1_writeAdd(SSD1306_ADDR);
	if (status!= 0) return status;
	for (uint32_t i = 0; i<sizeof(commands);i++){
		i2c1_writeData(0x80);
		i2c1_writeData(commands[i]);
	}
	i2c1_writeData(SSD1306_DATA);
	for(uint32_t i=0; i<sizeof(framebuffer);i++){
		i2c1_writeData(framebuffer[i]);
	}
	i2c1_stop();
	return 0;
}

void ssd1306_clear(void){
	for (int i = 0; i<sizeof(framebuffer);i++){
		framebuffer[i]=0;
	}
}
void ssd1306_clearPixel(uint8_t x, uint8_t y){
	if (x>OLED_WIDTH || y>OLED_HEIGHT) return;
	uint16_t byteIndex = (y/8)*OLED_WIDTH+x;
	uint8_t bitPosn = y%8;
	framebuffer[byteIndex] &= ~(1U <<bitPosn);
}

void ssd1306_drawLine(int x0, int y0, int x1, int y1) {
    int16_t dx = abs(x1 - x0);
    int16_t dy = abs(y1 - y0);
    int16_t error = 0;

    int16_t sx = (x1 >= x0) ? 1 : -1;
    int16_t sy = (y1 >= y0) ? 1 : -1;

    int16_t x = x0;
    int16_t y = y0;

    if (dx >= dy) {
        for (int i = 0; i <= dx; i++) {
            ssd1306_drawPixel(x, y);

            x += sx;
            error += dy;

            if (2 * error >= dx) {
                y += sy;
                error -= dx;
            }
        }
    } else {
        for (int i = 0; i <= dy; i++) {
            ssd1306_drawPixel(x, y);

            y += sy;
            error += dx;

            if (2 * error >= dy) {
                x += sx;
                error -= dy;
            }
        }
    }
}


void ssd1306_drawRectangle(int x, int y, int width, int height){
	//(x,y) to (x+w-1 ,y)
	//(x,y) to (x,y+h-1)
	//(x+w-1 ,y) to (x+w-1 ,y+h-1)
	//(x,y+h-1) to (x+w-1 ,y+h-1)
	if (width <= 0 || height <= 0) return;

	ssd1306_drawLine(x,y,x+width-1,y);
	ssd1306_drawLine(x,y,x,y+height-1);
	ssd1306_drawLine(x+width-1,y,x+width-1,y+height-1);
	ssd1306_drawLine(x,y+height-1,x+width-1,y+height-1);
}

void ssd1306_drawCircle(int xc, int yc, int r){
	//exploit 8 symmetric points
	if (r<0) return;
	int x = 0;
	int y = r;
	int error = 1 - r;
	while (x <= y) {
		ssd1306_drawPixel(xc + x, yc + y);
		ssd1306_drawPixel(xc - x, yc + y);
		ssd1306_drawPixel(xc + x, yc - y);
		ssd1306_drawPixel(xc - x, yc - y);
		ssd1306_drawPixel(xc + y, yc + x);
		ssd1306_drawPixel(xc - y, yc + x);
		ssd1306_drawPixel(xc + y, yc - x);
		ssd1306_drawPixel(xc - y, yc - x);
	    x++;

	    if (error < 0) {
	        error += 2 * x + 1;
	    } else {
	        y--;
	        error += 2 * (x - y) + 1;
	    }
	}
}

void ssd1306_drawSemicircle(int xc, int yc, int r, int direction){
	if (r < 0 || (direction != -1 && direction != 1))  return;
	int x = 0;
	int y = r;
	int error = 1 - r;
	while (x <= y) {
		ssd1306_drawPixel(xc + x, yc + direction * y);
		ssd1306_drawPixel(xc - x, yc + direction * y);
		ssd1306_drawPixel(xc + y, yc + direction * x);
		ssd1306_drawPixel(xc - y, yc + direction * x);
		x++;

	    if (error < 0) {
	        error += 2 * x + 1;
	    } else {
	        y--;
	        error += 2 * (x - y) + 1;
	    }
	}
}


