# 1 "set_time.c"
# 1 "<built-in>" 1
# 1 "<built-in>" 3
# 288 "<built-in>" 3
# 1 "<command line>" 1
# 1 "<built-in>" 2
# 1 "C:\\Program Files\\Microchip\\xc8\\v2.50\\pic\\include\\language_support.h" 1 3
# 2 "<built-in>" 2
# 1 "set_time.c" 2





# 1 "./adc.h" 1
# 24 "./adc.h"
void init_adc(void);
unsigned short read_adc(unsigned char channel);
# 6 "set_time.c" 2

# 1 "./clcd.h" 1
# 45 "./clcd.h"
void init_clcd(void);

void clcd_print(const unsigned char *data, unsigned char addr);

void clcd_putch(const unsigned char data, unsigned char addr);

void clcd_write(unsigned char bit_values, unsigned char control_bit);
# 7 "set_time.c" 2

# 1 "./ds1307_1.h" 1
# 22 "./ds1307_1.h"
void init_ds1307(void);
void write_ds1307(unsigned char address1, unsigned char data);
unsigned char read_ds1307(unsigned char address1);
void get_time(void);
# 8 "set_time.c" 2

# 1 "./external_eeprom.h" 1
# 13 "./external_eeprom.h"
void write_EEPROM(unsigned char address1, unsigned char data);
unsigned char read_EEPROM(unsigned char address1);
# 9 "set_time.c" 2

# 1 "./i2c.h" 1
# 10 "./i2c.h"
void init_i2c(void);
void i2c_start(void);
void i2c_rep_start(void);
void i2c_stop(void);
void i2c_write(unsigned char data);
unsigned char i2c_read(void);
# 10 "set_time.c" 2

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
# 11 "set_time.c" 2

# 1 "./mkp.h" 1
# 48 "./mkp.h"
void init_matrix_keypad(void);
unsigned char scan_key(void);
unsigned char read_switches(unsigned char detection_type);
# 12 "set_time.c" 2

# 1 "./uart.h" 1
# 14 "./uart.h"
void init_uart(void);


void putch(unsigned char byte);


int puts(const char *s);


unsigned char getch(void);


unsigned char getch_with_timeout(unsigned short max_time);


unsigned char getche(void);
# 13 "set_time.c" 2



extern int count, arrow;
extern unsigned char key;
extern int flag_event;
extern unsigned char time[9], clock_reg[3];
unsigned char time_field = 0;
unsigned int blink = 0;
static int once2 = 0;

void set_time(void)
{

    if (once2 == 0)
    {
        get_time();
        once2 = 1;
    }


    if (key == 12)
    {
        time_field++;
        if (time_field == 3)
        {
            time_field = 0;
        }
    }


    if (key == 11 && time_field == 0)
    {
        time[1]++;
        if (time[1] > '9')
        {
            time[0]++;
            time[1] = '0';
        }

        if (time[0] >= '2' && time[1] >= '4')
        {
            time[0] = '0';
            time[1] = '0';
        }
    }

    else if (key == 11 && time_field == 1)
    {
        time[4]++;
        if (time[4] > '9')
        {
            time[3]++;
            time[4] = '0';
        }

        if (time[3] >= '6' && time[4] >= '0')
        {
            time[3] = '0';
            time[4] = '0';
        }
    }

    else if (key == 11 && time_field == 2)
    {
        time[7]++;
        if (time[7] > '9')
        {
            time[6]++;
            time[7] = '0';
        }

        if (time[6] >= '6' && time[7] >= '0')
        {
            time[6] = '0';
            time[7] = '0';
        }
    }


    clcd_print("HR:MN:SC", (0x80 + (0)));
    if (time_field == 0)
    {

        if (blink++ < 50)
        {
            clcd_putch(time[0], (0xC0 + (2)));
            clcd_putch(time[1], (0xC0 + (3)));
        }
        else
        {
            clcd_putch(' ', (0xC0 + (2)));
            clcd_putch(' ', (0xC0 + (3)));
            if (blink == 100)
            {
                blink = 0;
            }
        }

        clcd_putch(time[2], (0xC0 + (4)));
        clcd_putch(time[3], (0xC0 + (5)));
        clcd_putch(time[4], (0xC0 + (6)));
        clcd_putch(time[5], (0xC0 + (7)));
        clcd_putch(time[6], (0xC0 + (8)));
        clcd_putch(time[7], (0xC0 + (9)));
    }

    if (time_field == 1)
    {

        if (blink++ < 50)
        {
            clcd_putch(time[3], (0xC0 + (5)));
            clcd_putch(time[4], (0xC0 + (6)));
        }
        else
        {
            clcd_putch(' ', (0xC0 + (5)));
            clcd_putch(' ', (0xC0 + (6)));
            if (blink == 100)
            {
                blink = 0;
            }
        }

        clcd_putch(time[0], (0xC0 + (2)));
        clcd_putch(time[1], (0xC0 + (3)));
        clcd_putch(time[2], (0xC0 + (4)));
        clcd_putch(time[5], (0xC0 + (7)));
        clcd_putch(time[6], (0xC0 + (8)));
        clcd_putch(time[7], (0xC0 + (9)));
    }

    if (time_field == 2)
    {

        if (blink++ < 50)
        {
            clcd_putch(time[6], (0xC0 + (8)));
            clcd_putch(time[7], (0xC0 + (9)));
        }
        else
        {
            clcd_putch(' ', (0xC0 + (8)));
            clcd_putch(' ', (0xC0 + (9)));
            if (blink == 100)
            {
                blink = 0;
            }
        }

        clcd_putch(time[0], (0xC0 + (2)));
        clcd_putch(time[1], (0xC0 + (3)));
        clcd_putch(time[2], (0xC0 + (4)));
        clcd_putch(time[3], (0xC0 + (5)));
        clcd_putch(time[4], (0xC0 + (6)));
        clcd_putch(time[5], (0xC0 + (7)));
    }


    clock_reg[0] = ((time[0] - '0') << 4) | (time[1] - '0');
    clock_reg[1] = ((time[3] - '0') << 4) | (time[4] - '0');
    clock_reg[2] = ((time[6] - '0') << 4) | (time[7] - '0');


    if(key == 1)
    {
        write_ds1307(0x02, clock_reg[0]);
        write_ds1307(0x01, clock_reg[1]);
        write_ds1307(0x00, clock_reg[2]);
        clcd_write(0x01, 0);
        once2 = 0;
        count = 0;
        arrow = 0;
        flag_event = 1;
    }


    if (key == 2)
    {
        clcd_write(0x01, 0);
        once2 = 0;
        count = 0;
        arrow = 0;
        flag_event = 1;
    }

}
