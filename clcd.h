/*
 Name: Shaik Shareen Shareef
 Date: 03-12-2024
 Description: Header file for defining macros, constants, and function declarations for controlling a Character LCD (CLCD).
 */

#ifndef CLCD_H
#define CLCD_H

// Port and control pin definitions
#define CLCD_PORT            PORTD         // Port connected to CLCD data lines
#define CLCD_EN              RC2           // Enable pin for CLCD
#define CLCD_RS              RC1           // Register select pin for CLCD
#define CLCD_RW              RC0           // Read/Write pin for CLCD
#define CLCD_BUSY            RD7           // Busy flag for CLCD
#define PORT_DIR             TRISD7        // Direction control for CLCD port

// Logic levels
#define HI                   1             // High logic level
#define LO                   0             // Low logic level

// Port directions
#define INPUT                0xFF          // Configure port as input
#define OUTPUT               0x00          // Configure port as output

// Command types
#define DATA_COMMAND         1             // Data register command
#define INSTRUCTION_COMMAND  0             // Instruction register command

// Frequency for delay calculations
#define _XTAL_FREQ           20000000      // Oscillator frequency in Hz

// Macros for CLCD line addresses
#define LINE1(x)             (0x80 + (x))  // Address for line 1 starting position
#define LINE2(x)             (0xC0 + (x))  // Address for line 2 starting position

// CLCD command macros
#define TWO_LINE_5x8_MATRIX_8_BIT  clcd_write(0x38, INSTRUCTION_COMMAND) // 2-line, 5x8 matrix in 8-bit mode
#define CLEAR_DISP_SCREEN          clcd_write(0x01, INSTRUCTION_COMMAND) // Clear display screen
#define CURSOR_HOME                clcd_write(0x02, INSTRUCTION_COMMAND) // Move cursor to home position
#define DISP_ON_AND_CURSOR_OFF     clcd_write(0x0C, INSTRUCTION_COMMAND) // Turn display on, cursor off
#define EIGHT_BIT_MODE             0x33                                 // 8-bit mode initialization command

// Function prototypes
void init_clcd(void);

void clcd_print(const unsigned char *data, unsigned char addr);

void clcd_putch(const unsigned char data, unsigned char addr);

void clcd_write(unsigned char bit_values, unsigned char control_bit);

#endif	/* CLCD_H */
