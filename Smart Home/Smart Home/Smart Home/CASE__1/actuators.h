#ifndef ACTUATORS_H
#define ACTUATORS_H

#include <stdint.h>
#include <stdbool.h>

void Actuators_Init(void);
void Servo_SetAngleDeg(uint8_t angle_deg);
void Fan_SetDutyPercent(uint8_t duty_percent);
void Led_SetState(bool on);
bool Button_DebouncedPressed(void);

#endif
