
#ifndef LCD_DEFINITIONS_H
#define LCD_DEFINITIONS_H

#define LCD_IO_MODE 1

#define LCD_LINES       2
#define LCD_DISP_LENGTH 16

// LCD Data Pins
#define LCD_DATA0_PORT PORTB
#define LCD_DATA1_PORT PORTB
#define LCD_DATA2_PORT PORTB
#define LCD_DATA3_PORT PORTB

#define LCD_DATA0_PIN 0
#define LCD_DATA1_PIN 1
#define LCD_DATA2_PIN 2
#define LCD_DATA3_PIN 3

// LCD Control Pins
#define LCD_RS_PORT PORTD
#define LCD_RS_PIN  0

#define LCD_E_PORT PORTD
#define LCD_E_PIN  1

#define LCD_RW_PORT PORTD
#define LCD_RW_PIN  2

#endif
