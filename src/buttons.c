#include "buttons.h"
#include <avr/io.h>

// Debouncing: counter vertical (Peter Dannegger).
// La fiecare apel, se compara intrarea raw cu starea debounced. Bitii care
// difera de starea curenta sunt numarati intr-un counter pe 2 biti (ct1:ct0).
// Cand counter-ul ajunge la 3 (binar 11), tranzitia se considera confirmata.
// La polling de 5 ms, asta inseamna ~20 ms de stabilitate.
static uint8_t state;      // stare debounced (bit = 1 daca buton apasat)
static uint8_t ct0 = 0xFF; // counter bit 0
static uint8_t ct1 = 0xFF; // counter bit 1

void buttons_init(void) {
    BTN_DDR  &= ~BTN_MASK;  // PD2..PD5 = intrari
    BTN_PORT |=  BTN_MASK;  // pull-up activ
    state = 0;
    ct0 = 0xFF;
    ct1 = 0xFF;
}

uint8_t buttons_read_edges(void) {
    // pressed_raw: bit = 1 daca pinul citeste LOW (buton apasat)
    uint8_t pressed_raw = (uint8_t)~BTN_PIN_REG & BTN_MASK;

    // i = biti unde citirea curenta difera de starea debounced
    uint8_t i = state ^ pressed_raw;

    // Counter vertical: incrementeaza ct1:ct0 doar pe bitii instabili,
    // reseteaza pe restul.
    ct0 = ~(ct0 & i);
    ct1 =  ct0 ^ (ct1 & i);

    // i = bitii pentru care counter-ul ajunge la 11 -> confirmat
    i &= ct0 & ct1;

    // Aplica tranzitia la starea debounced
    state ^= i;

    // Edge = bit confirmat & noua stare e "apasat"
    return state & i;
}
