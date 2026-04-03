/* 
Name: Shaik Shareen Shareef 
Date: 03/12/2024 
Description: main program to initialize and configure various peripherals such as UART, ADC, CLCD, I2C, DS1307, and keypad and it also handles the logic for different event states and time display.
*/

#include <xc.h>
#include "main.h"
#include "adc.h"
#include "clcd.h"
#include "external_eeprom.h"
#include "mkp.h"
#include "uart.h"
#include "i2c.h"
#include "ds1307_1.h"

/* declaring Variables */
char event[][3] = {"ON", "GN", "G1", "G2", "G3", "G4", "G5", "GR", "CO"}; 
unsigned char time[9], clock_reg[3];                                      
unsigned char key;  
int arrow = 0, count = 0;  
unsigned int event_index = 0, speed;  
int flag_event = 0, event_count = 0;

/* Function to initialize all peripheral configurations */
void init_config(void)
{
    init_uart();          
    init_adc();           
    init_clcd();          
    init_matrix_keypad(); 
    init_i2c();           
    init_ds1307();        
}

/* Function to get the current time from the DS1307 RTC */
void get_time(void)
{
    clock_reg[0] = read_ds1307(HOUR_ADDR);  // Read hour register
    clock_reg[1] = read_ds1307(MIN_ADDR);   // Read minute register
    clock_reg[2] = read_ds1307(SEC_ADDR);   // Read second register

    //extrating the hours,minutes and seconds

    if (clock_reg[0] & 0x40) // Check for 12-hour mode
    {
        time[0] = '0' + ((clock_reg[0] >> 4) & 0x01); 
        time[1] = '0' + (clock_reg[0] & 0x0F);         
    }
    else
    {
        time[0] = '0' + ((clock_reg[0] >> 4) & 0x03); 
        time[1] = '0' + (clock_reg[0] & 0x0F);        
    }
    time[2] = ':';  // Separator
    time[3] = '0' + ((clock_reg[1] >> 4) & 0x0F); 
    time[4] = '0' + (clock_reg[1] & 0x0F);        
    time[5] = ':';  // Separator
    time[6] = '0' + ((clock_reg[2] >> 4) & 0x0F); 
    time[7] = '0' + (clock_reg[2] & 0x0F);        
    time[8] = '\0';  // Null-terminate the string
}

/* Main function to control the flow of events and display */
void main(void)
{
    unsigned int delay = 0;  
    init_config();            // Initialize all peripherals

    while(1)
    {
        key = read_switches(STATE_CHANGE);  // Read keypad switches for state change

        /* Handle different event states */
        if (flag_event == 0)
        {
            dashboard();  // Show the dashboard
        }
        else if (flag_event == 1)
        {
            menu_screen();  // Show the menu screen
        }
        else if (flag_event == 2)
        {
            view_log();  // View the event log
        }
        else if (flag_event == 3)
        {
            clear_log();  // Clear the event log
        }
        else if (flag_event == 4)
        {
            download_log();  // Download the event log
        }
        else if (flag_event == 5)
        {
            set_time();  // Set the time
        }
    }
}
