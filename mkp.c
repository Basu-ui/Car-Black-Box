/* 
Name: Shaik Shareen Shareef 
Date: 03/12/2024 
Description: Initializes the matrix keypad by configuring the port directions and enabling pull-up resistors for the columns.
*/

#include <xc.h>
#include "mkp.h"

void init_matrix_keypad(void)
{
	/* Config PORTB as digital by setting ADCON1 to 0x0F */
	ADCON1 = 0x0F;

	/* Set Rows (RB7 - RB5) as Outputs and Columns (RB4 - RB1) as Inputs */
	TRISB = 0x1E;

	/* Set PORTB input as pull-up for columns */
	RBPU = 0;

	/* Set the initial state of matrix keypad port rows to high (1) */
	MATRIX_KEYPAD_PORT = MATRIX_KEYPAD_PORT | 0xE0;
}

unsigned char scan_key(void)
{
	/* Set Row1 low and other rows high to check the first row */
	ROW1 = LO;
	ROW2 = HI;
	ROW3 = HI;

	/* Check each column for a low signal (indicating a pressed key) */
	if (COL1 == LO)
	{
		return 1;  // Key '1' is pressed
	}
	else if (COL2 == LO)
	{
		return 4;  // Key '4' is pressed
	}
	else if (COL3 == LO)
	{
		return 7;  // Key '7' is pressed
	}
	else if (COL4 == LO)
	{
		return 10;  // Key '10' is pressed (possibly a special key)
	}

	/* Set Row1 high, Row2 low, and Row3 high to check the second row */
	ROW1 = HI;
	ROW2 = LO;
	ROW3 = HI;

	/* Check columns for key presses in the second row */
	if (COL1 == LO)
	{
		return 2;  // Key '2' is pressed
	}
	else if (COL2 == LO)
	{
		return 5;  // Key '5' is pressed
	}
	else if (COL3 == LO)
	{
		return 8;  // Key '8' is pressed
	}
	else if (COL4 == LO)
	{
		return 11;  // Key '11' is pressed
	}

	/* Set Row1 high, Row2 high, and Row3 low to check the third row */
	ROW1 = HI;
	ROW2 = HI;
	ROW3 = LO;

	/* TODO: Why more than 2 times? Need clarification or explanation here */
	ROW3 = LO;

	// check columns for key presses in the third row 
	if (COL1 == LO)
	{
		return 3;  // Key '3' is pressed
	}
	else if (COL2 == LO)
	{
		return 6;  // Key '6' is pressed
	}
	else if (COL3 == LO)
	{
		return 9;  // Key '9' is pressed
	}
	else if (COL4 == LO)
	{
		return 12;  
	}

	return 0xFF;
}

unsigned char read_switches(unsigned char detection_type)
{
	static unsigned char once = 1, key;  

	// check for state change detection type 
	if (detection_type == STATE_CHANGE)
	{
		// scan the keypad for key press 
		key = scan_key();
		// if a key is pressed and 'once' flag is set, return the key and set 'once' to 0 
		if(key != 0xFF && once)
		{
			once = 0;  //prevent multiple detections of the same key press
			return key;
		}
		// if no key is pressed, reset 'once' flag 
		else if(key == 0xFF)
		{
			once = 1;
		}
	}
	// check for level change detection type 
	else if (detection_type == LEVEL_CHANGE)
	{
		return scan_key();
	}

	return 0xFF;
}
