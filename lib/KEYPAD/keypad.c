//Author: Dániel Hock
//Date: 26/04/2025

#include "includes.h"
#include "keypad.h"

// pins 1st row: T0-PD7,OC0B-PG5,OC1B-PB6,OC2B-PH6, OC3B-PE4,ICP4-PL0,OC4B-PH4,T5-PL2 ; OC5A-PL3,OC5C-PL5
//                  R1,R2,R3,R4 C1,C2,C3,C4
static pindef pin_port_def[8] = {{&PORTD,&DDRD,&PIND,PD7},{&PORTG,&DDRG,&PING,PG5},{&PORTB,&DDRB,&PINB,PB6},{&PORTH,&DDRH,&PINH,PH6},
                                 {&PORTE,&DDRE,&PINE,PE4},{&PORTL,&DDRL,&PINL,PL0},{&PORTH,&DDRH,&PINH,PH4},{&PORTL,&DDRL,&PINL,PL2}};

static char key_chars[4][4] = {            // The symbols of the keys
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};
static volatile uint8_t currentstate = 0;
static volatile char scanresult = '\0';
static volatile char hold = 0;
static volatile char lastKey = 0;

void init_matrix_keyboard() {
  // All pin are input with weak-pullup
  for (uint8_t r = 0; r < 8; r++) {
    gpio_pinmode(pin_port_def[r],GPIO_INPUT_PULLUP);
  }
}

// called from ISR, 1ms , full scan 8ms.
void keypad_scan() {
  uint8_t actrow=currentstate>>1;
  uint8_t phase=currentstate&1;
  if (phase ==0 ) { //actively pull down the current row
    *(pin_port_def[actrow].ddr) |= (1 << pin_port_def[actrow].pin);
    *(pin_port_def[actrow].port) &= ~(1 << pin_port_def[actrow].pin);
  } else {
    for (uint8_t c = 4; c < 8; c++) {
      if (!(*(pin_port_def[c].pinp) & (1 << pin_port_def[c].pin))) {
        //uint8_t keynum=(actrow*4)+c-4;
        scanresult = key_chars[actrow][c-4];
        //printf("sr: %c\r\n",scanresult);
      }
    }
    *(pin_port_def[actrow].ddr)  &= ~(1 << pin_port_def[actrow].pin);
    *(pin_port_def[actrow].port) |= (1 << pin_port_def[actrow].pin);
  }
  currentstate = (currentstate+1)%8;
  
  if (currentstate==0) { // End of a full scan loop
    if (hold == 0 && scanresult !=0 ) {
      lastKey = scanresult; // add scanresult to the buffer
    }
    hold = scanresult;
    scanresult = 0;
  }

}

uint8_t getxkey() {
  uint8_t tmp = lastKey;
  lastKey = 0;
  return tmp;
}