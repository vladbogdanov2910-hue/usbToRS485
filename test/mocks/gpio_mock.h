#pragma once
#include <stdint.h>
#include <stdbool.h>
#include "../../src/lib/gpio.h"



// глобальные переменные для проверки состояния
// out
extern uint32_t gpio_init_count; 
extern bool gpio_last_write; 
extern uint32_t gpio_toggle_count; 

extern uint32_t gpio_init_input_count;
extern uint32_t gpio_read_count;
extern bool gpio_value_read;  // для задания состояния чтения 

// input
void GPIO_InitOutput(gpio_pin_t *pin); 
void GPIO_WritePin(gpio_pin_t *pin, bool state);
void GPIO_TogglePin(gpio_pin_t *pin);

void GPIO_InitInput(gpio_pin_t *pin);
bool GPIO_ReadPin(gpio_pin_t *pin);

