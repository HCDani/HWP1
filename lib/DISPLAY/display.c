//Author: Dániel Hock
//Date: 29/03/2025
#include "display.h"
#include <includes.h>

#define __LATCH_LOW PORTB &= ~_BV(PB0)
#define __LATCH_HIGH PORTB |= _BV(PB0)

const static uint8_t hex_digits[] = {
    0b00111111, // 0
    0b00000110, // 1
    0b01011011, // 2
    0b01001111, // 3
    0b01100110, // 4
    0b01101101, // 5
    0b01111101, // 6
    0b00000111, // 7
    0b01111111, // 8
    0b01101111, // 9
    0b01110111, // A
    0b01111100, // B
    0b00111001, // C
    0b01011110, // D
    0b01111001, // E
    0b01110001, // F
    0b01000000, // '-' (Negative sign)
    0b00000000  // (Empty space)
};

uint8_t static volatile display_data[] = {0x3, 0x3, 0x3, 0x3};

//Initialize SPI in 8MHz master mode, with this speed one SR update will be under 2us, so will fit into ISR
// mc74hc595 fMAX = 55 MHz output is always enabled on the shield
void setup_hardware_spi(void) {
    uint8_t clr;
    // spi prescaler:
    // SPCR: SPR1 SPR0
    // SPSR: SPI2X
    // SPI2X SPR1 SPR0
    //   0     0     0    fosc/4
    //   0     0     1    fosc/16
    //   0     1     0    fosc/64
    //   0     1     1    fosc/128
    //   1     0     0    fosc/2
    //   1     0     1    fosc/8
    //   1     1     0    fosc/32
    //   1     1     1    fosc/64

    /* enable SPI as master , mode 0 */
    SPCR |= (_BV(SPE) | _BV(MSTR));
    /* clear registers */
    clr = SPSR;
    clr = SPDR;
    /* set prescaler to fosc/2 */
    SPCR &= ~(_BV(SPR1) | _BV(SPR0));
    SPSR |= _BV(SPI2X);
    // set prescaler to fosc/64
    //SPCR |= _BV(SPR1);
    //SPSR &= ~_BV(SPI2X);
} 

void setup_timer1_ctc(void) {
   // Arduino runs at 16 Mhz...
    // Timer1 (16bit) Settings:
    // prescaler (frequency divider) values:   CS12    CS11   CS10
    //                                           0       0      0    stopped
    //                                           0       0      1      /1
    //                                           0       1      0      /8
    //                                           0       1      1      /64
    //                                           1       0      0      /256
    //                                           1       0      1      /1024
    //                                           1       1      0      external clock on T1 pin, falling edge
    //                                           1       1      1      external clock on T1 pin, rising edge
    //
    uint8_t _sreg = SREG;   /* save SREG */
    cli();                  /* disable all interrupts while messing with the register setup */

    /* set prescaler to 1024 */
    TCCR1B |=  ( _BV(CS12) | _BV(CS10));
    TCCR1B &= ~( _BV(CS11) );
    /* set WGM mode 4: CTC using OCR1A */
    TCCR1A &= ~(_BV(WGM10) | _BV(WGM11));
    TCCR1B |= _BV(WGM12);
    TCCR1B &= ~_BV(WGM13);
    /* normal operation - disconnect PWM pins */
    TCCR1A &= ~(_BV(COM1A1) | _BV(COM1A0) | _BV(COM1B1) | _BV(COM1B0));
    /* set top value for TCNT1 */
    OCR1A = 25;
    /* enable COMPA isr */
    TIMSK1 |= _BV(OCIE1A);
    /* restore SREG with global interrupt flag */
    SREG = _sreg;
}

/* Framebuffer interrupt routine ~625Hz  16MHz/1024/25 */
ISR(TIMER1_COMPA_vect) {
    static uint8_t currentdigit = 0;
    PORTF |= 0x0f;// F0-F3 are high all pull-up transistor is off
    __LATCH_LOW;  // setup the SR for receiving new data
    SPDR = ((uint8_t)~hex_digits[display_data[currentdigit]]); // Bits are inverted because of the electronics
    while (!(SPSR & _BV(SPIF)));     // Wait the end of the transmission SPIF
    __LATCH_HIGH; // put data to output
    PORTF &= ~(1<<currentdigit); // enable pull-up transistor on the digit
    currentdigit = (currentdigit + 1) & 0x03; 
}

void display_init() {
    // Initialize display_data[] with a blank space (0x11)
    display_data[0] = display_data[1] = display_data[2] = display_data[3] = 0x11;
    // setup GPIO
    DDRF |= 0x0f; // F0-F3 output
    PORTF |= 0xf0;// F0-F3 are high all segment are undriven
    DDRB |= 0x07; // B0-B2 output B0 is the latch

    setup_hardware_spi();
    setup_timer1_ctc();
}

// this is from https://github.com/LauritsIvar/sep4_drivers/blob/A23-hardware/lib/drivers/display.c
// Function to update the display_data[] array with the digits of a signed integer value
// Input: value - a signed integer between -999 and 9999
void display_int(int16_t value) {
    if (value > 9999 || value < -999) {
        return; // Ignore out-of-range values
    }
    uint8_t is_negative = 0; // Flag to indicate if the input value is negative

    if (value < 0) {
        is_negative = 1; // Set the negative flag
        value = -value;  // Convert the value to its positive equivalent
    }

    // Initialize display_data[] with a blank space (0x11)
    display_data[0] = display_data[1] = display_data[2] = display_data[3] = 0x11;

    if (is_negative) {
        if (value < 10) {
            display_data[2] = 16; // minus
        } else if (value < 100) {
            display_data[1] = 16; // minus
        } else {
            display_data[0] = 16; // minus
        }
    }
    // Iterate over each digit from the least significant digit to the most significant digit
    if (value == 0) {
        display_data[3] = 0;
    } else {
        for (uint8_t i = 0; value > 0; i++) {
            display_data[3 - i] = value % 10; // Get the current digit and store it in the display_data[] array
            value /= 10;                      // Remove the current digit from the value
        }
    }
}

//The valid positive numbers are fit in the signed version also
void display_uint(uint16_t value) {
    display_int(value);
}