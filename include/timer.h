#ifndef TIMER_H
#define TIMER_H

#include <avr/io.h>

#ifdef __cplusplus
extern "C" {
#endif

// Configureaza Timer0 in CTC mode, intrerupere la ~5 ms.
// Trebuie apelat o singura data inainte de sei().
void timer_init(void);

// Returneaza 1 (si curata flag-ul) daca de la ultimul apel s-a produs
// cel putin un tick. Returneaza 0 daca nu.
uint8_t timer_consume_tick(void);

#ifdef __cplusplus
}
#endif

#endif
