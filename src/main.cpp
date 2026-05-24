#include "i2c.h"
#include "oled.h"
#include "buttons.h"
#include "menu.h"
#include "timer.h"
#include "adc.h"
#include <avr/interrupt.h>

int main() {
    i2c_init();
    oled_init();
    oled_clear();
    buttons_init();
    menu_init();
    timer_init();
    adc_init();
    sei();                          // activeaza intreruperile globale
    menu_draw();

    while (1) {
        if (!timer_consume_tick()) {
            continue;               // nimic de facut pana la urmatorul tick
        }

        uint8_t edges = buttons_read_edges();
        if (edges & BTN_UP)     { menu_up();     menu_draw(); }
        if (edges & BTN_DOWN)   { menu_down();   menu_draw(); }
        if (edges & BTN_SELECT) { menu_select(); menu_draw(); }
        if (edges & BTN_BACK)   { menu_back();   menu_draw(); }

        menu_tick();                // anima vizualizatorul (intern are divider)
    }
}
