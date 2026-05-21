#ifndef MENU_H
#define MENU_H

#include <avr/io.h>

#ifdef __cplusplus
extern "C" {
#endif

void menu_init(void);
void menu_up(void);
void menu_down(void);
void menu_select(void);
void menu_back(void);
void menu_draw(void);
void menu_tick(void);

#ifdef __cplusplus
}
#endif

#endif
