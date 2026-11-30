#include "config.h"
#include "dht22.h"
#include <avr/interrupt.h>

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
		if (!wait_pin(1U, 300U)) {
			*ok = 0U;
			return 0U;
		}
		/* DHT22 '0' bit is ~26-28 us high; '1' bit is ~70 us high */
		_delay_us(35);
		value <<= 1;
		if ((DHT_PINR & (1U << DHT_BIT)) != 0U) {
			value |= 1U;
		}
		if (!wait_pin(0U, 300U)) {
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

	uint8_t saved_timsk0 = TIMSK0;
	uint8_t saved_sreg = SREG;
	TIMSK0 = 0U;

	/* MCU start signal: pull low >= 18 ms, then release high for ~30 us */
	DHT_DDR |= (1U << DHT_BIT);
	DHT_PORT &= (uint8_t)~(1U << DHT_BIT);
	_delay_ms(18);

	cli();
	DHT_PORT |= (1U << DHT_BIT);
	_delay_us(30);
	DHT_DDR &= (uint8_t)~(1U << DHT_BIT);
	DHT_PORT &= (uint8_t)~(1U << DHT_BIT);

	/* Sensor response: low ~80 us, high ~80 us, then low before bit 0 */
	if (!wait_pin(0U, 300U)) {
		SREG = saved_sreg;
		TIMSK0 = saved_timsk0;
		return false;
	}
	if (!wait_pin(1U, 300U)) {
		SREG = saved_sreg;
		TIMSK0 = saved_timsk0;
		return false;
	}
	if (!wait_pin(0U, 300U)) {
		SREG = saved_sreg;
		TIMSK0 = saved_timsk0;
		return false;
	}

	for (i = 0U; i < 5U; i++) {
		data[i] = read_byte(&ok);
		if (!ok) {
			SREG = saved_sreg;
			TIMSK0 = saved_timsk0;
			return false;
		}
	}

	SREG = saved_sreg;
	TIMSK0 = saved_timsk0;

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