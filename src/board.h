//board.h
#ifndef _BOARD_H_
#define _BOARD_H_

#include "MDR32F9Q2I.h"


//LED
// период мигания светодиодов по умолчанию
#define LED_BLINK_PERIOD 0
// предыдущее время мигания
#define LED_PREV_TIME_READ 0
// флаги 
#define LED_ONE_SHOT    false // флаг однократного мигания
// тут двояко, потому как:
// 1) есть сигал зажигания свеодиода из схемы (1 или 0)
// 2) есть состояние светодиода по умолчанию (светит или нет)
// 3) если информировать миганием то нужно либо  
// - гасить зажженный по умолчанию, 
// - либо включать зажженный по умолчанию 
// - (красный и зеленый светодиоды состояние изначально противоположное) 
// 4) светодиод можно использовать как горящий и нет
// поэтому название флага не однозначно но выбрать режим позволяет
#define LED_ACTIVE_HIGH true // флаг включение высоким уровнем
#define LED_ACTIVE_LOW false // флаг включение низким уровнем


//LED_TABLE (name, port, pin, active_state, one_shot, blink_prev_time, period)
#define LED_TABLE(ENTRY) \
    ENTRY(RED, MDR_PORTE, 1, LED_ACTIVE_HIGH, LED_ONE_SHOT, LED_PREV_TIME_READ, LED_BLINK_PERIOD) \
    ENTRY(GREEN, MDR_PORTD, 7, LED_ACTIVE_LOW, LED_ONE_SHOT, LED_PREV_TIME_READ, LED_BLINK_PERIOD) 



//RS485_TX pin3-F1
#define RS485_TX_PORT     (MDR_PORTF)
#define RS485_TX_PIN_Pos  (1)

//RS485_RX pin2-F0
#define RS485_RX_PORT     (MDR_PORTF)
#define RS485_RX_PIN_Pos  (0)

//RS485_DIR pin26-E0
#define RS485_DIR_PORT     (MDR_PORTE)   
#define RS485_DIR_PIN_Pos  (0)

//USB_DP pin9
//USB_DN pin10

void boardInit(void);

#endif // _BOARD_H_
