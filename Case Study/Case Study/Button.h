#ifndef BUTTON_H_
#define BUTTON_H_
#include <avr/io.h>
#include <stdint.h>
#define BUTTON_PIN PD4
void Button_Init(void);
uint8_t Button_Update(void); /* call about once per millisecond; returns 1 on one press */
#endif
