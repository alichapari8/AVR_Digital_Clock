
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <stdint.h>

#include "timer.h"
#include "clock.h"
#include "Keypad.h"
#include "lcd.h"
#include "alarm.h"

static uint8_t setting_mode = 0;

static char time_input[6];
static uint8_t input_index = 0;

static uint8_t display_hours;
static uint8_t display_minutes;
static uint8_t display_seconds;


//--------------------------------------
// Display Current Time
//--------------------------------------

static void DisplayCurrentTime(void)
{
	lcd_gotoxy(0, 0);
	lcd_puts("Time: ");

	lcd_putc('0' + display_hours / 10);
	lcd_putc('0' + display_hours % 10);
	lcd_putc(':');

	lcd_putc('0' + display_minutes / 10);
	lcd_putc('0' + display_minutes % 10);
	lcd_putc(':');

	lcd_putc('0' + display_seconds / 10);
	lcd_putc('0' + display_seconds % 10);
}


//--------------------------------------
// Display Setting Time
//--------------------------------------

static void DisplaySettingTime(void)
{
	uint8_t i;

	lcd_gotoxy(0, 0);
	lcd_puts("Set: ");

	for(i = 0; i < 6; i++)
	{
		lcd_putc(time_input[i]);

		if(i == 1 || i == 3)
		{
			lcd_putc(':');
		}
	}

	lcd_gotoxy(0, 1);
	lcd_puts("#=OK   *=Clear D=no");
}


//--------------------------------------
// Process Keypad
//--------------------------------------

static void ProcessKey(char key)
{
	uint8_t h, m, s;

	if(key == 0)
	return;

	// Enter time setting mode
	if(key == 'A' && setting_mode == 0)
	{
		setting_mode = 1;
		input_index = 0;

		for(uint8_t i = 0; i < 6; i++)
		{
			time_input[i] = '_';
		}

		return;
	}

	if(setting_mode == 0)
	return;

	// Cancel setting
	if(key == 'D')
	{
		setting_mode = 0;
		input_index = 0;
		return;
	}

	// Clear entered digits
	if(key == '*')
	{
		input_index = 0;

		for(uint8_t i = 0; i < 6; i++)
		{
			time_input[i] = '_';
		}

		return;
	}

	// Receive six digits
	if(key >= '0' && key <= '9')
	{
		if(input_index < 6)
		{
			time_input[input_index] = key;
			input_index++;
		}

		return;
	}

	// Confirm entered time
	if(key == '#' && input_index == 6)
	{
		h = (time_input[0] - '0') * 10 +
		(time_input[1] - '0');

		m = (time_input[2] - '0') * 10 +
		(time_input[3] - '0');

		s = (time_input[4] - '0') * 10 +
		(time_input[5] - '0');

		if(h < 24 && m < 60 && s < 60)
		{
			Clock_SetTime(h, m, s);

			setting_mode = 0;
			input_index = 0;
		}
	}
}


//--------------------------------------
// Main
//--------------------------------------

int main(void)
{
	char key;

	// Initialize clock
	Clock_Init();

	// Initialize keypad
	Keypad_Init();

	// Initialize LCD
	lcd_init(LCD_DISP_ON);
	lcd_clrscr();

	// Initialize timer
	Timer1_Init();

	// Initialize alarm and restore EEPROM settings
	Alarm_Init();

	// Enable global interrupts
	sei();

	while(1)
	{
		key = Keypad_GetKey();

		ProcessKey(key);

		if(setting_mode)
		{
			DisplaySettingTime();
		}
		else
		{
			Clock_GetTime(
			&display_hours,
			&display_minutes,
			&display_seconds
			);

			DisplayCurrentTime();

			lcd_gotoxy(0, 1);
			lcd_puts("A: Set Clock    ");
		}

		_delay_ms(50);
	}
}
