#include "adc.h"
#include <avr/io.h>

void adc_init(void) {
    // REFS0 = 1 -> referinta AVCC (5 V), capacitor extern pe AREF.
    // MUX[3:0] = 0000 -> canal ADC0 (pin PC0).
    ADMUX = _BV(REFS0);

    // ADEN = 1 -> activeaza ADC.
    // ADPS[2:0] = 111 -> prescaler 128 -> 16 MHz / 128 = 125 kHz (intervalul
    // recomandat al ADC-ului e 50..200 kHz pentru rezolutie full 10-bit).
    ADCSRA = _BV(ADEN) | _BV(ADPS2) | _BV(ADPS1) | _BV(ADPS0);

    // Dezactiveaza buffer-ul digital pe PC0 (economie de curent + mai putin
    // zgomot pe semnalul analogic).
    DIDR0 = _BV(ADC0D);
}

uint16_t adc_read(void) {
    // Start conversie single.
    ADCSRA |= _BV(ADSC);
    // Bit-ul ADSC e curatat de hardware cand conversia s-a terminat.
    while (ADCSRA & _BV(ADSC));
    // Citirea registrului combinat ADC (ADCL apoi ADCH) e atomica via macro.
    return ADC;
}
