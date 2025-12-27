#include <stdint.h>

void tmp36_init(void (*user_function)(int16_t));

// start sensor read
void tmp36_read();

//convert raw adc value to centigrade
int16_t tmp36_convert_to_centigrade(int16_t adc_value);