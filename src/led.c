#include "led.h"


#define ENTRY(name, port, pin_mask, active_state, one_shot, blink_prev_time, period) \
    { {port, pin_mask, active_state}, one_shot, blink_prev_time, period, false},
    led_config_t led_configs[LED_COUNT] = {
    LED_TABLE(ENTRY)
};
#undef ENTRY

//  инициализация
void led_init(led_id_t led)
{
    if (led < 0 || led >= LED_COUNT) return;
    led_configs[led].current_state = false;
    GPIO_InitOutput(&led_configs[led].pin);
    GPIO_WritePin(&led_configs[led].pin, false);
}
//  установить состояние  
void led_set(led_id_t led, bool state)
{
    if (led < 0 || led >= LED_COUNT) return;
    if (state == led_configs[led].current_state) return;
    GPIO_WritePin(&led_configs[led].pin, state);
    led_configs[led].current_state = state;
}
//  переключить состояние  
void led_toggle(led_id_t led) 
{
    if (led < 0 || led >= LED_COUNT) return;
    led_set(led, !led_configs[led].current_state);
}
//  установить период мигания
void led_period(led_id_t led, uint32_t period_ms, uint32_t current_time)
{
    if (led < 0 || led >= LED_COUNT) return;

    if (period_ms == 0) {
        // Останавливаем мигание, выключаем светодиод
        led_configs[led].period = 0;
        led_configs[led].one_shot = false;
        led_set(led, false);
    } else {
        led_configs[led].period = period_ms >> 1;  
        led_configs[led].blink_prev_time = current_time;
        led_set(led, false);  // Начинаем с выключенного состояния
    }
}
//   мигание
// осуществляется двумя этапами 
// период состоит из двух полупериодов 
// первый этап светодиод выключен
// второй этап светодиод включен
//                    ________________
//  | светодиод выкл. | светодиод вкл.|
//  |_________________|               |
//  
//  |<--полупериод--->|<-полупериод-->|
void led_blink(led_id_t led, uint32_t current_time)
{
    if (led < 0 || led >= LED_COUNT || led_configs[led].period == 0) return;
    
    const uint32_t elapsed = (current_time - led_configs[led].blink_prev_time);
    const uint32_t half_period = led_configs[led].period;
    const uint32_t full_period = (half_period<<1);

    if (elapsed >= full_period) {
        // завершаем цикл 
        led_set(led, false);
        if(led_configs[led].one_shot) {
            led_configs[led].period = 0;
            led_configs[led].one_shot = false;
        }
        led_configs[led].blink_prev_time = current_time;
    }else if (elapsed >= half_period) {
        // включаем светодиод
        led_set(led, true);
    }
}

void led_blink_one_shot(led_id_t led, uint32_t period_ms, uint32_t current_time)
{
    // если светодиода нет или режим однократного мигания запущен выходим
    if(led < 0 || led >= LED_COUNT || led_configs[led].one_shot) return;
    // включаем режим 
    led_configs[led].one_shot = true; 
    //делим по полам что бы получить полупериод
    led_configs[led].period = (period_ms>>1);
    // сохраняем время запуска
    led_configs[led].blink_prev_time = current_time;
    // выключаем светодиод 
    led_set(led, false);
}
