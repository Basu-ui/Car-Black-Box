/* 
Name: Shaik Shareen Shareef 
Date: 03/12/2024 
Description: Header file for I2C communication with function prototypes for I2C operations.
*/

#ifndef I2C_H
#define I2C_H

void init_i2c(void);                    // initializes I2C in master mode
void i2c_start(void);                   // generates a start condition
void i2c_rep_start(void);               // generates a repeated start condition
void i2c_stop(void);                    // generates a stop condition
void i2c_write(unsigned char data);     // writes data to I2C bus
unsigned char i2c_read(void);           // reads data from I2C bus

#endif
