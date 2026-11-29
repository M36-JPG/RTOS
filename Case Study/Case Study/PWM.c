#include "PWM.h"
void PWM_Init(void)
{
    DDRD |= (1 << FAN_PWM_PIN);
    /* Timer0 Fast PWM, non-inverting OC0A; 16MHz/(64*256)=976.6Hz */
    TCCR0A = (1 << COM0A1) | (1 << WGM01) | (1 << WGM00);
    TCCR0B = (1 << CS01) | (1 << CS00);
    OCR0A = 0;
}
void PWM_SetPercent(uint8_t percent)
{
    if (percent > 100) percent = 100;
    OCR0A = (uint8_t)(((uint16_t)percent * 255) / 100);
}
