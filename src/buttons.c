#include "buttons.h"
#include <avr/io.h>
#include <util/atomic.h>

// Debouncing: counter vertical (Peter Dannegger).
// La fiecare apel buttons_tick() (din ISR-ul timerului), se compara intrarea
// raw cu starea debounced. Bitii care difera sunt numarati intr-un counter
// pe 2 biti (ct1:ct0). Cand ajunge la 3 (binar 11), tranzitia se confirma.
// La polling de 5 ms, asta inseamna ~20 ms de stabilitate.
static uint8_t state;             // stare debounced (bit = 1 daca apasat)
static uint8_t ct0 = 0xFF;        // counter bit 0
static uint8_t ct1 = 0xFF;        // counter bit 1
static volatile uint8_t pending_edges; // edge-uri OR-acumulate intre consume-uri

void buttons_init(void) {
    BTN_DDR  &= ~BTN_MASK;  // PD2..PD5 = intrari
    BTN_PORT |=  BTN_MASK;  // pull-up activ
    state = 0;
    ct0 = 0xFF;
    ct1 = 0xFF;
    pending_edges = 0;
}

void buttons_tick(void) {
    uint8_t pressed_raw = (uint8_t)~BTN_PIN_REG & BTN_MASK;
    uint8_t i = state ^ pressed_raw;
    ct0 = ~(ct0 & i);
    ct1 =  ct0 ^ (ct1 & i);
    i  &= ct0 & ct1;
    state ^= i;
    pending_edges |= (uint8_t)(state & i);
}

uint8_t buttons_read_edges(void) {
    uint8_t e;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        e = pending_edges;
        pending_edges = 0;
    }
    return e;
}
