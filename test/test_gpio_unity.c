#include "unity.h"
#include "lib/gpio.h"
#include "mocks/gpio_mock.h"

static gpio_pin_t test_pin = {
    .MDR_PORTx = MDR_PORTE,
    .pinMask = 1 << 1,
    .active_state = 1
};

// ТОЛЬКО тестовые функции, БЕЗ main, setUp, tearDown!
void test_GPIO_InitOutput_should_call_gpio_increment_counter(void){
    TEST_ASSERT_EQUAL_UINT32(0, gpio_init_count); 
    GPIO_InitOutput(&test_pin); 
    TEST_ASSERT_EQUAL_UINT32(1, gpio_init_count);
}

void test_GPIO_WritePin_should_store_state(void){
    GPIO_WritePin(&test_pin, true);
    TEST_ASSERT_TRUE(gpio_last_write);
    GPIO_WritePin(&test_pin, false);
    TEST_ASSERT_FALSE(gpio_last_write);
}

void test_GPIO_TogglePin_should_increment_counter(void) {
    TEST_ASSERT_EQUAL_UINT32(0, gpio_toggle_count);
    GPIO_TogglePin(&test_pin);
    TEST_ASSERT_EQUAL_UINT32(1, gpio_toggle_count);
}

void test_GPIO_InitInput_should_call_gpio_increment_counter(void){
    TEST_ASSERT_EQUAL_UINT32(0, gpio_init_input_count); 
    GPIO_InitInput(&test_pin); 
    TEST_ASSERT_EQUAL_UINT32(1, gpio_init_input_count);
}

void test_GPIO_ReadPin_should_read_state(void){
    gpio_value_read = true;
    bool read = GPIO_ReadPin(&test_pin);
    TEST_ASSERT_TRUE(read);

    gpio_value_read = false;
    read = GPIO_ReadPin(&test_pin);
    TEST_ASSERT_FALSE(read);

    TEST_ASSERT_EQUAL_UINT32(2, gpio_read_count); 
}