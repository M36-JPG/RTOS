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
