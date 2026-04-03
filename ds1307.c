/* 
Name: Shaik Shareen Shareef 
Date: 03/12/2024 
Description: Initializes the DS1307 RTC module and sets it up to run in 12-hour format with square wave output.
*/
#include "main.h"
#include "ds1307_1.h"
#include "i2c.h"
#include <xc.h>

/* 
 * DS1307 Slave address
 * D0  -  Write Mode
 * D1  -  Read Mode
 */

void init_ds1307(void)
{
	unsigned char dummy;

	/* Setting the CH bit of the RTC to Stop the Clock */
	dummy = read_ds1307(SEC_ADDR);
	write_ds1307(SEC_ADDR, dummy | 0x80); 

	/* Seting 12 Hr Format */
	dummy = read_ds1307(HOUR_ADDR);
	write_ds1307(HOUR_ADDR, dummy | 0x40); 

	/* 
	 * Control Register of DS1307
	 * Bit 7 - OUT
	 * Bit 6 - 0
	 * Bit 5 - OSF
	 * Bit 4 - SQWE
	 * Bit 3 - 0
	 * Bit 2 - 0
	 * Bit 1 - RS1
	 * Bit 0 - RS0
	 * 
	 * Seting RS0 and RS1 as 11 to achive SQW out at 32.768 KHz
	 */ 
	write_ds1307(CNTL_ADDR, 0x93); 

	/* Clearing the CH bit of the RTC to Start the Clock */
	dummy = read_ds1307(SEC_ADDR);
	write_ds1307(SEC_ADDR, dummy & 0x7F); 

}
/* Function to write data to DS1307 at a given address. */
void write_ds1307(unsigned char address, unsigned char data)
{
    i2c_start();               
    i2c_write(SLAVE_WRITE);    // Sends the slave write command. 
    i2c_write(address);        // Sends the address to write to. 
    i2c_write(data);           // Sends the data to be written. 
	i2c_stop();                
}

/* Function to read data from DS1307 at a given address. */
unsigned char read_ds1307(unsigned char address)
{
    unsigned char data;

    i2c_start();              
    i2c_write(SLAVE_WRITE);    // Sends the slave write command. 
    i2c_write(address);        // Sends the address to read from.
    i2c_rep_start();           // Sends a repeated start to switch to read mode. 
    i2c_write(SLAVE_READ);     // Sends the slave read command. 
    data = i2c_read();         // Reads the data from the DS1307. 
    i2c_stop();                // Ends the I2C communication. 

    return data;              
}
