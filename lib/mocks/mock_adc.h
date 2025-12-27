#pragma once

#include <stdint.h>

uint8_t ADCSRA;
uint8_t ADMUX;
uint8_t ADCSRB;


#define ADIE 3
#define ADEN 7
#define ADPS0 0
#define ADPS1 1
#define ADPS2 2
#define REFS0 6
#define MUX5 4
#define ADSC 6