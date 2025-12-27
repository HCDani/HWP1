/**
 * @file periodic_task.c
 * @brief Periodic Task Driver implementation for ATmega2560
 *
 * This file provides the implementation for initializing Timer0 and attaching user functions
 * that will be called at different frequencies.
 *
 * @author Daniel Hock
 * @date March 2025
 */

 #include "tim0.h"
 #include "includes.h"
 
static void (*tim0_user_func)(void);  // Pointer to first user funct0on
static void (*millis_user_func)(void);  // Pointer to first user funct0on

uint32_t uf_cnt = 0;
uint32_t uf_loops = 0;
uint32_t _millis = 0;
 
 
// Timer0 Compare Match A interrupt service routine
#ifndef WINDOWS_TEST
ISR(TIMER0_COMPA_vect) {
    if (tim0_user_func != NULL) {
        if (uf_cnt==0) {
            uf_cnt=uf_loops;
            tim0_user_func();
        } else {
            uf_cnt--;
        }
    }
}

ISR(TIMER0_COMPB_vect) {
    _millis++;
    if (millis_user_func != NULL) {
        millis_user_func();
    }
}
#endif
 
 
void init_timer0() {
     // Set Timer0 to CTC (Clear Timer on Compare Match) mode
     TCCR0A = 0x2; // WGM mode=2
     TCCR0B = 0x3; // prescaler is 64
     OCR0A = 250; // OCR0FA triggers in every milliseconds.
     OCR0B = 250; // OCR0FB triggers in every milliseconds, used for millis

     TIMSK0 |= (1<<OCIE0B);
     // Enable global interrupts
     sei();
}
  
uint32_t millis() {
    uint8_t _sreg = SREG;   /* save SREG */
    cli();                  /* disable all interrupts while messing with the register setup */
    uint32_t lmillis = _millis;
    SREG = _sreg;
    return lmillis;
}

void delay_ms(uint32_t ms) {
    uint32_t smillis = millis();
    while (millis()-smillis<ms);
}

void millis_task_init(void (*user_function)(void)) {
    millis_user_func = user_function;
}

void periodic_task_init(void (*user_function)(void), uint32_t interval_ms) {
    tim0_user_func = user_function;
    uf_cnt=uf_loops=(interval_ms-1);
     
    // Enable Timer0 Compare Match A interrupt
    TIMSK0 |= (1<<OCIE0A);
}
