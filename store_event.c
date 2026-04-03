/* 
Name: Shaik Shareen Shareef 
Date: 03/12/2024 
Description: Stores event data (time, event, and speed) into EEPROM memory.
*/
#include <xc.h>
#include "main.h"
#include "mkp.h"
#include "clcd.h"
#include "adc.h"
#include "external_eeprom.h"

/* declaring the variables */
extern char event[][3];              
extern unsigned char time[9];         
extern unsigned int event_index, speed; 
extern int event_count;              
unsigned char addrs = 0;            


void store_event(void) 
{
    // Store the time data (8 bytes) in EEPROM 
    for (int i = 0; i < 8; i++) 
    {
        write_EEPROM(addrs, time[i]);    
        addrs++;                         
    }
    
    // Store the event data (2 bytes) in EEPROM 
    for (int j = 0; j < 2; j++) 
    {
        write_EEPROM(addrs, event[event_index][j]); 
        addrs++;                                
    }
    
    // Store the speed value (two digits) in EEPROM 
    write_EEPROM(addrs++, ((speed) / 10) + '0');  
    write_EEPROM(addrs++, ((speed) % 10) + '0');  

    event_count++;  //Increment the event count 

    //Reset address pointer if it exceeds 120 to avoid overflow 
    if (addrs >= 120) 
    {
        addrs = 0;   
    }
}
