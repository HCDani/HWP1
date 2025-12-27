//Author: Dániel Hock
//Date: 23/02/2025

#include <stdint.h>

void led_init();// initialize the LEDs to be output.

void led_set(uint8_t led_no, uint8_t state); // led_no [1..8], state [0..1]

void led_turnOn(uint8_t led_no);//takes in the value 0, 1, 2, 3, 4, 5, 6, 7 each number corresponding to a LED.

void led_turnOff(uint8_t led_no);//takes in the value 0, 1, 2, 3, 4, 5, 6, 7 each number corresponding to a LED.

void led_toggle(uint8_t led_no);//takes in the value 0, 1, 2, 3, 4, 5, 6, 7 each number corresponding to a LED.

void led_bar(uint8_t length); // input the bar length