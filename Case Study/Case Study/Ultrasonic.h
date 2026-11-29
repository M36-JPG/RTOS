#ifndef ULTRASONIC_H_
#define ULTRASONIC_H_
#include <avr/io.h>
#include <stdint.h>
#define US_TRIG PD2
#define US_ECHO PD3
void Ultrasonic_Init(void);
uint8_t Ultrasonic_ReadMedianCm(float *corrected_cm); /* 1=valid, 0=invalid */
#endif
