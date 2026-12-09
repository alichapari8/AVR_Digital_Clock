#include "app_config.h"

#include <stdint.h>

#include "alarm.h"
#include "eeprom_storage.h"

// Default alarm settings
#define DEFAULT_ALARM_HOUR       7
#define DEFAULT_ALARM_MINUTE     30
#define DEFAULT_ALARM_ENABLED    0

static uint8_t alarm_hour = DEFAULT_ALARM_HOUR;
static uint8_t alarm_minute = DEFAULT_ALARM_MINUTE;

static uint8_t alarm_enabled = DEFAULT_ALARM_ENABLED;
static uint8_t alarm_ringing = 0;

static uint8_t triggered_this_occurrence = 0;

void Alarm_Init()
{
	
	 alarm_ringing = 0;

	 triggered_this_occurrence = 0;
	 
	 if(Storage_LoadAlarm(&alarm_hour , &alarm_minute , &alarm_enabled))
	 {
		 
	 }
	 
	 else{
		  // EEPROM data is invalid
		  alarm_hour = DEFAULT_ALARM_HOUR;
		  alarm_minute = DEFAULT_ALARM_MINUTE;
		  alarm_enabled = DEFAULT_ALARM_ENABLED;
		  
		  //save default
		  Storage_SaveAlarm(alarm_hour , alarm_minute , alarm_enabled);
	 }
}

void Alarm_SetTime(uint8_t hour , uint8_t minute)
{
	if(hour < 24 && minute < 60)
	{
		 alarm_hour = hour;
		 alarm_minute = minute;
		 
		   triggered_this_occurrence = 0;
		   alarm_ringing = 0;
		   
		   //save new settings
		   Storage_SaveAlarm(alarm_hour , alarm_minute , alarm_enabled);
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
	Storage_SaveAlarm(alarm_hour , alarm_minute , alarm_enabled);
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

