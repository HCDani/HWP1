//Author: Dániel Hock
//Date: 23/02/2025
#include <includes.h>
#include <avr/eeprom.h>
#include <key.h>
#include <led.h>
#include <tim0.h>
#include <adc.h>
#include <tmp36.h>
#include <serial.h>
#include <display.h>
#include <keypad.h>
#include <servo.h>

uint16_t tmp36_value = 0;
volatile uint8_t tmp36_refresh = 0;
// 0 == current_temperature, 1 == tlow , 2 == thigh
uint8_t display_state = 0;
uint8_t t_low = 0;
uint8_t t_high = 0;
char typedvalue[8] = "";
uint8_t display_update_counter = 0;

// https://stackoverflow.com/questions/10279718/append-char-to-string-in-c
void strcat_c (char *str, char c) {
  for (;*str;str++); // note the terminating semicolon here. 
  *str++ = c; 
  *str++ = 0;
}

// Called from ADC finished ISR
void main_tmp36_callback(int16_t adc_value) {
  tmp36_value = adc_value;
  tmp36_refresh = 1;
}

// called once in every second
void main_timer_callback() {
  tmp36_read();
}

void millis_timer_callback() {
  keypad_scan();
  key_scan();
}

int main() {
  t_low = eeprom_read_byte((uint8_t*)0);
  if (t_low <10 || t_low > 100) { // failsafe
    t_low=30;
  }
  t_high = eeprom_read_byte((uint8_t*)1);
  if (t_high <10 || t_high > 100) {  // failsafe
    t_high=37;
  }

  key_init();
  led_init();
  serial_init();
  init_matrix_keyboard();
  init_timer0();
  printf("main started.\r\n");

  tmp36_init(main_tmp36_callback);
  periodic_task_init(main_timer_callback,1000);
  millis_task_init(millis_timer_callback);
  display_init();
  servo_init();
  servo_enable(true);
  while (!tmp36_refresh); // wait for the first temperature reading
  display_state = 0;
  display_update_counter = 0;
  led_turnOn(2); led_turnOff(1); led_turnOff(0);

  // Main loop runs at most 1kHz
  int16_t tmp36_grade = 0;
  while(1) { // super-loop architecture https://en.wikibooks.org/wiki/Embedded_Systems/Super_Loop_Architecture
    // measured temperature refresh
    if (tmp36_refresh) {
      printf("tr:%ld;",millis());
      int16_t tmp36_centigrade = 0;
      cli();
      tmp36_centigrade = tmp36_value;
      tmp36_refresh = 0;
      sei();
      printf("%d:",tmp36_centigrade);
      tmp36_centigrade = tmp36_convert_to_centigrade(tmp36_centigrade);
      tmp36_grade = tmp36_centigrade/10;
      printf("%d:%d\r\n",tmp36_centigrade,tmp36_grade);
    }

    // control loop
    if (tmp36_grade<t_low) { // pump off, valve on (TBH: the valve should be open when the pump is running for the brine to be able to flow)
      led_turnOff(5); // pump ,led is indexed from 0 in sw
      led_turnOn(6);
      servo_set(-90);
    } else if (tmp36_grade>t_high) {
      led_turnOn(5);
      led_turnOff(6);
      servo_set(90);
    }

    // display handling
    if (display_update_counter==0) {
      display_update_counter = 100; // display updated only 10 times in a second
      if (display_state == 0) { // current temperature display
        display_uint(tmp36_grade);
      } else if (display_state == 1) {
        if (typedvalue[0] != 0) { // input buffer is not empty
          display_uint(atoi(typedvalue));
        } else {
          display_uint(t_low);
        }
      } else if (display_state == 2) {
        if (typedvalue[0] != 0) {
          display_uint(atoi(typedvalue));
        } else {
          display_uint(t_high);
        }
      }
    } else {
      display_update_counter--;
    }
    
    // switch handling
    uint8_t bkey = key_getpressedkey();
    if (bkey !=0) {
      printf("b %d b",bkey);
      if (bkey == 1) {
        memset(typedvalue, 0, sizeof typedvalue); // reset the input buffer
        display_state = 1;
        led_turnOn(0); led_turnOff(1); led_turnOff(2);
      } else if (bkey == 2) {
        memset(typedvalue, 0, sizeof typedvalue); // reset the input buffer
        display_state = 2;
        led_turnOn(1); led_turnOff(0); led_turnOff(2);
      } else if (bkey == 3) {
        display_state = 0;
        led_turnOn(2); led_turnOff(1); led_turnOff(0);
      }
      display_update_counter = 0; // requests immediate display refresh
    }

    //keypad handling
    char key = getxkey();
    if (key != 0 && display_state != 0) {
      if (strlen(typedvalue)<3 && key>='0' && key <= '9') {
        strcat_c (typedvalue, key);
      } else if (key == '*') {
        display_state = 0;
        led_turnOn(2); led_turnOff(1); led_turnOff(0);
      } else if (key == '#') {
        display_state = 0;
        led_turnOn(2); led_turnOff(1); led_turnOff(0);
        if (display_state == 1) {
          t_low = atoi(typedvalue);
          eeprom_write_byte((uint8_t*)0, t_low);
        } else if (display_state == 2) {
          t_high = atoi(typedvalue);
          eeprom_write_byte((uint8_t*)1, t_high);
        }
      }
    }
    
    delay_ms(1);
  }
}