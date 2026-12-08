
#include "app_config.h"
#include <avr/io.h>
#include <util/atomic.h>
#include "clock.h"



volatile uint8_t hours = 0;
volatile uint8_t minutes = 0;
volatile uint8_t seconds = 0;

void Clock_Init(void)
{
	hours = 0;
	minutes = 0;
	seconds = 0;
}

void Clock_Tick1s(void)
{
	seconds ++;
	if(seconds >= 60){
		seconds = 0;
		 minutes++;
	}
	
	if(minutes >= 60)
	{
		minutes = 0;
		hours++;
	}
	
	if(hours >= 24){
		hours = 0;
	}
	
	
	
}


void Clock_SetTime(uint8_t h , uint8_t m , uint8_t s)
{
	ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
	{
		hours = h;
		minutes = m;
		seconds = s;
	}
}


void Clock_GetTime(uint8_t *h , uint8_t *m , uint8_t *s)
{
	ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
	{
		*h = hours;
		*m = minutes;
		*s = seconds;
	}
}