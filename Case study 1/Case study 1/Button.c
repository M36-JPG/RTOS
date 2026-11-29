#include "Button.h"
void Button_Init(void)
{
    DDRD &= ~(1 << BUTTON_PIN);
    PORTD |= (1 << BUTTON_PIN); /* internal pull-up */
}
uint8_t Button_Update(void)
{
    static uint8_t stable_state = 1;
    static uint8_t last_sample = 1;
    static uint8_t stable_ms = 0;
    uint8_t sample = (PIND & (1 << BUTTON_PIN)) ? 1 : 0;
    if (sample != last_sample) { last_sample = sample; stable_ms = 0; }
    else if (stable_ms < 20) { stable_ms++; }
    if (stable_ms >= 20 && sample != stable_state) {
        stable_state = sample;
        if (stable_state == 0) return 1; /* pressed edge only */
    }
    return 0;
}
