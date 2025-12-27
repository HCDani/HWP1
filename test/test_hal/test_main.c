#include <unity.h>
#include <led.h>
#include <key.h>
#include <tmp36.h>
#include <adc.h>
#include <includes.h>
#include "../fff.h"


#ifndef PIO_UNIT_TESTING
#endif

DEFINE_FFF_GLOBALS 

//Clean the project before testing. Sometimes it doesn't recognizes the test cases.

void setUp(void) {
  // set stuff up here
}

void tearDown(void) {
  // clean stuff up here
}

void test_led(void){
  led_init();
  TEST_ASSERT_EQUAL(255,DDRA);
  TEST_ASSERT_EQUAL(255,PORTA);
  led_set(2,1);
  TEST_ASSERT_EQUAL(251,PORTA);
}

void test_key(void){
  key_init();
  TEST_ASSERT_EQUAL(0,DDRC);
  TEST_ASSERT_EQUAL(0x3f,PORTC);
  PINC=0x3d;
  TEST_ASSERT_EQUAL(0,key_get(1));
  TEST_ASSERT_EQUAL(1,key_get(2));
}

FAKE_VOID_FUNC(tmp36_callback, int16_t);

extern void tmp36_adc_callback();

void test_tmp36(void){
  tmp36_init(tmp36_callback);
  TEST_ASSERT_EQUAL(1,DDRG&1);
  TEST_ASSERT_EQUAL(1,PORTG&1);
  tmp36_read();
  TEST_ASSERT_EQUAL(0xa7,ADMUX);
  TEST_ASSERT_EQUAL(0x20,ADCSRA&0x20);
  ADCL = 44; //300-256
  ADCH = 1; //256
  tmp36_adc_callback();
  TEST_ASSERT_EQUAL(300,tmp36_callback_fake.arg0_val);
}

void test_conversion(void){
  TEST_ASSERT_EQUAL(0,tmp36_convert_to_centigrade(200));
  TEST_ASSERT_EQUAL(250,tmp36_convert_to_centigrade(300));
  TEST_ASSERT_EQUAL(500,tmp36_convert_to_centigrade(400));

}

int runUnityTests(void) {
  UNITY_BEGIN();
  RUN_TEST(test_led);
  RUN_TEST(test_key);
  return UNITY_END();
}

int main(void) {
  return runUnityTests();
}
void setup() {

  runUnityTests();
}
void loop() {}