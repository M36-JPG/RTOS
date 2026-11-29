#ifndef SERVO_H_
#define SERVO_H_
#include <avr/io.h>
#include <stdint.h>
#define SERVO_PIN PB1 /* OC1A */
void Servo_Init(void);
void Servo_SetAngle(uint8_t angle);
#endif
