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

#define OLED_WIDTH 128
#define OLED_HEIGHT 64

static uint8_t framebuffer[1024]={0};

void send_cmd(uint8_t cmd){
	i2c1_start();
	i2c1_writeAdd(SSD1306_ADDR);
	i2c1_writeData(SSD1306_DATA);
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
    i2c1_writeData(0xAE);
    i2c1_stop();


}
