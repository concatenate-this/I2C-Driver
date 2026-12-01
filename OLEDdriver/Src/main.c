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
	if (r==0) i2c1_stop();

	for(;;);
}
