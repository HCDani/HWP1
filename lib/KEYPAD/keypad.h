//Author: Dániel Hock
//Date: 26/04/2025

#pragma once
#include <stdint.h>
#include "gpio.h"

// Just why these two functions don't have namespace??
void init_matrix_keyboard();
uint8_t getxkey();

// Designed to be called from timer/ISR
void keypad_scan(); // Checks which key just got pushed, this key will be put in a buffer, which then the getxkey can fetch. 