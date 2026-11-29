#ifndef PWM_H_
#define PWM_H_
#include <avr/io.h>
#include <stdint.h>
#define FAN_PWM_PIN PD6 /* OC0A */
void PWM_Init(void);
void PWM_SetPercent(uint8_t percent);
#endif
