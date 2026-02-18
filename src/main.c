#include "main.h"
#include <MDR32FxQI_config.h>
#include <MDR32F9Q2I.h>
#include <MDR32FxQI_rst_clk.h>
#include <MDR32FxQI_port.h>
#include <MDR32FxQI_rst_clk.h>
#include <MDR32FxQI_timer.h>

#include "stddef.h"
#include "string.h"

#include "clk.h"
#include "board.h"
#include "lib/service.h"
#include "led.h"
#include "timer.h"
#include "musb.h"
#include "flash.h"




#define SYSCLOCK 80000000U
#define USB_ADR 0x40010000
MDR_USB_TypeDef *mUsb; 

bool fl_usb_send = false;

uint32_t current_time = 0; 

uint32_t prev_time_tick = 0; 
uint8_t usb_msg_buf[64];
uint32_t size_rx_data; 


// тестовый режим, вкл режим эхо по usb
#define TEST_MODE_USB

void Timer3_IRQHandler()
{
	if (TIMER_GetITStatus(MDR_TIMER3, TIMER_STATUS_CNT_ZERO)==SET)
	{
		TIMER_ClearITPendingBit(MDR_TIMER3, TIMER_STATUS_CNT_ZERO); 
	}
	
}


void usb_to_rs_handler(const uint8_t *data, uint32_t size, void *user_data)
{
    /*if (size < sizeof(can_frame)) {
        return;  // Некорректный размер
    }

    // Прямое копирование в структуру CAN (без парсинга!)
    can_frame frame;
    memcpy(&frame, data, sizeof(can_frame));
    
    // Отправка в шину CAN
    can_send(&frame);*/
}

void usb_echo_handler(const uint8_t *data, uint32_t size, void *user_data)
{
    if (size <= 64) {
        memcpy(usb_msg_buf, data, size);
		size_rx_data = size;
        fl_usb_send = true;  // Флаг для отправки в основном цикле
    }
}


int main(){
	SystemInit(); 
	//инициализация тактовой частоты 
	if( !initClk() ) { while(1) {} }

	mUsb = (MDR_USB_TypeDef*)USB_ADR;
	SystemCoreClockUpdate();

	// системный таймер 
	SysTick_Config(SYSCLOCK/1000); 
	//init Nvic 
	SCB->AIRCR = 0x05FA0000 | ((uint32_t)0x500); 
	SCB->VTOR = 0x08000000; 
	//disable all interrupt 
	NVIC->ICPR[0] = 0xFFFFFFFF; 
	NVIC->ICER[0] = 0xFFFFFFFF; 
	// начальное состояние железа 
	initService();
	boardInit();
	initSerialNumber();
	
	initMUSB(); 
	initTimer();


	/*
		// Пример: отправка 200 байт через CDC
	uint8_t buffer[200] = { ... };
	uint32_t total = 200;
	uint32_t sent = 0;

	while (sent < total) {
		uint32_t chunk = MIN(64, total - sent);
		CDC_Transmit_FS(&buffer[sent], chunk);  // Ваша функция отправки
		sent += chunk;
		// Ждём готовности эндпоинта (обычно через флаг в прерывании)
		while (!ep_ready_for_next_packet());
	}*/
	
	//NVIC_EnableIRQ(SysTick_IRQn); 
	//NVIC_EnableIRQ(Timer3_IRQn); 
	//NVIC_EnableIRQ(CAN1_IRQn);
	//NVIC_SetPriority(CAN1_IRQn, 3); 
	//NVIC_SetPriority(Timer3_IRQn, 5); 
	NVIC_SetPriority(USB_IRQn, 0);

	//Однократно промигиваем при включении
	led_set(LED_GREEN, true);
	led_set(LED_RED, true);
	led_blink_one_shot(LED_GREEN, 100, GetTick());
	led_blink_one_shot(LED_RED, 100, GetTick());
	
	#ifdef TEST_MODE_USB
		set_usb_rx_callback(usb_echo_handler, NULL);
	#else
		set_usb_rx_callback(usb_to_rs_handler, NULL);
	#endif

	while (1)
	{
		cdc_process();
		
		if(USB_CDC_SendDataReady()==USB_SUCCESS)
		{
			if(fl_usb_send)
			{
				system_irq_disable();
				USB_Result result = USB_CDC_SendData((uint8_t *)usb_msg_buf, size_rx_data); 
				system_irq_enable(); 
				if(result==USB_SUCCESS)
				{
					if (size_rx_data == 64) {
						// Отправляем ZLP для завершения передачи
						while (USB_CDC_SendDataReady() != USB_SUCCESS);
						USB_CDC_SendData(NULL, 0);
					}
					fl_usb_send = false;
					led_blink_one_shot(LED_GREEN, 100, GetTick());	
				}	
			}
		}
		current_time = GetTick();
		uint32_t elapsed = current_time-prev_time_tick;
		if(elapsed>500)
		{
			prev_time_tick = current_time;
			led_toggle(LED_RED);
		}

		led_blink(LED_RED, GetTick()); 
		led_blink(LED_GREEN, GetTick());
		
	}
}
