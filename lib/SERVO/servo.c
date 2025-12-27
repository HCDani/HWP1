//Author: Dániel Hock
//Date: 26/04/2025

#include "includes.h"
#include "servo.h"

// Output will be on OC5A-PL3
void servo_init() {
    // Enable OC5A output pin
    DDRL |= _BV(PL3);
    // Set Timer to mode 14, Fast PWM
    TCCR5A |= _BV(WGM51);
    TCCR5B |= _BV(WGM52) | _BV(WGM53);
    // Set OC5A pin mode
    TCCR5A |= _BV(COM5A1);

    // These clock bits are always 0
    TCCR5B &= ~( _BV(CS52) | _BV(CS50) );

    // Set PWM frequency to 50 Hz with prescaling factor 8 = 40000 
    ICR5 = (F_CPU / (8*50)) - 1;
    // Set to middle position (1.5ms = 1.5/20 * TCR5)
    OCR5A = 3000;
}

// The servo is enabled/disabled with setting the clock source to 0 or clk/8
void servo_enable(bool state){
    if (state) {
        TCCR5B |=  ( _BV(CS51));
    } else {
        TCCR5B &= ~( _BV(CS51));
    }
}

void servo_set(int8_t position) { // degrees between -90 and 90
    int16_t ocrval = position*100/9 + 3000;    
    OCR5A = ocrval;
}