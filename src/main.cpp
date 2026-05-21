#include "i2c.h"
#include "oled.h"
#include "buttons.h"
#include "menu.h"
#include <avr/io.h>
#include <stdio.h>
#include <util/delay.h>

#define UART_BAUD 9600UL

static int uart_putchar(char c, FILE* stream) {
    (void)stream;

    if (c == '\n') {
        uart_putchar('\r', stream);
    }

    while (!(UCSR0A & _BV(UDRE0))) {
    }
    UDR0 = c;
    return 0;
}

static FILE uart_stdout;

static void uart_init(void) {
    const uint16_t ubrr = (F_CPU / 16UL / UART_BAUD) - 1;

    UBRR0H = (uint8_t)(ubrr >> 8);
    UBRR0L = (uint8_t)ubrr;
    UCSR0A = 0;
    UCSR0B = _BV(TXEN0);
    UCSR0C = _BV(UCSZ01) | _BV(UCSZ00); // 8N1

    fdev_setup_stream(&uart_stdout, uart_putchar, NULL, _FDEV_SETUP_WRITE);
    stdout = &uart_stdout;
}

static void print_button_raw(const char* label) {
    uint8_t pin = BTN_PIN_REG;
    uint8_t pressed = (uint8_t)~pin & BTN_MASK;

    printf("%s PIND=0x%02X pressed=0x%02X UP=%u DOWN=%u SELECT=%u BACK=%u\n",
           label,
           pin,
           pressed,
           (pressed & BTN_UP) ? 1 : 0,
           (pressed & BTN_DOWN) ? 1 : 0,
           (pressed & BTN_SELECT) ? 1 : 0,
           (pressed & BTN_BACK) ? 1 : 0);
}

int main() {
    uart_init();
    printf("\nButton test ready @ 9600 baud\n");
    printf("Wiring: PD2/PD3/PD4/PD5 -> button -> GND\n");

    i2c_init();
    oled_init();
    oled_clear();
    buttons_init();
    _delay_ms(50); // lasam pull-up-urile interne sa stabilizeze intrarile
    print_button_raw("after buttons_init:");

    menu_init();
    menu_draw();

    uint8_t last_pressed_raw = 0xFF;

    while (1) {
        _delay_ms(5); // tick polling pentru debounce (~20 ms confirmare)

        uint8_t pressed_raw = (uint8_t)~BTN_PIN_REG & BTN_MASK;
        if (pressed_raw != last_pressed_raw) {
            last_pressed_raw = pressed_raw;
            print_button_raw("raw changed:");
        }

        uint8_t edges = buttons_read_edges();
        if (edges & BTN_UP)     { printf("BTN_UP pressed\n");     menu_up();     menu_draw(); }
        if (edges & BTN_DOWN)   { printf("BTN_DOWN pressed\n");   menu_down();   menu_draw(); }
        if (edges & BTN_SELECT) { printf("BTN_SELECT pressed\n"); menu_select(); menu_draw(); }
        if (edges & BTN_BACK)   { printf("BTN_BACK pressed\n");   menu_back();   menu_draw(); }

        menu_tick();
    }
}
