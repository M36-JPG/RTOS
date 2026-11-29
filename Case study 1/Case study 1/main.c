#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>

#include "LCD.h"
#include "Button.h"
#include "Ultrasonic.h"
#include "DHT22.h"
#include "PWM.h"
#include "Servo.h"
#include "LED.h"

#define SAFE_DISTANCE 15.0f

int main(void)
{
	uint8_t manual = 0;
	uint8_t band = 0;
	uint8_t fan = 0, angle = 0;
	uint8_t temp_ok, distance_ok;
	uint8_t i, index = 0, count = 0;
	uint16_t ms = 0;

	float temp_raw, humidity_raw;
	float temp_corrected = 0;
	float temp_samples[4] = {0, 0, 0, 0};
	float temp_sum = 0, distance = 0, last_distance = 0;

	uint8_t have_temp = 0, have_distance = 0;

	/* Initialize Drivers */
	LCD_Init();
	Button_Init();
	Ultrasonic_Init();

	dht22_init();

	PWM_Init();
	Servo_Init();
	LED_Init();

	PWM_SetPercent(0);
	Servo_SetAngle(0);

	LCD_Clear();
	LCD_SetCursor(0, 0);
	LCD_String("Smart House");
	_delay_ms(1000);
	LCD_Clear();

	while (1)
	{
		/* Button: AUTO / MANUAL */
		if (Button_Update())
		manual = !manual;

		/* Every 2 seconds */
		if (ms >= 2000)
		{
			ms = 0;

			/* Read Temperature and Humidity */

			temp_ok = dht22_read(&temp_raw, &humidity_raw);

			if (temp_ok)
			{
				temp_samples[index] = temp_raw;
				index = (index + 1) % 4;

				if (count < 4)
				count++;

				temp_sum = 0;

				for (i = 0; i < count; i++)
				temp_sum += temp_samples[i];

				temp_corrected = (temp_sum / count) + 1.5f;

				have_temp = 1;
				LED_Off();
			}
			else
			{
				LED_On();
			}

			/* Read Distance */
			distance_ok = Ultrasonic_ReadMedianCm(&distance);

			if (distance_ok)
			{
				last_distance = distance;
				have_distance = 1;
			}
			else
			{
				distance = last_distance;
			}

			/* Safety Interlock */
			if (!have_distance || distance < SAFE_DISTANCE)
			{
				fan = 0;
				angle = 0;
			}

			/* Manual Mode */
			else if (manual)
			{
				fan = 60;
				angle = 45;
			}

			/* Auto Mode */
			else if (have_temp)
			{
				/* Increase band */
				if (band < 1 && temp_corrected >= 28)
				band = 1;

				if (band < 2 && temp_corrected >= 30)
				band = 2;

				if (band < 3 && temp_corrected >= 33)
				band = 3;

				/* Decrease band with hysteresis */
				if (band == 3 && temp_corrected < 32.5)
				{
					band = 2;
				}
				else if (band == 2 && temp_corrected < 29.5)
				{
					band = 1;
				}
				else if (band == 1 && temp_corrected < 27.5)
				{
					band = 0;
				}

				/* Fan and Window */
				if (band == 0)
				{
					fan = 0;
					angle = 0;
				}
				else if (band == 1)
				{
					fan = 30;
					angle = 30;
				}
				else if (band == 2)
				{
					fan = 60;
					angle = 60;
				}
				else
				{
					fan = 90;
					angle = 90;
				}
			}
			else
			{
				fan = 0;
				angle = 0;
			}

			/* Apply Outputs */
			PWM_SetPercent(fan);
			Servo_SetAngle(angle);

			/* Display Temperature and Distance */
			LCD_SetCursor(0, 0);

			LCD_String("T:");

			if (have_temp)
			LCD_Number((int16_t)temp_corrected);
			else
			LCD_String("--");

			LCD_String("C D:");

			if (have_distance)
			LCD_Number((uint16_t)distance);
			else
			LCD_String("--");

			LCD_String("cm   ");

			/* Display Mode and Outputs */
			LCD_SetCursor(1, 0);

			if (manual)
			LCD_String("MAN ");
			else
			LCD_String("AUTO");

			LCD_String(" F:");
			LCD_Number(fan);
			LCD_String(" W:");
			LCD_Number(angle);
			LCD_String("   ");
		}

		_delay_ms(1);
		ms++;
	}
}
