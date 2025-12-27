//Author: Dániel Hock
//Date: 26/04/2025

#pragma once
#include <stdint.h>
#include <stdbool.h>

void servo_init(); // Configure timer and PWM output pin. Output will be on OC5A-PL3
void servo_enable(bool state); // Turn PWM signal on/off.
void servo_set(int8_t position); // degrees between -90 and 90
