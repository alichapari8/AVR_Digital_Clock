#include "app_config.h"
#include <avr/io.h>

#include "buzzer.h"

#define BUZZER_PIN PD7


void Buzzer_Init()
{
	DDRD |= (1 << BUZZER_PIN);
	
	Buzzer_Off();
}

void Buzzer_On()
{
	PORTD |= (1 << BUZZER_PIN);
}

void Buzzer_Off()
{
	PORTD &= ~(1 << BUZZER_PIN);
}