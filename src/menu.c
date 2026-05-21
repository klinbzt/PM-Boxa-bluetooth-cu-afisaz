#include "menu.h"
#include "oled.h"

#define MENU_ITEMS 4
#define VISUALIZER_ITEM 0
#define OLED_WIDTH 128
#define OLED_HEIGHT 64
#define OLED_PAGES 8
#define VISUALIZER_BARS 16
#define VISUALIZER_BAR_SLOT 8
#define VISUALIZER_BAR_WIDTH 5
#define VISUALIZER_FRAME_DELAY 6

static const char* const items[MENU_ITEMS] = {
    "VIZUALIZATOR",
    "INFO BOXA",
    "VOLUM",
    "SETARI"
};

static uint8_t current;
static uint8_t in_submenu;
static uint8_t visualizer_frame;
static uint8_t visualizer_tick_divider;

void menu_init() {
    current = 0;
    in_submenu = 0;
    visualizer_frame = 0;
    visualizer_tick_divider = 0;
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
        visualizer_frame = 0;
        visualizer_tick_divider = 0;
    }
}

void menu_back() {
    if (in_submenu) in_submenu = 0;
}

static void append(char** p, const char* s) {
    while (*s) *(*p)++ = *s++;
}

static uint8_t tri_wave(uint8_t phase) {
    phase &= 0x1F;
    return (phase < 16) ? phase : (31 - phase);
}

static uint8_t visualizer_height(uint8_t bar) {
    uint8_t slow = tri_wave((uint8_t)(visualizer_frame + bar * 5));
    uint8_t fast = tri_wave((uint8_t)(visualizer_frame * 2 + bar * 3 + 9));
    uint8_t height = (uint8_t)(6 + slow * 2 + fast);

    if (height > 58) {
        height = 58;
    }
    return height;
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

static void draw_visualizer(void) {
    uint8_t heights[VISUALIZER_BARS];

    for (uint8_t bar = 0; bar < VISUALIZER_BARS; bar++) {
        heights[bar] = visualizer_height(bar);
    }

    for (uint8_t page = 0; page < OLED_PAGES; page++) {
        oled_set_cursor(page, 0);
        oled_begin_data();

        for (uint8_t col = 0; col < OLED_WIDTH; col++) {
            uint8_t bar = col / VISUALIZER_BAR_SLOT;
            uint8_t in_bar_col = col % VISUALIZER_BAR_SLOT;
            uint8_t data = 0x00;

            if (in_bar_col < VISUALIZER_BAR_WIDTH) {
                data = visualizer_column_byte(page, heights[bar]);
            }

            oled_write_data(data);
        }

        oled_end_data();
    }
}

void menu_draw() {
    if (in_submenu && current == VISUALIZER_ITEM) {
        draw_visualizer();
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
    if (!in_submenu || current != VISUALIZER_ITEM) {
        return;
    }

    visualizer_tick_divider++;
    if (visualizer_tick_divider < VISUALIZER_FRAME_DELAY) {
        return;
    }

    visualizer_tick_divider = 0;
    visualizer_frame++;
    draw_visualizer();
}
