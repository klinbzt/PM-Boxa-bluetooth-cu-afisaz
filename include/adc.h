#ifndef ADC_H
#define ADC_H

#include <avr/io.h>

#ifdef __cplusplus
extern "C" {
#endif

// Init ADC: canal 0 (PC0), referinta AVCC, prescaler 128 (-> 125 kHz @ 16 MHz).
void adc_init(void);

// Citire blocanta a unei conversii single-ended pe ADC0. Returneaza 0..1023.
uint16_t adc_read(void);

#ifdef __cplusplus
}
#endif

#endif
