#include "unity.h"
#include "led.h"
#include "mocks/gpio_mock.h"

// ТОЛЬКО тестовые функции, БЕЗ main, setUp, tearDown!
void test_led_init_should_call_gpio_init(void){
    TEST_ASSERT_EQUAL_UINT32(0, gpio_init_count); 
    led_init(LED_RED); 
    TEST_ASSERT_EQUAL_UINT32(1, gpio_init_count);
}

void test_led_set_should_write_pin(void){
    led_set(LED_RED, true);
    TEST_ASSERT_TRUE(gpio_last_write);

    led_set(LED_RED, false);
    TEST_ASSERT_FALSE(gpio_last_write);
}


