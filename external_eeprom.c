/* 
Name: Shaik Shareen Shareef 
Date: 03/12/2024 
Description: C program to interface with external EEPROM using I2C for reading and writing data.
*/

#include "i2c.h"
#include "external_eeprom.h"

/* Function to write a byte of data to a specific EEPROM address */
void write_EEPROM(unsigned char address, unsigned char data)
{
    i2c_start();                   
    i2c_write(SLAVE_WRITE_E);      // send slave address with write operation
    i2c_write(address);            // send EEPROM memory address
    i2c_write(data);               // write data to the specified address
    i2c_stop();                   
    for(unsigned int i = 3000; i--;); 
}

/* Function to read a byte of data from a specific EEPROM address */
unsigned char read_EEPROM(unsigned char address)
{
    unsigned char data;            

    i2c_start();                   
    i2c_write(SLAVE_WRITE_E);      // send slave address with write operation
    i2c_write(address);            // send EEPROM memory address
    i2c_rep_start();               // initiate I2C repeated start condition
    i2c_write(SLAVE_READ_E);       // send slave address with read operation
    data = i2c_read();             // read data from EEPROM
    i2c_stop();                    
    return data;                   
}
