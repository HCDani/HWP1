//Author: Dániel Hock
//Date: 23/04/2025

#include "key.h"
#include <includes.h>

static pindef key_pin_port_def[6] = {{&PORTC,&DDRC,&PINC,PINC0},{&PORTC,&DDRC,&PINC,PINC1},{&PORTC,&DDRC,&PINC,PINC2},
								 {&PORTC,&DDRC,&PINC,PINC3},{&PORTC,&DDRC,&PINC,PINC4},{&PORTC,&DDRC,&PINC,PINC5}};

static volatile char key_hold = 0;
static volatile char key_last = 0;
								 

void key_init() {
  // All pin are input with weak-pullup
  for (uint8_t i = 0; i < 6; i++) {
    gpio_pinmode(key_pin_port_def[i],GPIO_INPUT_PULLUP);
  }
}

uint8_t key_get(uint8_t key_no){
	return gpio_read(key_pin_port_def[key_no-1]);
}
uint8_t key_getpressedkey() {
  uint8_t tmp = key_last;
  key_last = 0;
  return tmp;
}

void key_scan() {
  uint8_t scanresult = 0;
  for (uint8_t i = 0; i < 6; i++) {
    if (!gpio_read(key_pin_port_def[i])) {
	  scanresult = i+1;
    }
  }
  if (key_hold == 0 && scanresult !=0 ) {
    key_last = scanresult; // add scanresult to the buffer
  }
  key_hold = scanresult;
}