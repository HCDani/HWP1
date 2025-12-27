//Author: Dániel Hock
//Date: 29/03/2025

#pragma once
#include <stdint.h>

void display_init(); // Initialize display refresh timer and SPI

void display_uint(uint16_t value); // Update display value
void display_int(int16_t value); // Update display value