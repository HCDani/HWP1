//Author: Dániel Hock
//Date: 26/04/2025

#include <includes.h>
#include "adc.h"

static void (*adc_user_func)(void);

void adc_init(void (*user_function)(void)){
    // Enable ADC and set prescaler to 64 (16MHz/128 = 125kHz)
    // ADC must operate between 50kHz and 200kHz for its full 10-bit resolution
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1)| (1 << ADPS0);
    adc_user_func = user_function;
    if (adc_user_func !=NULL) {
        // interrupt driven operation, calling back to adc_user_func when supplied
        ADCSRA |= (1 << ADIE);
    }
}

void adc_start(uint8_t ref,uint8_t channel) {

    ADMUX = (ref << REFS0)|(channel&0x7);

    if (channel>7) {
        ADCSRB |= (1<<MUX5);
    } else {
        ADCSRB &= ~(1<<MUX5);
    }
    
    // Start the conversion
    ADCSRA |= (1 << ADSC);

    if (adc_user_func == NULL) {
        uint32_t timeout = 40000;//if 2cc for incrementing and evaluation the timeout is 5ms
        // Wait for the conversion to complete
        while ((ADCSRA & (1 << ADSC))&& timeout > 0){
            timeout--;
        }
    }
}

#ifndef WINDOWS_TEST
ISR(ADC_vect) {
    adc_user_func();
}
#endif
