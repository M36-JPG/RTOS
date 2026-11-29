#ifndef CONFIG_H
#define CONFIG_H

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#ifdef __cplusplus
extern "C" {
#endif

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#include <stdbool.h>

/* ATmega328P pin map matching Proteus schematic:
   PD2: fan PWM (via Timer2 1 kHz duty generator)
   PD3: mode button, active LOW (internal pull-up)
   PD5: ultrasonic trigger
   PD6: ultrasonic echo
   PD7: DHT22 data (external 4.7k pull-up)
   PB1 (OC1A): servo PWM (50 Hz, 1.0 ms @ 0 deg to 1.5 ms @ 90 deg)
   PB5: status LED (ON on invalid DHT22 reading)
*/
#define FAN_DDR      DDRD
#define FAN_PORT     PORTD
#define FAN_BIT      PD2

#define BUTTON_DDR   DDRD
#define BUTTON_PORT  PORTD
#define BUTTON_PINR  PIND
#define BUTTON_BIT   PD3

#define US_TRIG_DDR  DDRD
#define US_TRIG_PORT PORTD
#define US_TRIG_BIT  PD5
#define US_ECHO_DDR  DDRD
#define US_ECHO_PORT PORTD
#define US_ECHO_PINR PIND
#define US_ECHO_BIT  PD6

#define DHT_DDR      DDRD
#define DHT_PORT     PORTD
#define DHT_PINR     PIND
#define DHT_BIT      PD0

#define SERVO_DDR    DDRB
#define SERVO_BIT    PB1

#define LED_DDR      DDRB
#define LED_PORT     PORTB
#define LED_BIT      PB5

#define CONTROL_PERIOD_MS       2000U
#define BUTTON_DEBOUNCE_MS      20U
#define ULTRASONIC_TIMEOUT_US   30000UL
#define ULTRASONIC_SAMPLES      5U
#define TEMP_AVG_SAMPLES        4U

#define DISTANCE_OFFSET_CM      1.5f
#define TEMP_OFFSET_C           1.5f
#define INTERLOCK_DISTANCE_CM   15.0f

#define TEMP_BAND_1             28.0f
#define TEMP_BAND_2             30.0f
#define TEMP_BAND_3             33.0f
#define TEMP_HYSTERESIS         0.5f

#ifdef __cplusplus
}
#endif
#endif
