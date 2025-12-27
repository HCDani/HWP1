//Author: Dániel Hock
//Date: 23/02/2025

#include "led.h"
#include <includes.h>

#define LED_BIT0 PA0
#define LED_BIT1 PA1
#define LED_BIT2 PA2
#define LED_BIT3 PA3
#define LED_BIT4 PA4
#define LED_BIT5 PA5
#define LED_BIT6 PA6
#define LED_BIT7 PA7

#define LED_DDR DDRA
#define LED_PORT PORTA

void led_init(){

	LED_DDR  |= (1<<LED_BIT0)|(1<<LED_BIT1)|(1<<LED_BIT2)|(1<<LED_BIT3)|(1<<LED_BIT4)|(1<<LED_BIT5)|(1<<LED_BIT6)|(1<<LED_BIT7); //Output
	LED_PORT |= (1<<LED_BIT0)|(1<<LED_BIT1)|(1<<LED_BIT2)|(1<<LED_BIT3)|(1<<LED_BIT4)|(1<<LED_BIT5)|(1<<LED_BIT6)|(1<<LED_BIT7); //turnOff (Active Low)

}

void led_set(uint8_t led_no, uint8_t state){
	if(state){
		led_turnOn(led_no);
	} else {
		led_turnOff(led_no);
	}
}

void led_turnOn(uint8_t led_no){//Active low
	switch (led_no)
	{
		case 0:
		LED_PORT&=~((1<<LED_BIT0));
		break;
		case 1:
		LED_PORT&=~((1<<LED_BIT1));
		break;
		case 2:
		LED_PORT&=~((1<<LED_BIT2));
		break;
		case 3:
		LED_PORT&=~((1<<LED_BIT3));
		break;
		case 4:
		LED_PORT&=~((1<<LED_BIT4));
		break;
		case 5:
		LED_PORT&=~((1<<LED_BIT5));
		break;
		case 6:
		LED_PORT&=~((1<<LED_BIT6));
		break;
		case 7:
		LED_PORT&=~((1<<LED_BIT7));
		break;
	}

}

void led_turnOff(uint8_t led_no){//active low
	switch (led_no)
	{
		case 0:
		LED_PORT|=((1<<LED_BIT0));
		break;
		case 1:
		LED_PORT|=((1<<LED_BIT1));
		break;
		case 2:
		LED_PORT|=((1<<LED_BIT2));
		break;
		case 3:
		LED_PORT|=((1<<LED_BIT3));
		break;
		case 4:
		LED_PORT|=((1<<LED_BIT4));
		break;
		case 5:
		LED_PORT|=((1<<LED_BIT5));
		break;
		case 6:
		LED_PORT|=((1<<LED_BIT6));
		break;
		case 7:
		LED_PORT|=((1<<LED_BIT7));
		break;
	}

}

void led_toggle(uint8_t led_no){
	switch (led_no)
	{
		case 0:
		LED_PORT^=((1<<LED_BIT0));
		break;
		case 1:
		LED_PORT^=((1<<LED_BIT1));
		break;
		case 2:
		LED_PORT^=((1<<LED_BIT2));
		break;
		case 3:
		LED_PORT^=((1<<LED_BIT3));
		break;
		case 4:
		LED_PORT^=((1<<LED_BIT4));
		break;
		case 5:
		LED_PORT^=((1<<LED_BIT5));
		break;
		case 6:
		LED_PORT^=((1<<LED_BIT6));
		break;
		case 7:
		LED_PORT^=((1<<LED_BIT7));
		break;
	}
}
void led_bar(uint8_t length) {
	LED_PORT=(0xff>>(8-length));
}
