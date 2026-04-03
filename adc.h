/* 
Name: Shaik Shareen Shareef 
Date: 03/12/2024 
Description: header file of the adc 
*/

#ifndef ADC_H
#define ADC_H

/* Channel Definitions */
#define CHANNEL0        0x00    
#define CHANNEL1        0x01    
#define CHANNEL2        0x02    
#define CHANNEL3        0x03    
#define CHANNEL4        0x04    
#define CHANNEL5        0x05    
#define CHANNEL6        0x06    
#define CHANNEL7        0x07    
#define CHANNEL8        0x08    
#define CHANNEL9        0x09    
#define CHANNEL10       0x0A    

/* Function prototypes */
void init_adc(void);                             // Initializes the ADC module
unsigned short read_adc(unsigned char channel);  // Reads the ADC value from a specified channel

#endif
