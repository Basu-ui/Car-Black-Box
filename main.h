/* 
Name: Shaik Shareen Shareef 
Date: 03/12/2024
Description: This header file contains function declarations for a time and event management system, including functions to get/set time, display a dashboard/menu, store/view logs, and handle log-related operations. 
*/

#ifndef MAIN_H
#define MAIN_H

void get_time();      //function to get the current time. 
void dashboard();     // function to display the main dashboard.
void menu_screen();   // function to display the menu screen with options. 
void store_event();   // function to store an event 
void view_log();      // function to display the event log . 
void store_log();     // function to store events in an array.
void clear_log();     // function to clear the stored events. 
void download_log();  // function to download the log.
void set_time();      // function to set the time. 

#endif /* MAIN_H */
