/*
 * i2c.c
 *
 *  Created on: 20 Sept 2026
 *      Author: shreya
 */
#include "i2c.h"
#define I2C_TIMEOUT 100000U
void i2c1_init(void){
	//clocks enable
	RCC->AHB1ENR |= (1<<1); //port B clock
	RCC ->APB1ENR |= (1<<21); //i2c1 clock
	I2C1 ->CR1 &= ~(1<<0); //peripheral disable


	/*PB6 is wired to I2C1-SCL at AF4. PB7 to I2C1-SDA
	 * pins are mux-ed together and the way you configure them decides how they
	 * function.
	 * I2C has a dedicated hardware controller on our boards.
	 *
	 * next up we configure PB6 as SCL and PB7 as SDA
	 */
	GPIOB -> MODER &= ~((3<<12)|(3<<14)); //clear the 6th and 7th pin. 3 because 110 gets ls-ed
	GPIOB -> MODER |=((2<<12)|(2<<14)); //set. 2 because AF mode corresponds to 10 i.e. 2

	//i2c is open drain configuration
	GPIOB->OTYPER |= ((1<<6) | (1<<7));

	//i2c also needs pull up registers
	GPIOB ->PUPDR &= ~((3<<12)|(3<<14));//clear
	GPIOB ->PUPDR |= ((1<<12)|(1<<14)); //set 6th and 7th pin to pull up i.e. 01

	//now onto alternate function
	GPIOB->AFR[0] &= ~((0xFU << 24) | (0xFU << 28)); //clear 6th and 7th pin
	GPIOB ->AFR[0] |= (4<<24)|(4<<28); //AF4- leftshift 4 i.e. 0100

	//reset and configure I2C1
	I2C1 ->CR1 |= (1<<15); //enable sw reset in i2c control reg 1
	I2C1 ->CR1 &= ~(1<<15); //release by clear

	//i2c clock
	I2C1->CR2 = 16; //16MHz APB1 clk
	I2C1 ->CCR = 80;
	I2C1 ->TRISE =17;//16mhz/1mhz + 1

	I2C1->CR1  |= (1<<0); //peripheral enable
}

void i2c1_start(void){
	I2C1 ->CR1 |=(1<<8); //start condition
	while(!(I2C1->SR1 &(1<<0))); //wait for start bit
}

void i2c1_stop(void){
	I2C1 ->CR1 |=(1<<9); //stop bit
}


int i2c1_writeAdd(uint8_t add){
    uint32_t t = I2C_TIMEOUT;

    I2C1->DR = (uint8_t)(add << 1);               // 7-bit addr + R/W=0

    while (!(I2C1->SR1 & ((1<<1)|(1<<10)))){        // ADDR or AF
        if (--t == 0){                              // bus stuck, give up
            I2C1->CR1 |= (1<<9);
            return -2;
        }
    }
    if (I2C1->SR1 & (1<<10)){                       // NACK
        I2C1->SR1 &= ~(1<<10);
        I2C1->CR1 |= (1<<9);                        // STOP
        return -1;
    }
    (void)I2C1->SR1;                                // clear ADDR: read SR1 then SR2
    (void)I2C1->SR2;
    return 0;
}

void i2c1_writeData(uint8_t data){
	while (!(I2C1->SR1 &(1<<7))); //wait for TX buffer empty
	I2C1->DR = data;
	while (!(I2C1->SR1 &(1<<2))); //wait for byte transfer finished
}


