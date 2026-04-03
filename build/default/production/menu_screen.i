# 1 "menu_screen.c"
# 1 "<built-in>" 1
# 1 "<built-in>" 3
# 288 "<built-in>" 3
# 1 "<command line>" 1
# 1 "<built-in>" 2
# 1 "C:\\Program Files\\Microchip\\xc8\\v2.50\\pic\\include\\language_support.h" 1 3
# 2 "<built-in>" 2
# 1 "menu_screen.c" 2






# 1 "./adc.h" 1
# 24 "./adc.h"
void init_adc(void);
unsigned short read_adc(unsigned char channel);
# 7 "menu_screen.c" 2

# 1 "./clcd.h" 1
# 45 "./clcd.h"
void init_clcd(void);

void clcd_print(const unsigned char *data, unsigned char addr);

void clcd_putch(const unsigned char data, unsigned char addr);

void clcd_write(unsigned char bit_values, unsigned char control_bit);
# 8 "menu_screen.c" 2

# 1 "./main.h" 1
# 10 "./main.h"
void get_time();
void dashboard();
void menu_screen();
void store_event();
void view_log();
void store_log();
void clear_log();
void download_log();
void set_time();
# 9 "menu_screen.c" 2

# 1 "./mkp.h" 1
# 48 "./mkp.h"
void init_matrix_keypad(void);
unsigned char scan_key(void);
unsigned char read_switches(unsigned char detection_type);
# 10 "menu_screen.c" 2

# 1 "./external_eeprom.h" 1
# 13 "./external_eeprom.h"
void write_EEPROM(unsigned char address1, unsigned char data);
unsigned char read_EEPROM(unsigned char address1);
# 11 "menu_screen.c" 2



extern int flag_event;
extern int arrow, count;
unsigned char log[10][17];
unsigned int current_log = 0, total_logs = 0, c = 0;
extern unsigned char key;
extern unsigned char addrs;
unsigned long int delay = 0;
extern int event_count;
char menu_list[4][16] = {"View log       ","Clear log      ","Download log   ","SET TIME       "};


void display()
{
    clcd_print(menu_list[count], (0x80 + (2)));
    clcd_print(menu_list[count+1], (0xC0 + (2)));
    if(arrow == 0)
    {
        clcd_print("->", (0x80 + (0)));
        clcd_print("  ", (0xC0 + (0)));
    }
    else
    {
        clcd_print("  ", (0x80 + (0)));
        clcd_print("->", (0xC0 + (0)));
    }
}


void menu_screen()
{

    if (key == 11)
    {
        if (arrow == 1)
        {
            clcd_write(0x01, 0);
            arrow = 0;
        }
        else
        {
            if (count > 0)
            {
                count--;
            }
        }
    }


    if (key == 12)
    {
        if (arrow == 0)
        {
            clcd_write(0x01, 0);
            arrow = 1;
        }
        else
        {
            if (count < 2)
            {
                count++;
            }
        }
    }


    display();


    if (key == 1)
    {
        clcd_write(0x01, 0);
        if(count + arrow == 0)
        {
            flag_event = 2;
        }
        if(count + arrow == 1)
        {
            flag_event = 3;
        }
        if(count + arrow == 2)
        {
            flag_event = 4;
        }
        if(count + arrow == 3)
        {
            flag_event = 5;
        }
    }
    if (key == 2)
    {
        clcd_write(0x01, 0);
        count = 0;
        arrow = 0;
        flag_event = 0;
    }
}


void store_log()
{
    char add = 0;
    unsigned int log_index = 0;
    log_index = event_count > 10 ? (10- (event_count % 10)) : 0;
    total_logs = (event_count > 10) ? 10 : event_count;

    for (int i = 0; i < total_logs; i++)
    {
        for(int j=0;j<17;j++)
        {
            if(j == 0)
            {
                log[log_index][j] = log_index + '0';
            }
            else if(j==10 || j==13 || j == 1)
            {
                log[log_index][j]=' ';
            }
            else if(j == 16)
            {
                log[log_index][j]='\0';
            }
            else
            {
                log[log_index][j] = read_EEPROM(add++);
            }
        }
        log_index = (log_index + 1) % 10;
    }
}


void view_log(void)
{
    store_log();


    if (total_logs == 0)
    {
        if (delay++ < 500)
        {
            clcd_write(0x01, 0);
            clcd_print("No logs to      ", (0x80 + (0)));
            clcd_print("Display         ", (0xC0 + (0)));
        }
        else
        {
            delay = 0;
            arrow = 0;
            count = 0;
            flag_event = 1;
        }
        return;
    }


    clcd_print("L Time     E  S", (0x80 + (0)));
    clcd_print(log[current_log], (0xC0 + (0)));


    if (key == 11 && current_log < total_logs - 1)
    {
        current_log++;
    }
    else if (key == 12 && current_log > 0)
    {
        current_log--;
    }
    else if (key == 2)
    {
        current_log = 0;
        flag_event = 1;
    }
}


void clear_log(void)
{

    if (event_count == 0)
    {
        if (delay++ < 500)
        {
            clcd_write(0x01, 0);
            clcd_print("No logs to be   ", (0x80 + (0)));
            clcd_print("Cleared         ", (0xC0 + (0)));
        }
        else
        {
            delay = 0;
            count = 0;
            arrow = 0;
            flag_event = 1;
        }
        return;
    }
    else
    {
        if(delay++ < 500)
        {
            clcd_write(0x01, 0);
            clcd_print("Logs cleared    ", (0x80 + (0)));
            clcd_print("Successfully    ", (0xC0 + (0)));
        }
        else
        {
            event_count = 0;
            addrs = 0x00;
            delay = 0;
            count = 0;
            arrow = 0;
            flag_event = 1;
        }
    }
}


void download_log()
{
    store_log();

    if(total_logs == 0)
    {
        puts("No logs to be downloaded\n\r");
        clcd_write(0x01, 0);
        clcd_print("No logs to be   ", (0x80 + (0)));
        clcd_print("downloaded      ", (0xC0 + (0)));
        for (unsigned long int i = 0; i < 500000; i++);
        count = 0;
        arrow = 0;
        flag_event = 1;
        return;
    }

    else
    {
        if (delay++ < 100)
        {
            clcd_write(0x01, 0);
            clcd_print("download is  ", (0x80 + (0)));
            clcd_print("completed    ", (0xC0 + (0)));
        }
        else
        {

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
            flag_event = 1;
        }
    }
}
