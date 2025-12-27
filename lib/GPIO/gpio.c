//Author: Dániel Hock
//Date: 26/04/2025

#include "includes.h"
#include "gpio.h"

void inline gpio_pinmode(pindef pin, uint8_t mode) {
  if (mode == GPIO_OUTPUT) {
    *(pin.ddr) |= (1 << pin.pin);
  } else {
    *(pin.ddr) &= ~(1 << pin.pin);
    if (mode == GPIO_INPUT_PULLUP) {
      *(pin.port) |= (1 << pin.pin);
    }
  }
}

void inline gpio_write(pindef pin, uint8_t value) {
  if (value) {
    *(pin.port) |= (1 << pin.pin);
  } else {
    *(pin.port) &= ~(1 << pin.pin);
  }
}

uint8_t inline gpio_read(pindef pin) {
    return (*(pin.pinp) & (1 << pin.pin)) >> pin.pin;
}