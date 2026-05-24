#include "timer.h"
#include "buttons.h"
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/atomic.h>

// F_CPU = 16 MHz, prescaler Timer0 = 1024  =>  1 tick HW = 64 us.
// CTC: TOP = OCR0A, perioada = (OCR0A + 1) ticks HW.
// Pentru ~5 ms => 78 ticks => OCR0A = 77.
#define TIMER_OCR_VAL 77

static volatile uint8_t tick_flag;

void timer_init(void) {
    TCCR0A = _BV(WGM01);                // CTC mode: TOP = OCR0A
    TCCR0B = _BV(CS02) | _BV(CS00);     // prescaler 1024
    OCR0A  = TIMER_OCR_VAL;
    TCNT0  = 0;
    TIMSK0 = _BV(OCIE0A);               // interrupt pe compare match A
    tick_flag = 0;
}

ISR(TIMER0_COMPA_vect) {
    tick_flag = 1;
    buttons_tick();   // polling debounce ruleaza la 5 ms indiferent de main
}

uint8_t timer_consume_tick(void) {
    uint8_t f;
    // Read + clear trebuie sa fie atomic, altfel ISR-ul poate seta flag-ul
    // intre read si clear si pierdem un tick.
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        f = tick_flag;
        tick_flag = 0;
    }
    return f;
}
