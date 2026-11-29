#include "Servo.h"
void Servo_Init(void)
{
    DDRB |= (1 << SERVO_PIN);
    /* Timer1 Fast PWM mode 14, ICR1=TOP, prescaler 8: 50Hz */
    TCCR1A = (1 << COM1A1) | (1 << WGM11);
    TCCR1B = (1 << WGM13) | (1 << WGM12) | (1 << CS11);
    ICR1 = 39999; /* 20ms at 0.5us/tick */
    OCR1A = 2000;  /* 1.0ms = 0 degrees */
}
void Servo_SetAngle(uint8_t angle)
{
    uint16_t pulse;
    if (angle > 90) angle = 90;
    pulse = 2000 + ((uint16_t)angle * 1000 / 90); /* 1ms..1.5ms */
    OCR1A = pulse;
}
