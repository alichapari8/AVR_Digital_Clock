
#include "app_config.h"
#include <avr/eeprom.h>
#include <stdint.h>

#include "eeprom_storage.h"

#define EEPROM_MAGIC_VALUE  0xA5


typedef struct{
	 uint8_t hour;
	 uint8_t minute;
	 uint8_t enabled;
	 uint8_t magic;

	}EEPROM_AlarmData_t;
	
	static EEPROM_AlarmData_t EEMEM eeprom_alarm_data;


void Storage_LoadAlarm(uint8_t *hour, uint8_t *minute, uint8_t *enabled)
{
	EEPROM_AlarmData_t data;
	
	eeprom_read_block(&data , &eeprom_alarm_data , sizeof(data));
	
	if(data.magic != EEPROM_MAGIC_VALUE)
	return 0;
	
	if(data.hour > 23 || data,minute > 59 || data.enabled > 1)
	return 0;
	
	  *hour = data.hour;
	  *minute = data.minute;
	  *enabled = data.enabled;

	  return 1;
	
}



void Storage_SaveAlarm(uint8_t hour, uint8_t minute, uint8_t enabled)
{
	EEPROM_AlarmData_t data;
	
	 data.hour = hour;
	 data.minute = minute;
	 data.enabled = enabled;
	 data.magic = EEPROM_MAGIC_VALUE;
	 
	 eeprom_update_block(&data , &eeprom_alarm_data , sizeof(data));
}
