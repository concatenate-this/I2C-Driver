/*
 * ssd1306.h
 *
 *  Created on: 20 Sept 2026
 *      Author: shreya
 */

#ifndef SSD1306_H_
#define SSD1306_H_
#include "i2c.h"

#define SSD1306_ADDR 0X3C //0X3C<<1
#define SSD1306_CMD 0x00 //control byte for cmd
#define SSD1306_DATA 0x40 //control byte for data

void send_cmd(uint8_t cmd);
void ssd1306_init(void);
void ssd1306_drawPixel(uint8_t x, uint8_t y);
int ssd1306_update(void);
void ssd1306_clear(void);
void ssd1306_clearPixel(uint8_t x, uint8_t y);
void ssd1306_drawLine(int x0, int y0, int x1, int y1);
void ssd1306_drawRectangle(int x, int y, int width, int height);
void ssd1306_drawCircle(int xc, int yc, int r);
void ssd1306_drawSemicircle(int xc, int yc, int r, int direction);
#endif /* SSD1306_H_ */
