#include "config.h"
#include "lcd.h"

#define LCD_DDR   DDRC
#define LCD_PORT  PORTC
#define LCD_RS    PC0
#define LCD_E     PC1
#define LCD_D4    PC2
#define LCD_D5    PC3
#define LCD_D6    PC4
#define LCD_D7    PC5
#define LCD_MASK  ((1U << LCD_RS) | (1U << LCD_E) | (1U << LCD_D4) | (1U << LCD_D5) | (1U << LCD_D6) | (1U << LCD_D7))

static void lcd_pulse_enable(void)
{
    LCD_PORT |= (1U << LCD_E);
    _delay_us(2);
    LCD_PORT &= (uint8_t)~(1U << LCD_E);
    _delay_us(50);
}

static void lcd_write_nibble(uint8_t nibble)
{
    LCD_PORT &= (uint8_t)~((1U << LCD_D4) | (1U << LCD_D5) | (1U << LCD_D6) | (1U << LCD_D7));
    if (nibble & 0x01U) LCD_PORT |= (1U << LCD_D4);
    if (nibble & 0x02U) LCD_PORT |= (1U << LCD_D5);
    if (nibble & 0x04U) LCD_PORT |= (1U << LCD_D6);
    if (nibble & 0x08U) LCD_PORT |= (1U << LCD_D7);
    lcd_pulse_enable();
}

static void lcd_send(uint8_t value, uint8_t is_data)
{
    if (is_data) LCD_PORT |= (1U << LCD_RS);
    else LCD_PORT &= (uint8_t)~(1U << LCD_RS);

    lcd_write_nibble((uint8_t)(value >> 4));
    lcd_write_nibble((uint8_t)(value & 0x0FU));
}

void lcd_init(void)
{
    LCD_DDR |= LCD_MASK;
    LCD_PORT &= (uint8_t)~LCD_MASK;
    _delay_ms(40);

    lcd_write_nibble(0x03U);
    _delay_ms(5);
    lcd_write_nibble(0x03U);
    _delay_us(150);
    lcd_write_nibble(0x03U);
    _delay_us(150);
    lcd_write_nibble(0x02U);
    _delay_us(150);

    lcd_send(0x28U, 0U);
    lcd_send(0x0CU, 0U);
    lcd_send(0x06U, 0U);
    lcd_clear();
}

void lcd_clear(void)
{
    lcd_send(0x01U, 0U);
    _delay_ms(2);
}

void lcd_set_cursor(uint8_t row, uint8_t col)
{
    uint8_t addr = (row == 0U) ? (0x80U + col) : (0xC0U + col);
    lcd_send(addr, 0U);
}

void lcd_print(const char *str)
{
    while (*str) {
        lcd_send((uint8_t)(*str++), 1U);
    }
}

void lcd_print_int(int16_t val)
{
    char buf[7];
    uint8_t i = 0U;

    if (val < 0) {
        lcd_send((uint8_t)'-', 1U);
        val = (int16_t)(-val);
    }
    if (val == 0) {
        lcd_send((uint8_t)'0', 1U);
        return;
    }
    while (val > 0 && i < 6U) {
        buf[i++] = (char)('0' + (val % 10));
        val /= 10;
    }
    while (i > 0U) {
        lcd_send((uint8_t)buf[--i], 1U);
    }
}

void lcd_print_float1(float val)
{
    if (val < 0.0f) {
        lcd_send((uint8_t)'-', 1U);
        val = -val;
    }
    int16_t scaled = (int16_t)(val * 10.0f + 0.5f);
    lcd_print_int(scaled / 10);
    lcd_send((uint8_t)'.', 1U);
    lcd_print_int(scaled % 10);
}
