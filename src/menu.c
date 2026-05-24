#include "menu.h"
#include "oled.h"
#include "adc.h"

#define MENU_ITEMS 4
#define VISUALIZER_ITEM 0
#define VOLUME_ITEM 2
#define OLED_WIDTH 128
#define OLED_HEIGHT 64
#define OLED_PAGES 8
#define VISUALIZER_FRAME_DELAY 1
#define VISUALIZER_SAMPLES 32
#define VISUALIZER_MAX_HEIGHT 58
#define VISUALIZER_BAR_LEFT 24
#define VISUALIZER_BAR_RIGHT 104  // exclusiv: bara are latime 80 px, centrata
#define ADC_DEBUG_FRAME_DELAY 20

static const char* const items[MENU_ITEMS] = {
    "VIZUALIZATOR",
    "INFO BOXA",
    "VOLUM",
    "SETARI"
};

static uint8_t current;
static uint8_t in_submenu;
static uint8_t visualizer_tick_divider;
static uint8_t adc_debug_tick_divider;
static uint8_t adc_debug_initialized;
static uint8_t visualizer_held_height;

void menu_init() {
    current = 0;
    in_submenu = 0;
    visualizer_tick_divider = 0;
    adc_debug_tick_divider = 0;
    adc_debug_initialized = 0;
}

void menu_up() {
    if (in_submenu) return;
    if (current > 0) current--;
}

void menu_down() {
    if (in_submenu) return;
    if (current < MENU_ITEMS - 1) current++;
}

void menu_select() {
    if (!in_submenu) {
        in_submenu = 1;
        visualizer_tick_divider = 0;
        visualizer_held_height = 0;
        adc_debug_tick_divider = 0;
        adc_debug_initialized = 0;
    }
}

void menu_back() {
    if (in_submenu) {
        in_submenu = 0;
        adc_debug_initialized = 0;
    }
}

static void append(char** p, const char* s) {
    while (*s) *(*p)++ = *s++;
}

// Sampleaza ADC-ul de N ori si returneaza amplitudinea peak-to-peak
// scalata pe inaltimea barei (0..VISUALIZER_MAX_HEIGHT).
static uint8_t sample_amplitude(void) {
    uint16_t min_v = 1023;
    uint16_t max_v = 0;
    for (uint8_t i = 0; i < VISUALIZER_SAMPLES; i++) {
        uint16_t v = adc_read();
        if (v < min_v) min_v = v;
        if (v > max_v) max_v = v;
    }
    uint16_t pp = (uint16_t)(max_v - min_v);
    // Scalare 1:1. pp=58 -> bara full. pp=20 -> 20 px. Foarte sensibil.
    uint16_t scaled = pp;
    if (scaled > VISUALIZER_MAX_HEIGHT) {
        scaled = VISUALIZER_MAX_HEIGHT;
    }
    return (uint8_t)scaled;
}


static uint8_t visualizer_column_byte(uint8_t page, uint8_t height) {
    uint8_t byte = 0;
    uint8_t fill_from = OLED_HEIGHT - height;

    for (uint8_t bit = 0; bit < 8; bit++) {
        uint8_t y = (uint8_t)(page * 8 + bit);
        uint8_t from_bottom = (uint8_t)(OLED_HEIGHT - 1 - y);

        if (y >= fill_from && (from_bottom % 6) < 4) {
            byte |= _BV(bit);
        }
    }

    return byte;
}

static void uint16_to_str4(uint16_t v, char* buf) {
    buf[0] = (char)('0' + (v / 1000) % 10);
    buf[1] = (char)('0' + (v / 100) % 10);
    buf[2] = (char)('0' + (v / 10) % 10);
    buf[3] = (char)('0' + v % 10);
    buf[4] = '\0';
}

static void draw_adc_labels(void) {
    oled_clear();
    oled_set_cursor(0, 0);
    const char* p = "ADC LIVE";
    while (*p) oled_print_char(*p++);
    oled_set_cursor(3, 0);
    p = "RAW ";
    while (*p) oled_print_char(*p++);
}

static void draw_adc_value(void) {
    uint16_t v = adc_read();
    char num[5];
    uint16_to_str4(v, num);
    // Page 3, dupa "RAW " (4 caractere * 6 pixeli/caracter = 24).
    oled_set_cursor(3, 24);
    for (uint8_t i = 0; i < 4; i++) {
        oled_print_char(num[i]);
    }
}

static void draw_adc_debug(void) {
    if (!adc_debug_initialized) {
        draw_adc_labels();
        adc_debug_initialized = 1;
    }
    draw_adc_value();
}

static void draw_visualizer(void) {
    uint8_t sample = sample_amplitude();

    // Peak hold cu decay: attac instant pe valori mari (sare cu beat-ul),
    // scadere graduala (2 pixeli/frame) cand sample-ul scade.
    if (sample > visualizer_held_height) {
        visualizer_held_height = sample;
    } else if (visualizer_held_height >= 2) {
        visualizer_held_height -= 2;
    } else {
        visualizer_held_height = 0;
    }
    uint8_t h = visualizer_held_height;

    for (uint8_t page = 0; page < OLED_PAGES; page++) {
        // Aceeasi valoare pentru toate coloanele din zona barei -> precalculez
        uint8_t bar_byte = visualizer_column_byte(page, h);
        oled_set_cursor(page, 0);
        oled_begin_data();

        for (uint8_t col = 0; col < OLED_WIDTH; col++) {
            if (col >= VISUALIZER_BAR_LEFT && col < VISUALIZER_BAR_RIGHT) {
                oled_write_data(bar_byte);
            } else {
                oled_write_data(0x00);
            }
        }

        oled_end_data();
    }
}

void menu_draw() {
    if (in_submenu && current == VISUALIZER_ITEM) {
        draw_visualizer();
        return;
    }

    if (in_submenu && current == VOLUME_ITEM) {
        draw_adc_debug();
        return;
    }

    oled_clear();
    char buf[128];
    char* p = buf;

    if (in_submenu) {
        append(&p, items[current]);
    } else {
        for (uint8_t i = 0; i < MENU_ITEMS; i++) {
            *p++ = (i == current) ? '>' : ' ';
            *p++ = ' ';
            append(&p, items[i]);
            if (i < MENU_ITEMS - 1) {
                *p++ = '\n';
                *p++ = '\n';
            }
        }
    }
    *p = '\0';
    oled_print_string(buf);
}

void menu_tick(void) {
    if (!in_submenu) {
        return;
    }

    if (current == VISUALIZER_ITEM) {
        visualizer_tick_divider++;
        if (visualizer_tick_divider < VISUALIZER_FRAME_DELAY) {
            return;
        }
        visualizer_tick_divider = 0;
        draw_visualizer();
        return;
    }

    if (current == VOLUME_ITEM) {
        adc_debug_tick_divider++;
        if (adc_debug_tick_divider < ADC_DEBUG_FRAME_DELAY) {
            return;
        }
        adc_debug_tick_divider = 0;
        draw_adc_debug();
        return;
    }
}
