#include "lcd.h"
#include <stdio.h>

#define LCD_TIMEOUT_MS  10

static I2C_HandleTypeDef *lcd_i2c = NULL;

static void lcd_send_cmd(uint8_t cmd) {
    uint8_t data_u = (cmd & 0xF0);
    uint8_t data_l = ((cmd << 4) & 0xF0);
    uint8_t data_t[4];

    if (lcd_i2c == NULL) return;

    data_t[0] = data_u | 0x0C;
    data_t[1] = data_u | 0x08;
    data_t[2] = data_l | 0x0C;
    data_t[3] = data_l | 0x08;

    HAL_I2C_Master_Transmit(lcd_i2c, LCD_I2C_ADDR, data_t, 4, LCD_TIMEOUT_MS);
}

static void lcd_send_data(uint8_t data) {
    uint8_t data_u = (data & 0xF0);
    uint8_t data_l = ((data << 4) & 0xF0);
    uint8_t data_t[4];

    if (lcd_i2c == NULL) return;

    data_t[0] = data_u | 0x0D;
    data_t[1] = data_u | 0x09;
    data_t[2] = data_l | 0x0D;
    data_t[3] = data_l | 0x09;

    HAL_I2C_Master_Transmit(lcd_i2c, LCD_I2C_ADDR, data_t, 4, LCD_TIMEOUT_MS);
}


void lcd_init(I2C_HandleTypeDef *hi2c) {
    lcd_i2c = hi2c;
    HAL_Delay(50);
    lcd_send_cmd(0x30); HAL_Delay(5);
    lcd_send_cmd(0x30); HAL_Delay(1);
    lcd_send_cmd(0x30); HAL_Delay(10);
    lcd_send_cmd(0x20); HAL_Delay(10);

    lcd_send_cmd(0x28); HAL_Delay(1);
    lcd_send_cmd(0x08); HAL_Delay(1);
    lcd_send_cmd(0x01); HAL_Delay(2);
    lcd_send_cmd(0x06); HAL_Delay(1);
    lcd_send_cmd(0x0C); HAL_Delay(1);
}

void lcd_set_cursor(uint8_t row, uint8_t col) {
    uint8_t addr = (row == 0) ? (0x80 + col) : (0xC0 + col);
    lcd_send_cmd(addr);
}

void lcd_print_string(const char *str) {
    while (*str) {
        lcd_send_data((uint8_t)(*str++));
    }
}

void lcd_print_line(uint8_t row, const char *str) {
    lcd_set_cursor(row, 0);
    for (uint8_t i = 0; i < LCD_COLS; i++) {
        lcd_send_data((*str) ? (uint8_t)(*str++) : (uint8_t)' ');
    }
}


void lcd_clear(void) {
    lcd_print_line(0, "");
    lcd_print_line(1, "");
}

void lcd_print_int(int32_t num) {
    char buf[16];
    snprintf(buf, sizeof(buf), "%ld", (long)num);
    lcd_print_string(buf);
}
