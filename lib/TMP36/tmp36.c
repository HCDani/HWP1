//Author: Dániel Hock
//Date: 23/02/2025

#include "tmp36.h"
#include <includes.h>
#include <adc.h>

static void (*tmp36_user_func)(int16_t);
void tmp36_adc_callback();

void tmp36_init(void (*user_function)(int16_t)) {
    //tmp36 enable pin is PG0
    DDRG |=1;
    PORTG |=1;
    
    // init PK7 (ADC15) as analog input
    // Disable digital input on PK7 (ADC15) (page 288)
    DIDR2 = (1 << ADC15D);
    tmp36_user_func = user_function;

    adc_init(tmp36_adc_callback);
}

void tmp36_adc_callback() {
    // Read the 10-bit ADC value
    int16_t adc_value = ADCL;
    adc_value |= (ADCH << 8);
    tmp36_user_func(adc_value);
}

void tmp36_read() {
    adc_start(REF2V56,15);
}

int16_t tmp36_convert_to_centigrade(int16_t adc_value) {
    adc_value*=5;
    adc_value>>=1;
    // adc_value is the PIN voltage in mV
    adc_value-=500; // 0C datapoint
    return adc_value;
}