/* 
Name: Shaik Shareen Shareef 
Date: 03/12/2024 
Description: Header file for DS1307 RTC interface with register definitions and function prototypes for initialization, reading, and writing. 
*/
#ifndef Ds1307_H
#define Ds1307_H

#define SLAVE_READ     0xD1                                    
#define SLAVE_WRITE    0xD0                                    

#define SEC_ADDR       0x00                                    // address for seconds register
#define MIN_ADDR       0x01                                    // address for minutes register
#define HOUR_ADDR      0x02                                    // address for hours register
#define DAY_ADDR       0x03                                    
#define DATE_ADDR      0x04                                    
#define MONTH_ADDR     0x05                                    
#define YEAR_ADDR      0x06                                    
#define CNTL_ADDR      0x07                                    // address for control register

/* Function prototypes for DS1307 operations */
void init_ds1307(void);                                        // initializes the ds1307 rtc module
void write_ds1307(unsigned char address1, unsigned char data); // writes data to a ds1307 register
unsigned char read_ds1307(unsigned char address1);             // reads data from a ds1307 register
void get_time(void);                                           // retrieves and displays the current time from the ds1307

#endif