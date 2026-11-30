#ifndef CONFIG_H
#define CONFIG_H

#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>
#include <stdbool.h>

/* DHT22 Pin on PB0 */
#define DHT_DDR   DDRB
#define DHT_PORT  PORTB
#define DHT_PINR  PINB
#define DHT_BIT   PB0

/* Ultrasonic Pins */
#define US_TRIG PD2
#define US_ECHO PD3

/* Button (active-low with internal pull-up) on PD4 */
#define BTN_DDR   DDRD
#define BTN_PORT  PORTD
#define BTN_PINR  PIND
#define BTN_BIT   PD4

/* Fan PWM output (OC0A) on PD6 */
#define FAN_DDR   DDRD
#define FAN_PORT  PORTD
#define FAN_BIT   PD6

/* Status LED (Invalid Temperature indicator) on PD7 */
#define LED_DDR   DDRD
#define LED_PORT  PORTD
#define LED_BIT   PD7

/* Servo PWM output (OC1A) on PB1 */
#define SERVO_DDR  DDRB
#define SERVO_PORT PORTB
#define SERVO_BIT  PB1

#endif
