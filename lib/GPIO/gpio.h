//Author: Dániel Hock
//Date: 26/04/2025

#pragma once
#include <stdint.h>

typedef struct pindef {
    uint8_t *port;
    uint8_t *ddr;
    uint8_t *pinp;
    uint8_t pin;
} pindef;

#define GPIO_INPUT 0
#define GPIO_INPUT_PULLUP 1
#define GPIO_OUTPUT 2

void gpio_pinmode(pindef pin, uint8_t mode); // Sets the pin to one of the defined mode above.
void gpio_write(pindef pin, uint8_t value); // Writes value to the pin.
uint8_t gpio_read(pindef pin); // Reads the value from the pin.