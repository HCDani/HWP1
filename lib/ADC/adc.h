//Author: Dániel Hock
//Date: 26/04/2025

#pragma once
#include <stdint.h>

#define REFAVCC 1
#define REF1V1 2
#define REF2V56 3

void adc_init(void (*user_function)(void)); // Sets the analog digital converter's clock and accepts a user function, which will be called after each "ADC conversion complete" event. 
void adc_start(uint8_t ref,uint8_t channel); // Starts an ADC operation on a specific channel with a specific voltage reference. Voltage reference could be one of the above set #defines. 
