#include "control.h"

static float temp_buf[4] = {0.0f, 0.0f, 0.0f, 0.0f};
static uint8_t temp_idx = 0U;
static uint8_t temp_count = 0U;

static float last_valid_temp_c = 25.0f;
static float last_valid_dist_cm = 100.0f;
static uint8_t current_band = 0U;

void Control_Init(void)
{
    temp_idx = 0U;
    temp_count = 0U;
    last_valid_temp_c = 25.0f;
    last_valid_dist_cm = 100.0f;
    current_band = 0U;
}

float Control_PushTempSample(float raw_temp_c)
{
    temp_buf[temp_idx] = raw_temp_c;
    temp_idx = (uint8_t)((temp_idx + 1U) % 4U);
    if (temp_count < 4U) {
        temp_count++;
    }

    float sum = 0.0f;
    for (uint8_t i = 0U; i < temp_count; i++) {
        sum += temp_buf[i];
    }
    float filtered = sum / (float)temp_count;
    return filtered + 1.5f;
}

static uint8_t update_band_with_hysteresis(float t, uint8_t band)
{
    if (band == 0U) {
        if (t >= 33.0f) return 3U;
        if (t >= 30.0f) return 2U;
        if (t >= 28.0f) return 1U;
        return 0U;
    } else if (band == 1U) {
        if (t >= 33.0f) return 3U;
        if (t >= 30.0f) return 2U;
        if (t < 27.5f)  return 0U;
        return 1U;
    } else if (band == 2U) {
        if (t >= 33.0f) return 3U;
        if (t < 29.5f)  return 1U;
        return 2U;
    } else {
        if (t < 32.5f)  return 2U;
        return 3U;
    }
}

ControlOutput_t Control_Step(SystemMode_t mode, float calibrated_temp_c, bool temp_ok,
                             float calibrated_dist_cm, bool dist_ok)
{
    ControlOutput_t out;
    out.mode = mode;
    out.temp_valid = temp_ok;
    out.dist_valid = dist_ok;

    if (temp_ok) {
        last_valid_temp_c = calibrated_temp_c;
    }
    if (dist_ok) {
        last_valid_dist_cm = calibrated_dist_cm;
    }

    out.temp_c = last_valid_temp_c;
    out.distance_cm = last_valid_dist_cm;

    if (mode == MODE_MANUAL) {
        out.fan_duty = 60U;
        out.window_angle = 45U;
    } else {
        current_band = update_band_with_hysteresis(out.temp_c, current_band);
        switch (current_band) {
            case 0U: out.fan_duty = 0U;  out.window_angle = 0U;  break;
            case 1U: out.fan_duty = 30U; out.window_angle = 30U; break;
            case 2U: out.fan_duty = 60U; out.window_angle = 60U; break;
            default: out.fan_duty = 90U; out.window_angle = 90U; break;
        }
    }

    if (out.distance_cm < 15.0f) {
        out.fan_duty = 0U;
        out.window_angle = 0U;
        out.interlock_active = true;
    } else {
        out.interlock_active = false;
    }

    return out;
}
