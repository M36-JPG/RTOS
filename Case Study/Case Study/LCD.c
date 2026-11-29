#define F_CPU 16000000UL
#include "LCD.h"
#include <util/delay.h>
#include <stdlib.h>
static void LCD_Enable(void) { LCD_PORT_B |= (1<<LCD_EN); _delay_us(1); LCD_PORT_B &= ~(1<<LCD_EN); _delay_us(100); }
static void LCD_Send4Bits(uint8_t data)
{
    LCD_PORT_B &= ~(1<<LCD_D4); LCD_PORT_C &= ~((1<<LCD_D5)|(1<<LCD_D6)|(1<<LCD_D7));
    if (data & 1) LCD_PORT_B |= (1<<LCD_D4);
    if (data & 2) LCD_PORT_C |= (1<<LCD_D5);
    if (data & 4) LCD_PORT_C |= (1<<LCD_D6);
    if (data & 8) LCD_PORT_C |= (1<<LCD_D7);
    LCD_Enable();
}
static void LCD_Send(uint8_t data) { LCD_Send4Bits(data>>4); LCD_Send4Bits(data&0x0F); }
void LCD_Command(uint8_t command) { LCD_RS_PORT &= ~(1<<LCD_RS); LCD_Send(command); _delay_ms(2); }
void LCD_Char(char data) { LCD_RS_PORT |= (1<<LCD_RS); LCD_Send((uint8_t)data); _delay_us(100); }
void LCD_String(char *str) { while (*str) LCD_Char(*str++); }
void LCD_Clear(void) { LCD_Command(0x01); _delay_ms(2); }
void LCD_SetCursor(uint8_t row, uint8_t col) { LCD_Command((row==0 ? 0x80 : 0xC0)+col); }
void LCD_Init(void)
{
    LCD_RS_DDR |= (1<<LCD_RS);
    LCD_DDR_B |= (1<<LCD_EN)|(1<<LCD_D4);
    LCD_DDR_C |= (1<<LCD_D5)|(1<<LCD_D6)|(1<<LCD_D7);
    LCD_RS_PORT &= ~(1<<LCD_RS); LCD_PORT_B &= ~((1<<LCD_EN)|(1<<LCD_D4));
    LCD_PORT_C &= ~((1<<LCD_D5)|(1<<LCD_D6)|(1<<LCD_D7));
    _delay_ms(50);
    LCD_Send4Bits(0x03); _delay_ms(5);
    LCD_Send4Bits(0x03); _delay_us(150);
    LCD_Send4Bits(0x03); _delay_us(150);
    LCD_Send4Bits(0x02); _delay_ms(1);
    LCD_Command(0x28); LCD_Command(0x0C); LCD_Command(0x01); _delay_ms(2); LCD_Command(0x06);
}
void LCD_Number(int32_t number) { char buffer[12]; ltoa(number, buffer, 10); LCD_String(buffer); }
