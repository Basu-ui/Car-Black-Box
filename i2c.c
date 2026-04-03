
/* 
Name: Shaik Shareen Shareef 
Date: 03/12/2024 
Description: Description: C program for I2C communication including initialization, start, stop, data transfer, and reception.

*/

#include <xc.h>

/* Function to initialize I2C in master mode */
void init_i2c(void)
{
    TRISC3 = 1;                 
    TRISC4 = 1;                
    SSPCON1 = 0x28;            
    SSPADD = 0x31;             
    CKE = 0;                   
    SMP = 1;                   
    SSPIF = 0;                 
    BCLIF = 0;                 
}

/* Function to wait for the I2C module to be idle */
void i2c_idle(void)
{
    while (!SSPIF);             // wait until the interrupt flag is set
    SSPIF = 0;                  // clear interrupt flag
}

/* Function to check for acknowledgment */
void i2c_ack(void)
{
    if (ACKSTAT)
    {
        // debug print can be added here if needed
    }
}

/* Function to generate a start condition */
void i2c_start(void)
{
    SEN = 1;                    // enable start condition
    i2c_idle();                 // wait for the module to be idle
}

/* Function to generate a stop condition */
void i2c_stop(void)
{
    PEN = 1;                    // enable stop condition
    i2c_idle();                 // wait for the module to be idle
}

/* Function to generate a repeated start condition */
void i2c_rep_start(void)
{
    RSEN = 1;                   // enable repeated start condition
    i2c_idle();                 // wait for the module to be idle
}

/* Function to write data to the I2C bus */
void i2c_write(unsigned char data)
{
    SSPBUF = data;              // load data into SSPBUF
    i2c_idle();                 // wait for the module to be idle
}

/* Function to enable I2C receive mode */
void i2c_rx_mode(void)
{
    RCEN = 1;                   // enable receive mode
    i2c_idle();                 // wait for the module to be idle
}

/* Function to send no acknowledgment */
void i2c_no_ack(void)
{
    ACKDT = 1;                  // set acknowledgment data bit (not acknowledged)
    ACKEN = 1;                  // enable acknowledgment sequence
}

/* Function to read data from the I2C bus */
unsigned char i2c_read(void)
{
    i2c_rx_mode();              // enable receive mode
    i2c_no_ack();               // send no acknowledgment
    return SSPBUF;              
}
