#ifndef LED_H_
#define LED_H_
#include <avr/io.h>
#define ERROR_LED PD7
void LED_Init(void);
void LED_On(void);
void LED_Off(void);
#endif
