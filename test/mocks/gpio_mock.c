#include "gpio_mock.h"

bool gpio_last_write = false;
uint32_t gpio_toggle_count = 0;
uint32_t gpio_init_count = 0;
uint32_t gpio_init_input_count = 0;
uint32_t gpio_read_count = 0;
bool gpio_value_read = false;

void GPIO_InitOutput(gpio_pin_t *pin){
    (void)pin;
    gpio_init_count++;
}

void GPIO_WritePin(gpio_pin_t *pin, bool state){
    (void)pin;
    gpio_last_write = state;
}

void GPIO_TogglePin(gpio_pin_t *pin){
    (void)pin;
    gpio_toggle_count++;
}

void GPIO_InitInput(gpio_pin_t *pin){
    (void)pin;
    gpio_init_input_count++;
}

bool GPIO_ReadPin(gpio_pin_t *pin){
    (void)pin;
    gpio_read_count++;
    return gpio_value_read;
}