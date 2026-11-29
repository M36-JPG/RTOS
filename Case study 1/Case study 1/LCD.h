#ifndef LCD_H_
#define LCD_H_
#include <avr/io.h>
#include <stdint.h>
#define LCD_PORT_B PORTB
#define LCD_DDR_B DDRB
#define LCD_PORT_C PORTC
#define LCD_DDR_C DDRC
#define LCD_RS_PORT PORTD
#define LCD_RS_DDR DDRD
#define LCD_RS PD1 /* moved from PB1 so PB1 can be Servo OC1A */
#define LCD_EN PB2
#define LCD_D4 PB3
#define LCD_D5 PC2
#define LCD_D6 PC0
#define LCD_D7 PC1
void LCD_Init(void);
void LCD_Command(uint8_t command);
void LCD_Char(char data);
void LCD_String(char *str);
void LCD_Clear(void);
void LCD_SetCursor(uint8_t row, uint8_t col);
void LCD_Number(int32_t number);
#endif
