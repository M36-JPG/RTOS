#include "LED.h"
void LED_Init(void) { DDRD |= (1 << ERROR_LED); PORTD &= ~(1 << ERROR_LED); }
void LED_On(void) { PORTD |= (1 << ERROR_LED); }
void LED_Off(void) { PORTD &= ~(1 << ERROR_LED); }
