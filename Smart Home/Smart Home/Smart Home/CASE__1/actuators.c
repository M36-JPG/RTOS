#include "config.h"
#include "actuators.h"

void Actuators_Init(void)
{
    /* Fan PWM: Timer0 Fast PWM on OC0A (PD6), Prescaler 64 -> ~976.5 Hz */
    FAN_DDR |= (1U << FAN_BIT);
    TCCR0A = (1U << COM0A1) | (1U << WGM01) | (1U << WGM00);
    TCCR0B = (1U << CS01) | (1U << CS00);
    OCR0A = 0U;

    /* Servo PWM: Timer1 Fast PWM Mode 14 (ICR1=TOP) on OC1A (PB1), Prescaler 8 -> 50 Hz */
    SERVO_DDR |= (1U << SERVO_BIT);
    TCCR1A = (1U << COM1A1) | (1U << WGM11);
    TCCR1B = (1U << WGM13) | (1U << WGM12) | (1U << CS11);
    ICR1 = 39999U;
    Servo_SetAngleDeg(0U);

    /* Button with pull-up */
    BTN_DDR &= (uint8_t)~(1U << BTN_BIT);
    BTN_PORT |= (1U << BTN_BIT);

    /* LED output */
    LED_DDR |= (1U << LED_BIT);
    LED_PORT &= (uint8_t)~(1U << LED_BIT);
}

void Servo_SetAngleDeg(uint8_t angle_deg)
{
    if (angle_deg > 90U) {
        angle_deg = 90U;
    }
    /* 1.0 ms (2000 ticks) at 0 deg -> 1.5 ms (3000 ticks) at 90 deg */
    uint16_t ticks = 2000U + (((uint32_t)angle_deg * 1000U) / 90U);
    OCR1A = ticks;
}

void Fan_SetDutyPercent(uint8_t duty_percent)
{
    if (duty_percent > 100U) {
        duty_percent = 100U;
    }
    uint16_t ocr = ((uint16_t)duty_percent * 255U) / 100U;
    OCR0A = (uint8_t)ocr;
}

void Led_SetState(bool on)
{
    if (on) {
        LED_PORT |= (1U << LED_BIT);
    } else {
        LED_PORT &= (uint8_t)~(1U << LED_BIT);
    }
}

bool Button_DebouncedPressed(void)
{
    static uint8_t stable_state = 1U;
    static uint8_t last_raw = 1U;
    static uint8_t stable_ms = 0U;

    uint8_t raw = ((BTN_PINR & (1U << BTN_BIT)) != 0U) ? 1U : 0U;
    if (raw == last_raw) {
        if (stable_ms < 20U) {
            stable_ms++;
        }
        if (stable_ms >= 20U && stable_state != raw) {
            stable_state = raw;
            if (stable_state == 0U) {
                return true;
            }
        }
    } else {
        last_raw = raw;
        stable_ms = 0U;
    }
    return false;
}
