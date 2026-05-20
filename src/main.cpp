#include "i2c.h"
#include "oled.h"
#include <avr/delay.h>


int main() {
    i2c_init();
    oled_init();
    oled_clear();
    oled_set_cursor(0, 0);
    

    while(1) {
        oled_print_string("DAI DAI - SHAKIRA\n\n------0:30/3:30------");
        _delay_ms(1000);
        oled_print_string("DAI DAI - SHAKIRA\n\n------0:31/3:30------");
        _delay_ms(1000);
        oled_print_string("DAI DAI - SHAKIRA\n\n------0:32/3:30------");
        _delay_ms(1000);
        oled_print_string("DAI DAI - SHAKIRA\n\n------0:33/3:30------");
        _delay_ms(1000);
        oled_print_string("DAI DAI - SHAKIRA\n\n------0:34/3:30------");
        _delay_ms(1000);
        oled_print_string("DAI DAI - SHAKIRA\n\n------0:35/3:30------");
        _delay_ms(1000);
        oled_print_string("DAI DAI - SHAKIRA\n\n------0:36/3:30------");
        _delay_ms(1000);
        oled_print_string("DAI DAI - SHAKIRA\n\n------0:37/3:30------");
        _delay_ms(1000);
    }
}
