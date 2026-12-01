
#ifndef I2C_H_
#define I2C_H_

#include "stm32f4xx.h"
#include <stdint.h>

void i2c1_init(void);
void i2c1_start(void);
void i2c1_stop(void);
int i2c1_writeAdd(uint8_t add);
void i2c1_writeData(uint8_t data);

#endif /* I2C_H_ */
