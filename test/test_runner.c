#include "unity.h"
#include "mocks/gpio_mock.h"  // для доступа к переменным мока

// Объявляем внешние тестовые функции
void test_led_init_should_call_gpio_init(void);
void test_led_set_should_write_pin(void);
void test_GPIO_InitOutput_should_call_gpio_increment_counter(void);
void test_GPIO_WritePin_should_store_state(void);
void test_GPIO_TogglePin_should_increment_counter(void);
void test_GPIO_InitInput_should_call_gpio_increment_counter(void);
void test_GPIO_ReadPin_should_read_state(void);

void setUp(void) {
    // ЕДИНСТВЕННЫЙ setUp для всех тестов
    gpio_init_count = 0;
    gpio_toggle_count = 0;
    gpio_last_write = false;
    gpio_read_count = 0;
    gpio_init_input_count = 0;
    gpio_value_read = false;
}

void tearDown(void) {
    // ЕДИНСТВЕННЫЙ tearDown
}

int main(void) {
    UNITY_BEGIN();
    
    // LED тесты
    RUN_TEST(test_led_init_should_call_gpio_init);
    RUN_TEST(test_led_set_should_write_pin);
    
    // GPIO тесты
    RUN_TEST(test_GPIO_InitOutput_should_call_gpio_increment_counter);
    RUN_TEST(test_GPIO_WritePin_should_store_state);
    RUN_TEST(test_GPIO_TogglePin_should_increment_counter);
    RUN_TEST(test_GPIO_InitInput_should_call_gpio_increment_counter);
    RUN_TEST(test_GPIO_ReadPin_should_read_state);
    
    return UNITY_END();
}