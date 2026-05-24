#ifndef BUTTONS_H
#define BUTTONS_H

#include <avr/io.h>
#include <avr/sfr_defs.h>

#ifdef __cplusplus
extern "C" {
#endif

// Portul si pinii pe care sunt cablate butoanele (apasat = LOW, pull-up intern)
#define BTN_PORT        PORTD
#define BTN_DDR         DDRD
#define BTN_PIN_REG     PIND

#define BTN_UP_PIN      PD2
#define BTN_DOWN_PIN    PD3
#define BTN_SELECT_PIN  PD4
#define BTN_BACK_PIN    PD5

// Masti pe biti (un macro per buton)
#define BTN_UP          _BV(BTN_UP_PIN)
#define BTN_DOWN        _BV(BTN_DOWN_PIN)
#define BTN_SELECT      _BV(BTN_SELECT_PIN)
#define BTN_BACK        _BV(BTN_BACK_PIN)

#define BTN_MASK        (BTN_UP | BTN_DOWN | BTN_SELECT | BTN_BACK)

void buttons_init(void);

// Apelata periodic din ISR-ul timerului (~5 ms). Ruleaza debounce-ul si
// acumuleaza intern bitii edge-urilor confirmate.
void buttons_tick(void);

// Consuma atomic edge-urile acumulate de la ultimul apel.
uint8_t buttons_read_edges(void);

#ifdef __cplusplus
}
#endif

#endif
