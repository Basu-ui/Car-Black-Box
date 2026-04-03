/* 
Name : Shaik Shareen Shareef
Date : 03-12/2024
Description: Displays the dashboard with time, event status, and speed, and handles user inputs to navigate events, update the event index, and store events in EEPROM
*/
#include <xc.h>
#include "main.h"
#include "mkp.h"
#include "clcd.h"
#include "adc.h"
#include "external_eeprom.h"
#include "ds1307_1.h"

/* declaring the variables */
extern char event[][3];
extern unsigned char time[9];
extern unsigned int event_index,speed;
extern unsigned char key;
extern int flag_event,event_count;
static int once1 = 1;
void dashboard()
{
    //Read the ADC value 
    speed = (unsigned int) (read_adc(CHANNEL4)/10.23);  
    if(speed > 99)  // Limit speed to a maximum of 99
    {
        speed = 99;
    }
 
    clcd_print("Time     EV  SP", LINE1(0));  
    
    //calling the get time function
    get_time();  
    clcd_print(time, LINE2(0));  
    
    clcd_putch('0' + (speed / 10), LINE2(13));  // Tens digit of the speed
    clcd_putch('0' + (speed % 10), LINE2(14));  // Ones digit of the speed
    
    // Display the event corresponding to the current event index 
    clcd_print(event[event_index], LINE2(9));
    
    // Ensure there is a space between the event and the speed value 
    clcd_putch(' ', LINE2(12));  
    
    // Handle event storage for the first event 
    if(event_index == 0)
    {
        if(once1)  
        {
            once1 = 0;
            store_event();  // Store the event to EEPROM
        }
    }
    
    // Handle user input from switch 1 (SW1) to navigate to event 8 
    if(key == MK_SW1)
    {
        event_index = 8;
        store_event();  
    }
    
    // Handle user input for event navigation when at event 8 
    else if(event_index == 8 && (key == MK_SW2 || key == MK_SW3))
    {
        event_index = 1;  
        store_event();  
    }
    
    // Handle user input from switch 2 (SW2) to move forward in the event list 
    else if(key == MK_SW2)
    {
        if(event_index < 7)  // Ensure the event index does not exceed 7
        {
            event_index++;  
            store_event();  
        }
    }
    
    // Handle user input from switch 3 (SW3) to move backward in the event list 
    else if(key == MK_SW3)
    {
        if(event_index > 1)  // Ensure the event index does not go below 1
        {
            event_index--;  
            store_event();  
        }
    }
    
    /* Handle user input from switch 11 (SW11) to trigger the event flag */
    else if(key == MK_SW11)
    {
        flag_event = 1;  // Set the event flag to 1
    }
}
