#ifndef _GPIO_H_
#define _GPIO_H_

#include "MDR32F9Q2I.h"
#include "service.h"


typedef struct 
{
    MDR_PORT_TypeDef * MDR_PORTx;
    uint32_t pinMask;
    bool active_state; 
} gpio_pin_t;

// инициализация пина как выход
void GPIO_InitOutput(gpio_pin_t * pin);
// инициализация пина как вход
void GPIO_InitInput(gpio_pin_t * pin);
// записать состояние
void GPIO_WritePin(gpio_pin_t * pin, bool state);
// переключить состояние на противоположное
void GPIO_TogglePin(gpio_pin_t * pin);
// прочитать состояние
bool GPIO_ReadPin(gpio_pin_t * pin);


#endif // _GPIO_H_
