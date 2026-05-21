#ifndef OLED_H
#define OLED_H

#include <avr/io.h>

#ifdef __cplusplus
extern "C" {
#endif

void oled_cmd(uint8_t cmd);
void oled_data(uint8_t data);
void oled_init(void);
void oled_clear(void);
void oled_set_cursor(uint8_t page, uint8_t col);
void oled_begin_data(void);
void oled_write_data(uint8_t data);
void oled_end_data(void);
void oled_print_char(char c);
void oled_print_string(const char* str);

#ifdef __cplusplus
}
#endif

#endif
