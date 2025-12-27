#ifdef WINDOWS_TEST
void cli();
void sei();
#include <mock_led.h>
#include <mock_key.h>
#include <mock_tim0.h>
#include <mock_tmp36.h>
#include <mock_adc.h>
#else
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#endif

#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h> 