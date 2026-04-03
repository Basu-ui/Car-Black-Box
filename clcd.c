/* 
Name: Shaik Shareen Shareef 
Date: 03-12-2024 
Description: Functions for initializing and controlling a Character LCD (CLCD) display 
*/
#include <xc.h>
#include "clcd.h"

void clcd_write(unsigned char byte, unsigned char control_bit)
{
	CLCD_RS = control_bit;
	CLCD_PORT = byte;

	/* Should be atleast 200ns */
    //hold the data/command whitch is ready to process  
	CLCD_EN = HI;
	CLCD_EN = LO;

	PORT_DIR = INPUT;
	CLCD_RW = HI;
	CLCD_RS = INSTRUCTION_COMMAND;

	do
	{
		CLCD_EN = HI;
		CLCD_EN = LO;
	} while (CLCD_BUSY);

	CLCD_RW = LO;
	PORT_DIR = OUTPUT;
}

void init_clcd()
{
	/* Set PortD as output port for CLCD data */
	TRISD = 0x00;
	/* Set PortC as output port for CLCD control */
	TRISC = TRISC & 0xF8;

	CLCD_RW = LO;

	
     /* Startup Time for the CLCD controller */
    __delay_ms(30);
    
    /* The CLCD Startup Sequence */
    //initialization according to the data sheet provide
    clcd_write(EIGHT_BIT_MODE, INSTRUCTION_COMMAND	);
    __delay_us(4100);
    clcd_write(EIGHT_BIT_MODE, INSTRUCTION_COMMAND	);
    __delay_us(100);
    clcd_write(EIGHT_BIT_MODE, INSTRUCTION_COMMAND	);
    __delay_us(1); 
    
    CURSOR_HOME; //set cursor to 1st place
    __delay_us(100);
    TWO_LINE_5x8_MATRIX_8_BIT; //selecting the number of lines and mode
    __delay_us(100);
    CLEAR_DISP_SCREEN; //clear the display
    __delay_us(500);
    DISP_ON_AND_CURSOR_OFF; //offing the cursor
    __delay_us(100);
}

/* prints a null-terminated string to the CLCD at a specified address. */
void clcd_print(const unsigned char *data, unsigned char addr)
{
	clcd_write(addr, INSTRUCTION_COMMAND);  // Set the starting address for the string
	while (*data != '\0')                   // Continue until the end of the string (null-terminator)
	{
		clcd_write(*data++, DATA_COMMAND);  // Write each character as data to the CLCD
	}
}

/* prints a single character to the CLCD at a specified address. */
void clcd_putch(const unsigned char data, unsigned char addr)
{
	clcd_write(addr, INSTRUCTION_COMMAND);  // Set the address to where the character will be written
	clcd_write(data, DATA_COMMAND);         // Write the character as data to the CLCD
}

