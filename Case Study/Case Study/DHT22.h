#ifndef DHT22_H_
#define DHT22_H_
#include <avr/io.h>
#include <stdint.h>
#define DHT_PIN PD0
void DHT22_Init(void);
uint8_t DHT22_ReadTemperature(float *temp_c); /* checksum + range validated */
#endif
