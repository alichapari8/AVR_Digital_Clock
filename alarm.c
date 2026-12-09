#include "app_config.h"

#include <stdint.h>

#include "alarm.h"

static uint8_t alarm_hour = 7;
static uint8_t alarm_minute = 30;

static uint8_t alarm_enabled = 0;
static uint8_t alarm_ringing = 0;

static uint8_t triggered_this_occurrence = 0;

void Alarm_Init()
{
	 alarm_hour = 7;
	 alarm_minute = 30;

	 alarm_enabled = 0;
	 alarm_ringing = 0;

	 triggered_this_occurrence = 0;
}

void Alarm_SetTime(uint8_t hour , uint8_t minute)
{
	if(hour < 24 && minute < 60)
	{
		 alarm_hour = hour;
		 alarm_minute = minute;
		 
		   triggered_this_occurrence = 0;
		   alarm_ringing = 0;
	}
}

void Alarm_SetEnabled(uint8_t enable)
{
	
	alarm_enabled = enable ? 1 : 0;
	
	if(!alarm_enabled)
	{
		alarm_ringing = 0;
	}
	
	triggered_this_occurrence = 0;
}

uint8_t Alarm_IsEnabled()
{
	return alarm_enabled;
}

void Alarm_Check(uint8_t hour , uint8_t minute , uint8_t second)
{
	if(hour != alarm_hour || minute != alarm_minute)
	{
		 triggered_this_occurrence = 0;
	}
	if(alarm_enabled && !triggered_this_occurrence && hour == alarm_hour && minute == alarm_minute && second == 0)
	{
		alarm_ringing =1;
		triggered_this_occurrence = 1;
	}
	
}

uint8_t Alarm_IsRinging(void)
{
	return alarm_ringing;
}


void Alarm_Stop(void)
{
	alarm_ringing = 0;
}


void Alarm_GetTime(uint8_t *hour , uint8_t *minute)
{
	*hour = alarm_hour;
	*minute = alarm_minute;
}

