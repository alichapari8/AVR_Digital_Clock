/*
 * clock.h
 *
 * Created: 12/7/2026 7:02:58 PM
 *  Author: HP
 */ 


#ifndef CLOCK_H_
#define CLOCK_H_ 

#include <stdint.h>

void Clock_Init(void);
void Clock_Tick1s(void);

void Clock_SetTime(uint8_t h , uint8_t m , uint8_t s);
void Clock_GetTime(uint8_t *h , uint8_t *m , uint8_t *s);




#endif /* CLOCK_H_ */