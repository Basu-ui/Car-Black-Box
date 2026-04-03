/* 
Name: Shaik Shareen Shareef 
Date: 03/12/2024
Description: This header file contains macros and function declarations for initializing and using UART for serial communication, including functions for transmitting and receiving data with or without timeout and echo functionality. 
*/

#ifndef SCI_H
#define SCI_H

#define RX_PIN TRISC7  /* Defines the RX pin (receive) as TRISC7 for UART communication. */
#define TX_PIN TRISC6  /* Defines the TX pin (transmit) as TRISC6 for UART communication. */

/* initializes the UART for serial communication. */
void init_uart(void);

/* sends a single byte of data through UART. */
void putch(unsigned char byte);

/* sends a string of characters through UART. */
int puts(const char *s);

/* receives a single byte of data from UART. */
unsigned char getch(void);

/* receives a byte of data from UART with a specified timeout. */
unsigned char getch_with_timeout(unsigned short max_time);

/* receives a byte of data from UART and echoes it back. */
unsigned char getche(void);

#endif /* SCI_H */

