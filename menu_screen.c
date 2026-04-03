/* 
Name: Shaik Shareen Shareef 
Date: 03/12/2024
Description: This handles the menu navigation, log storage, log viewing, log clearing, and log downloading for a time and event management system, displaying information on an LCD and interacting with EEPROM.
*/

#include "adc.h"
#include "clcd.h"
#include "main.h"
#include "mkp.h"
#include "external_eeprom.h"

/* declaring the variables */
extern int flag_event;      
extern int arrow, count;    
unsigned char log[10][17];  
unsigned int current_log = 0, total_logs = 0, c = 0; 
extern unsigned char key;  
extern unsigned char addrs;
unsigned long int delay = 0;  
extern int event_count;  
char menu_list[4][16] = {"View log       ","Clear log      ","Download log   ","SET TIME       "};  // Menu options

/* displays the menu on the LCD screen with navigation arrows. */
void display()
{
    clcd_print(menu_list[count], LINE1(2));
    clcd_print(menu_list[count+1], LINE2(2));
    if(arrow == 0)
    {
        clcd_print("->", LINE1(0));   // Arrow on first line
        clcd_print("  ", LINE2(0));
    }
    else
    {
        clcd_print("  ", LINE1(0));
        clcd_print("->", LINE2(0));   // Arrow on second line
    }
}

/* handles menu navigation and event triggering based on key inputs. */
void menu_screen()
{
    // Handle navigation down (MK_SW11)
    if (key == MK_SW11)
    {
        if (arrow == 1)     // Arrow is on the first line
        {
            CLEAR_DISP_SCREEN;
            arrow = 0;      // Move the arrow to the second line
        }
        else 
        {
            if (count > 0)  // Prevent overflow of menu list
            {   
                count--;    // Scroll menu list down
            }
        }
    }   

    // Handle navigation up (MK_SW12)
    if (key == MK_SW12)
    {
        if (arrow == 0)     // Arrow is on the second line
        {
            CLEAR_DISP_SCREEN;
            arrow = 1;      // Move the arrow to the first line
        }
        else 
        {
            if (count < 2)  // Prevent underflow of menu list
            {
                count++;    // Scroll menu list up
            }
        }
    }

    // Display the menu
    display();

    // Handle menu selection (MK_SW1)
    if (key == MK_SW1)
    {
        CLEAR_DISP_SCREEN;
        if(count + arrow == 0)
        {
            flag_event = 2;  // View log 
        }
        if(count + arrow == 1)
        {
            flag_event = 3;  // Clear log
        }
        if(count + arrow == 2)
        {
            flag_event = 4;  // Download log 
        }
        if(count + arrow == 3)
        {
            flag_event = 5;  // Set time 
        }
    }  
    if (key == MK_SW2)
    {
        CLEAR_DISP_SCREEN;
        count = 0;
        arrow = 0;
        flag_event = 0;  // Return to the menu
    }
}

/* stores logs from EEPROM into the log array. */
void store_log()
{
    char add = 0;
    unsigned int log_index = 0;
    log_index = event_count > 10 ? (10- (event_count % 10)) : 0;      // Set log_index to the position
    total_logs = (event_count > 10) ? 10 : event_count;               // Only the last 10 logs

    for (int i = 0; i < total_logs; i++)
    {
        for(int j=0;j<17;j++)
        {
            if(j == 0)
            {
                log[log_index][j] = log_index + '0';                  // Assign index number to log entry
            }
            else if(j==10 || j==13 || j == 1)
            {
                log[log_index][j]=' ';                                // Add space for formatting
            }
            else if(j == 16)
            {
                log[log_index][j]='\0';                               // Null terminate the log entry
            }
            else
            {
                log[log_index][j] = read_EEPROM(add++);               // Read log data from EEPROM
            }
        } 
        log_index  = (log_index + 1) % 10;                            // Loop back to the beginning of the log array if necessary
    }
}

/* displays logs on the LCD screen. */
void view_log(void)
{
    store_log();

    //no logs are present to be display in the log array
    if (total_logs == 0) 
    {
        if (delay++ < 500) 
        {
            CLEAR_DISP_SCREEN;
            clcd_print("No logs to      ", LINE1(0));
            clcd_print("Display         ", LINE2(0));
        } 
        else 
        {
            delay = 0; 
            arrow = 0;
            count = 0;
            flag_event = 1; // Exit to the menu
        }
        return;
    }
    
    // Display header and log
    clcd_print("L Time     E  S", LINE1(0));
    clcd_print(log[current_log], LINE2(0));

    // Navigate logs
    if (key == MK_SW11 && current_log < total_logs - 1) 
    {
        current_log++;  // Move to the next log
    } 
    else if (key == MK_SW12 && current_log > 0) 
    {
        current_log--;  // Move to the previous log
    } 
    else if (key == MK_SW2) 
    {
        current_log = 0;
        flag_event = 1;  // Exit to the menu
    }
}

/* clears the logs stored . */
void clear_log(void)
{
    //no logs are present in the log array
    if (event_count == 0) 
    {
        if (delay++ < 500) 
        {
            CLEAR_DISP_SCREEN;
            clcd_print("No logs to be   ", LINE1(0));
            clcd_print("Cleared         ", LINE2(0));
        } 
        else 
        {
            delay = 0; 
            count = 0;
            arrow = 0;
            flag_event = 1;  // Return to the menu
        }
        return;
    }
    else // Logs are present
    {
        if(delay++ < 500)
        {
            CLEAR_DISP_SCREEN;
            clcd_print("Logs cleared    ", LINE1(0));
            clcd_print("Successfully    ", LINE2(0));
        }
        else
        {
            event_count = 0;  // Reset event count
            addrs = 0x00;     // Reset EEPROM address
            delay = 0;
            count = 0;
            arrow = 0;
            flag_event = 1;  // Return to the menu
        }
    }
}

/* downloads the logs and displays them on the tera term. */
void download_log()
{
    store_log();  
    //no logs are present to display in the log array
    if(total_logs == 0)
    {
        puts("No logs to be downloaded\n\r");
        CLEAR_DISP_SCREEN;
        clcd_print("No logs to be   ", LINE1(0));
        clcd_print("downloaded      ", LINE2(0));
        for (unsigned long int i = 0; i < 500000; i++); 
        count = 0;
        arrow = 0;
        flag_event = 1;                       // Exit to the menu
        return; 
    }
    //logs are present 
    else
    {
        if (delay++ < 100) 
        {
            CLEAR_DISP_SCREEN;
            clcd_print("download is  ", LINE1(0));
            clcd_print("completed    ", LINE2(0));
        } 
        else 
        {
            //printing logs on the tera term
            puts("L TIME     E  S\n\r");
            for(int i = 0;i < total_logs;i++)
            {
                puts(log[i]); 
                puts("\n\r");
            }
            puts("\n\r");
            delay = 0;
            count = 0;
            arrow = 0;
            flag_event = 1; // Return to the menu
        }
    }
}
