#define F_CPU 16000000UL
#include "DHT22.h"
#include <util/delay.h>
static uint8_t wait_level(uint8_t level, uint16_t timeout_us)
{
    while (((PIND & (1 << DHT_PIN)) ? 1 : 0) == level && timeout_us) { _delay_us(1); timeout_us--; }
    return timeout_us != 0;
}
void DHT22_Init(void)
{
    DDRD &= ~(1 << DHT_PIN); PORTD |= (1 << DHT_PIN); /* input with pull-up */
}
uint8_t DHT22_ReadTemperature(float *temp_c)
{
    uint8_t data[5]={0,0,0,0,0}, i, j, high_time;
    uint16_t raw_temp;
    /* Start signal */
    DDRD |= (1 << DHT_PIN); PORTD &= ~(1 << DHT_PIN); _delay_ms(1);
    PORTD |= (1 << DHT_PIN); _delay_us(30); DDRD &= ~(1 << DHT_PIN); PORTD |= (1 << DHT_PIN);
    /* Response: sensor pulls low, high, then data starts with low */
    if (!wait_level(1, 100)) return 0; /* response low */
    if (!wait_level(0, 100)) return 0; /* response high */
    if (!wait_level(1, 100)) return 0; /* data-start low */
    for (i=0; i<40; i++) {
        if (i > 0 && !wait_level(1, 100)) return 0; /* next bit low */
        if (!wait_level(0, 100)) return 0; /* bit high begins */
        high_time=0;
        while ((PIND & (1 << DHT_PIN)) && high_time < 100) { _delay_us(1); high_time++; }
        if (high_time >= 100) return 0;
        if (high_time > 40) data[i/8] |= (1 << (7-(i%8)));
    }
    if ((uint8_t)(data[0]+data[1]+data[2]+data[3]) != data[4]) return 0;
    raw_temp = ((uint16_t)(data[2] & 0x7F) << 8) | data[3];
    *temp_c = raw_temp / 10.0f;
    if (data[2] & 0x80) *temp_c = -*temp_c;
    if (*temp_c < -40.0f || *temp_c > 80.0f) return 0;
    return 1;
}
