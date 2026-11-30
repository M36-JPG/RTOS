#ifndef CONTROL_H
#define CONTROL_H

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    MODE_AUTO = 0,
    MODE_MANUAL = 1
} SystemMode_t;

typedef struct {
    SystemMode_t mode;
    float temp_c;
    float distance_cm;
    uint8_t fan_duty;
    uint8_t window_angle;
    bool temp_valid;
    bool dist_valid;
    bool interlock_active;
} ControlOutput_t;

void Control_Init(void);
float Control_PushTempSample(float raw_temp_c);
ControlOutput_t Control_Step(SystemMode_t mode, float calibrated_temp_c, bool temp_ok,
                             float calibrated_dist_cm, bool dist_ok);

#endif
