/**
 * @file tim0.h
 * @brief Timer thing thet handled by tim0 for ATmega2560
 *
 * This file provides the API for initializing Timer0 and attaching user function.
 *
 * @author Laurits Anesen
 * @date September 2023
 */ 
#pragma once
#include <stdint.h>

/**
 * @brief Initialize Timer0 and starts millis counting
 *
*/
void init_timer0();
uint32_t millis();
void delay_ms(uint32_t ms);

/**
 * @brief Attach the user function
 *
 * This function set to call the provided function every XX milliseconds.
 *
 * @param user_function Pointer to the function to be executed
 * @param interval_ms Time interval in milliseconds for the function
 */
void periodic_task_init(void (*user_function)(void), uint32_t interval_ms); 


void millis_task_init(void (*user_function)(void)); 
