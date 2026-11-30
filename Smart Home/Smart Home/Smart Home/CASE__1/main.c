
#include "config.h"
#include "lcd.h"
#include "dht22.h"
#include "Ultrasonic.h"
#include "actuators.h"
#include "control.h"

static void update_lcd(const ControlOutput_t *st)
{
	lcd_set_cursor(0U, 0U);
	lcd_print((st->mode == MODE_AUTO) ? "A " : "M ");
	lcd_print("T:");
	lcd_print_float1(st->temp_c);
	lcd_print("C ");
	lcd_print("D:");
	lcd_print_int((int16_t)st->distance_cm);
	lcd_print("cm   ");

	lcd_set_cursor(1U, 0U);
	if (st->interlock_active) {
		lcd_print("LOCK F:0% W:0   ");
		} else {
		lcd_print("F:");
		lcd_print_int((int16_t)st->fan_duty);
		lcd_print("% W:");
		lcd_print_int((int16_t)st->window_angle);
		lcd_print("deg    ");
	}
}

int main(void)
{
	SystemMode_t mode = MODE_AUTO;
	uint16_t ms_counter = 2000U;
	bool last_temp_valid = true;

	lcd_init();
	dht22_init();
	Ultrasonic_Init();
	Actuators_Init();
	Control_Init();

	while (1) {
		if (Button_DebouncedPressed()) {
			mode = (mode == MODE_AUTO) ? MODE_MANUAL : MODE_AUTO;
			lcd_set_cursor(0U, 0U);
			lcd_print((mode == MODE_AUTO) ? "AUTO " : "MAN  ");
		}

		if (ms_counter >= 2000U) {
			ms_counter = 0U;

			float raw_t = 0.0f, hum = 0.0f;
			bool t_ok = dht22_read(&raw_t, &hum);
			float cal_t = t_ok ? Control_PushTempSample(raw_t) : 0.0f;

			float cal_d = 0.0f;
			bool d_ok = (Ultrasonic_ReadMedianCm(&cal_d) != 0U);

			ControlOutput_t out = Control_Step(mode, cal_t, t_ok, cal_d, d_ok);

			Fan_SetDutyPercent(out.fan_duty);
			Servo_SetAngleDeg(out.window_angle);
			Led_SetState(!t_ok);
			update_lcd(&out);
			last_temp_valid = t_ok;
			} else {
			Led_SetState(!last_temp_valid);
		}

		_delay_ms(1);
		ms_counter++;
	}
}