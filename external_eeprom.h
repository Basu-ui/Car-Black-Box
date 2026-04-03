/* 
Name: Shaik Shareen Shareef 
Date: 03/12/2024 
Description: Header file for external EEPROM communication with function prototypes for reading and writing data.
*/

#ifndef EXTERNAL_EEPROM_H
#define EXTERNAL_EEPROM_H

#define SLAVE_READ_E     0xA1                                       // EEPROM slave address for read mode
#define SLAVE_WRITE_E    0xA0                                       // EEPROM slave address for write mode

void write_EEPROM(unsigned char address1, unsigned char data);      // writes data to EEPROM at a given address
unsigned char read_EEPROM(unsigned char address1);                  // reads data from EEPROM at a given address

#endif  /* EXTERNAL_EEPROM_H */
