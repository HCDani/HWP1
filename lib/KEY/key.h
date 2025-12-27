#pragma once
//Author: Dániel Hock
//Date: 26/04/2025

#include <stdint.h>
#include "gpio.h"

void key_init(); // Initialize 6 first keys [1..6]
uint8_t key_get(uint8_t key_no); // key_no [1..6], return true if key pressed
uint8_t key_getpressedkey(); // Returns the last pressed key from the buffer and clear the buffer.

// Designed to be called from timer/ISR
void key_scan(); // Checks which key just got pushed, this key will be put in a buffer, which then the key_getpressedkey can fetch. 