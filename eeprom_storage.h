
#ifndef EEPROM_STORAGE_H_
#define EEPROM_STORAGE_H_

#include <stdint.h>

uint8_t Storage_LoadAlarm(uint8_t *hour,
uint8_t *minute,
uint8_t *enabled);

void Storage_SaveAlarm(uint8_t hour,
uint8_t minute,
uint8_t enabled);

#endif
