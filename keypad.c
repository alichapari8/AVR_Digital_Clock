
#include "app_config.h"
#include <avr/io.h>
#include <util/delay.h>
#include "Keypad.h"

static const char keypd_map[4][4]=
{
	
	{'1', '2', '3', 'A'},
	{'4', '5', '6', 'B'},
	{'7', '8', '9', 'C'},
	{'*', '0', '#', 'D'}
	
	
	};
	
	void Keypad_Init(void)
	{
		// PA0 - PA3 output
		// PA4 - PA7 Input
		
		DDRA = 0x0F;
		
		// enable pullup on PA4 - PA7
		// set all rows High
		PORTA = 0xFF;
		
	}
	
	static char Keypad_ScanRaw(void)
	{
		uint8_t row;
		uint8_t col;
		for(row = 0 ; row < 4 ; row++)
		{
			//Activate current row
			PORTA = 0xF0 | (0x0F & ~(1 << row));
			_delay_ms(5);
			
			for(col = 0  ; col < 4 ; col++)
			{
				if(!(PINA &(1<<(col + 4)))){
					return keypd_map[row][col];
				}
			}
		}
		return 0;
	}
	
	char Keypad_GetKey()
	{
		char key;
		
		key = Keypad_ScanRaw();
		
		if(key != 0)
		{
			_delay_ms(20);
			if(Keypad_ScanRaw() == key)
			{
				// wait for key release
				while(Keypad_ScanRaw() != 0)
				{
				}
				_delay_ms(20);
				return key;
			}
		}
		return 0;
	}