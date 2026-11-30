#include "config.h"
#include "Ultrasonic.h"

#define US_TIMEOUT_TICKS 60000UL

static uint8_t pulse_ticks(uint8_t wait_level, uint32_t *ticks)
{
    uint32_t elapsed;
    uint16_t overflows = 0;
    TCCR2A = 0; TCCR2B = 0; TCNT2 = 0; TIFR2 = (1 << TOV2);
    TCCR2B = (1 << CS21);
    while (((PIND & (1 << US_ECHO)) ? 1 : 0) == wait_level) {
        if (TIFR2 & (1 << TOV2)) { TIFR2 = (1 << TOV2); overflows++; }
        elapsed = (uint32_t)overflows * 256UL + TCNT2;
        if (elapsed >= US_TIMEOUT_TICKS) { TCCR2B = 0; return 0; }
    }
    overflows = 0; TCNT2 = 0; TIFR2 = (1 << TOV2);
    while (((PIND & (1 << US_ECHO)) ? 1 : 0) != wait_level) {
        if (TIFR2 & (1 << TOV2)) { TIFR2 = (1 << TOV2); overflows++; }
        elapsed = (uint32_t)overflows * 256UL + TCNT2;
        if (elapsed >= US_TIMEOUT_TICKS) { TCCR2B = 0; return 0; }
    }
    *ticks = (uint32_t)overflows * 256UL + TCNT2;
    TCCR2B = 0;
    return 1;
}

static uint8_t read_raw_cm(float *cm)
{
    uint32_t ticks;
    PORTD &= ~(1 << US_TRIG); _delay_us(2);
    PORTD |= (1 << US_TRIG); _delay_us(10);
    PORTD &= ~(1 << US_TRIG);
    if (!pulse_ticks(0, &ticks)) return 0;
    *cm = ((float)ticks / 2.0f) / 58.0f;
    return 1;
}

void Ultrasonic_Init(void)
{
    DDRD |= (1 << US_TRIG); DDRD &= ~(1 << US_ECHO);
    PORTD &= ~(1 << US_TRIG);
    TCCR2A = 0; TCCR2B = 0; TCNT2 = 0;
}

uint8_t Ultrasonic_ReadMedianCm(float *corrected_cm)
{
    float values[5], temp;
    uint8_t i, j;
    for (i = 0; i < 5; i++) {
        if (!read_raw_cm(&values[i])) return 0;
        if (values[i] > 400.0f) return 0;
        _delay_ms(60);
    }
    for (i = 0; i < 5; i++) {
        for (j = i + 1; j < 5; j++) {
            if (values[j] < values[i]) {
                temp = values[i];
                values[i] = values[j];
                values[j] = temp;
            }
        }
    }
    *corrected_cm = values[2] - 1.5f;
    if (*corrected_cm < 0.0f) *corrected_cm = 0.0f;
    return 1;
}
