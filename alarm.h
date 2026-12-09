/*
 * alarm.h
 *
 * Created: 12/9/2026 11:08:27 AM
 *  Author: HP
 */ 


#ifndef ALARM_H_
#define ALARM_H_

#include <stdint.h>

void Alarm_Init(void);

void Alarm_SetTime(uint8_t hour , uint8_t minute);

void Alarm_SetEnabled(uint8_t enable);

uint8_t Alarm_IsEnabled(void);

void Alarm_Check(uint8_t hour , uint8_t minute , uint8_t second);

uint8_t Alarm_IsRinging(void);

void Alarm_Stop(void);

void Alarm_GetTime(uint8_t *hour , uint8_t *minute);

#endif /* ALARM_H_ */