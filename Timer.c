
#include "app_config.h"
#include <avr/io.h>
#include <avr/interrupt.h>
#include "timer.h"
#include "clock.h"


void Timer1_Init(void)
{
	//stop Timer1
	TCCR1A = 0;
	TCCR1B = 0;
	
	// Reset counter
	TCNT1 = 0;
	
	// CTC mode
	TCCR1B |= (1 << WGM12);
	
	// 1 second compare value at 1MHz , prescale 64
	OCR1A = 15624;
	
	// Enable Timer1 Compare Match A Interrupt
	TIMSK |= (1 << OCIE1A);
	
	// clear pending compare flag
	TIFR = (1 << OCF1A);
	
	//strat Timer1 with prescale 64
	TCCR1B |= ( 1<< CS11) | (1 << CS10);
}

ISR(TIMER0_COMP_vect)
{
	Clock_Tick1s();
}