// #define F_CPU 16000000UL
// 
// #include "DHT22.h"
// #include <util/delay.h>
// 
// static uint8_t WaitForLevel(uint8_t level)
// {
// 	uint16_t timeout = 100;
// 
// 	while (((PIND & (1 << DHT_PIN)) != 0) != level)
// 	{
// 		if (timeout == 0)
// 		{
// 			return 0;
// 		}
// 
// 		_delay_us(1);
// 		timeout--;
// 	}
// 
// 	return 1;
// }
// 
// void DHT22_Init(void)
// {
// 	DDRD &= ~(1 << DHT_PIN);
// 	PORTD |= (1 << DHT_PIN);
// }
// 
// uint8_t DHT22_ReadTemperature(float *temp_c)
// {
// 	uint8_t data[5] = {0};
// 	uint8_t i;
// 	uint8_t high_time;
// 
// 	uint16_t raw_temp;
// 	uint8_t negative;
// 
// 	/* Start Signal */
// 	DDRD |= (1 << DHT_PIN);
// 	PORTD &= ~(1 << DHT_PIN);
// 
// 	_delay_ms(2);
// 
// 	/* Release the line */
// 	PORTD |= (1 << DHT_PIN);
// 	_delay_us(30);
// 
// 	DDRD &= ~(1 << DHT_PIN);
// 	PORTD |= (1 << DHT_PIN);
// 
// 	/* Sensor Response */
// 	if (!WaitForLevel(0))
// 	return 0;
// 
// 	if (!WaitForLevel(1))
// 	return 0;
// 
// 	if (!WaitForLevel(0))
// 	return 0;
// 
// 	/* Read 40 Bits */
// 	for (i = 0; i < 40; i++)
// 	{
// 		if (!WaitForLevel(1))
// 		return 0;
// 
// 		high_time = 0;
// 
// 		while ((PIND & (1 << DHT_PIN)) && high_time < 50)
// 		{
// 			_delay_us(1);
// 			high_time++;
// 		}
// 
// 		if (high_time >= 50)
// 		return 0;
// 
// 		/* 0 = short pulse, 1 = long pulse */
// 		if (high_time > 12)
// 		{
// 			data[i / 8] |= (1 << (7 - (i % 8)));
// 		}
// 	}
// 
// 	/* Checksum */
// 	if ((uint8_t)(data[0] + data[1] + data[2] + data[3]) != data[4])
// 	return 0;
// 
// 	/* Extract Temperature */
// 	negative = data[2] & 0x80;
// 
// 	raw_temp = ((uint16_t)(data[2] & 0x7F) << 8) | data[3];
// 
// 	*temp_c = raw_temp / 10.0f;
// 
// 	if (negative)
// 	*temp_c = -*temp_c;
// 
// 	/* Valid Temperature Range */
// 	if (*temp_c < -40.0f || *temp_c > 80.0f)
// 	return 0;
// 
// 	return 1;
// }


#include "config.h"
#include "dht22.h"

static uint8_t wait_pin(uint8_t high, uint16_t timeout_us)
{
	uint8_t target = (high != 0U) ? 1U : 0U;
	while (timeout_us > 0U) {
		uint8_t state = ((DHT_PINR & (1U << DHT_BIT)) != 0U) ? 1U : 0U;
		if (state == target) {
			return 1U;
		}
		_delay_us(1);
		timeout_us--;
	}
	return 0U;
}

static uint8_t read_byte(uint8_t *ok)
{
	uint8_t i, value = 0U;
	for (i = 0U; i < 8U; i++) {
		if (!wait_pin(1U, 250U)) {
			*ok = 0U;
			return 0U;
		}
		/* DHT22 '0' bit is ~26-28 us high; '1' bit is ~70 us high */
		_delay_us(26);
		value <<= 1;
		if ((DHT_PINR & (1U << DHT_BIT)) != 0U) {
			value |= 1U;
		}
		if (!wait_pin(0U, 250U)) {
			*ok = 0U;
			return 0U;
		}
	}
	return value;
}

void dht22_init(void)
{
	DHT_DDR &= (uint8_t)~(1U << DHT_BIT);
	DHT_PORT &= (uint8_t)~(1U << DHT_BIT);
}

bool dht22_read(float *temperature_c, float *humidity_percent)
{
	uint8_t data[5], i, ok = 1U;
	uint16_t humidity, temp_raw;
	int16_t signed_temp;

	/* Pause Timer2 PWM ISR during microsecond-critical 1-wire protocol */
	uint8_t saved_timsk2 = TIMSK2;
	TIMSK2 = 0U;

	/* MCU start signal: pull low >= 18 ms, then release high for ~30 us */
	DHT_DDR |= (1U << DHT_BIT);
	DHT_PORT &= (uint8_t)~(1U << DHT_BIT);
	_delay_ms(18);
	DHT_PORT |= (1U << DHT_BIT);
	_delay_us(30);
	DHT_DDR &= (uint8_t)~(1U << DHT_BIT);
	DHT_PORT &= (uint8_t)~(1U << DHT_BIT);

	/* Sensor response: low ~80 us, high ~80 us, then low before bit 0 */
	if (!wait_pin(0U, 250U)) {
		TIMSK2 = saved_timsk2;
		return false;
	}
	if (!wait_pin(1U, 250U)) {
		TIMSK2 = saved_timsk2;
		return false;
	}
	if (!wait_pin(0U, 250U)) {
		TIMSK2 = saved_timsk2;
		return false;
	}

	for (i = 0U; i < 5U; i++) {
		data[i] = read_byte(&ok);
		if (!ok) {
			TIMSK2 = saved_timsk2;
			return false;
		}
	}

	TIMSK2 = saved_timsk2;

	if ((uint8_t)(data[0] + data[1] + data[2] + data[3]) != data[4]) {
		return false;
	}

	humidity = ((uint16_t)data[0] << 8) | data[1];
	temp_raw = ((uint16_t)(data[2] & 0x7FU) << 8) | data[3];
	signed_temp = (int16_t)temp_raw;
	if ((data[2] & 0x80U) != 0U) {
		signed_temp = (int16_t)(-signed_temp);
	}

	*humidity_percent = (float)humidity / 10.0f;
	*temperature_c = (float)signed_temp / 10.0f;

	if (*temperature_c < -40.0f || *temperature_c > 80.0f) {
		return false;
	}
	if (*humidity_percent < 0.0f || *humidity_percent > 100.0f) {
		return false;
	}
	return true;
}