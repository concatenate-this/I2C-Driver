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

#if !defined(__SOFT_FP__) && defined(__ARM_FP)
  #warning "FPU is not initialised, but the project is compiling for an FPU. Please initialise the FPU before use."
#endif

volatile int r=99;
int main(void){
	i2c1_init();
	i2c1_start();
	int r = i2c1_writeAdd(0x3C);

	if (r==0){
		i2c1_writeData(0x00); //command control byte
		i2c1_writeData(0x8D); //charge pump
		i2c1_writeData(0x14); //enable all internal
		i2c1_writeData(0xA5); //all pixels on
		i2c1_writeData(0xAF); //display on
		i2c1_stop();
	}

	for(;;);
}
