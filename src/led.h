// led.h
#ifndef _LED_H_
#define _LED_H_

#include "MDR32F9Q2I.h"
#include "MDR32FxQI_rst_clk.h"
#include "MDR32FxQI_port.h"
#include "stdbool.h"
#include "lib/gpio.h"
#include "board.h"


typedef enum {
    LED_NONE = -1,
    #define ENTRY(name, port, pin, active_state, one_shot, prev_time, blink_period) LED_##name,
    LED_TABLE(ENTRY)
    #undef ENTRY
    LED_COUNT
} led_id_t;


typedef struct {
    gpio_pin_t pin; 
    bool one_shot;
    uint32_t blink_prev_time;
    uint32_t period;
    bool current_state; 
}led_config_t;


extern led_config_t led_configs[LED_COUNT]; 

//  инициализация
void led_init(led_id_t led);
//  установить состояние  
void led_set(led_id_t led, bool state);
//  переключить состояние  
void led_toggle(led_id_t led); 
//  установить период мигания
//  0 - выключено 
//  не равно нулю - включено 
void led_period(led_id_t led, uint32_t period_ms, uint32_t current_time);
//   мигание
void led_blink(led_id_t led, uint32_t current_time);
// взведение флага однократного мигания 
void led_blink_one_shot(led_id_t led, uint32_t period_ms, uint32_t current_time); 


#endif //_LED_H