/* 
Name: Shaik Shareen Shareef 
Date: 03/12/2024 
Description: Handles setting the time  with user input through buttons.
*/
#include "adc.h"
#include "clcd.h"
#include "ds1307_1.h"
#include "external_eeprom.h"
#include "i2c.h"
#include "main.h"
#include "mkp.h"
#include "uart.h"

/* declaring the variables */
extern int count, arrow;              
extern unsigned char key;             
extern int flag_event;                
extern unsigned char time[9], clock_reg[3];  
unsigned char time_field = 0;         
unsigned int blink = 0;               
static int once2 = 0;                  

void set_time(void)
{
    // calling the get time function
    if (once2 == 0)
    {
        get_time();  
        once2 = 1;     //reseting the once variable
    }

    // Switch between different time fields (hours, minutes, seconds) 
    if (key == MK_SW12) 
    {
        time_field++;  // Move to next time field 
        if (time_field == 3) 
        {
            time_field = 0;  // Reset to hours after seconds
        }
    }

    // Increment hours if MK_SW11 button is pressed and time_field is 0 (hours) 
    if (key == MK_SW11 && time_field == 0) 
    {
        time[1]++;  
        if (time[1] > '9') 
        {
            time[0]++;  
            time[1] = '0'; 
        }
        // Reset to 00 if hours exceed 23 
        if (time[0] >= '2' && time[1] >= '4') 
        {
            time[0] = '0';  
            time[1] = '0';  
        }
    }
    //Increment minutes if MK_SW11 button is pressed and time_field is 1 (minutes) 
    else if (key == MK_SW11 && time_field == 1) 
    {
        time[4]++;  
        if (time[4] > '9') 
        {
            time[3]++;  
            time[4] = '0';  
        }
        // Reset to 00 if minutes exceed 59 
        if (time[3] >= '6' && time[4] >= '0') 
        {
            time[3] = '0'; 
            time[4] = '0'; 
        }
    }
    // Increment seconds if MK_SW11 button is pressed and time_field is 2 (seconds) 
    else if (key == MK_SW11 && time_field == 2) 
    {
        time[7]++;  
        if (time[7] > '9') 
        {
            time[6]++;  
            time[7] = '0'; 
        }
        // Reset to 00 if minutes exceed 59 
        if (time[6] >= '6' && time[7] >= '0') 
        {
            time[6] = '0';  
            time[7] = '0'; 
        }
    }

    // Display the time in HR:MN:SC format 
    clcd_print("HR:MN:SC", LINE1(0));
    if (time_field == 0) 
    {
        // Blink hours field while editing 
        if (blink++ < 50) 
        {
            clcd_putch(time[0], LINE2(2));  
            clcd_putch(time[1], LINE2(3));  
        } 
        else 
        {
            clcd_putch(' ', LINE2(2));  
            clcd_putch(' ', LINE2(3));  
            if (blink == 100) 
            {
                blink = 0;  //Reset blink counter
            }
        }
        // Display the rest of the time fields
        clcd_putch(time[2], LINE2(4));
        clcd_putch(time[3], LINE2(5));
        clcd_putch(time[4], LINE2(6));
        clcd_putch(time[5], LINE2(7));
        clcd_putch(time[6], LINE2(8));
        clcd_putch(time[7], LINE2(9));
    }

    if (time_field == 1) 
    {
        // Blink minutes field while editing
        if (blink++ < 50) 
        {
            clcd_putch(time[3], LINE2(5));  
            clcd_putch(time[4], LINE2(6));  
        } 
        else 
        {
            clcd_putch(' ', LINE2(5));  
            clcd_putch(' ', LINE2(6)); 
            if (blink == 100) 
            {
                blink = 0;  // Reset blink counter
            }
        }
        // Display the rest of the time fields 
        clcd_putch(time[0], LINE2(2));
        clcd_putch(time[1], LINE2(3));
        clcd_putch(time[2], LINE2(4));
        clcd_putch(time[5], LINE2(7));
        clcd_putch(time[6], LINE2(8));
        clcd_putch(time[7], LINE2(9));
    }

    if (time_field == 2) 
    {
        // Blink seconds field while editing 
        if (blink++ < 50) 
        {
            clcd_putch(time[6], LINE2(8)); 
            clcd_putch(time[7], LINE2(9)); 
        } 
        else 
        {
            clcd_putch(' ', LINE2(8));  
            clcd_putch(' ', LINE2(9));  
            if (blink == 100) 
            {
                blink = 0;  // Reset blink counter 
            }
        }
        // Display the rest of the time fields 
        clcd_putch(time[0], LINE2(2));
        clcd_putch(time[1], LINE2(3));
        clcd_putch(time[2], LINE2(4));
        clcd_putch(time[3], LINE2(5));
        clcd_putch(time[4], LINE2(6));
        clcd_putch(time[5], LINE2(7));
    }

    // converting time into BCD format and Updating clock registers with the latest time 
    clock_reg[0] = ((time[0] - '0') << 4) | (time[1] - '0');  // Hour 
    clock_reg[1] = ((time[3] - '0') << 4) | (time[4] - '0');  // Minute 
    clock_reg[2] = ((time[6] - '0') << 4) | (time[7] - '0');  // Second 

    // Save the new time to the DS1307 RTC if MK_SW1 button is pressed 
    if(key == MK_SW1)
    {
        write_ds1307(HOUR_ADDR, clock_reg[0]);  // Write updated hour to DS1307 
        write_ds1307(MIN_ADDR, clock_reg[1]);   // Write updated minute to DS1307 
        write_ds1307(SEC_ADDR, clock_reg[2]);   // Write updated second to DS1307 
        CLEAR_DISP_SCREEN;  
        once2 = 0;
        count = 0;  
        arrow = 0;  
        flag_event = 1;  // Set event flag 
    }

    // Reset screen and flags if MK_SW2 button is pressed 
    if (key == MK_SW2) 
    {
        CLEAR_DISP_SCREEN;
        once2 = 0;
        count = 0;
        arrow = 0;
        flag_event = 1; //set event flag
    }
    
}
