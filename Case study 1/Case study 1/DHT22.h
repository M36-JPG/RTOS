// #ifndef DHT22_H_
// #define DHT22_H_
// #include <avr/io.h>
// #include <stdint.h>
// #define DHT_PIN PD0
// void DHT22_Init(void);
// uint8_t DHT22_ReadTemperature(float *temp_c); /* checksum + range validated */
// #endif


#ifndef DHT22_H
#define DHT22_H

#ifdef __cplusplus
extern "C" {
	#endif

	#include <stdbool.h>

	void dht22_init(void);
	bool dht22_read(float *temperature_c, float *humidity_percent);

	#ifdef __cplusplus
}
#endif
#endif


