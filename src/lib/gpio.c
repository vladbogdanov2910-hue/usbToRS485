#include "gpio.h"
//GPIO
#define PORT_PWR_OFF		(0x0)
#define PORT_PWR_100NS		(0x1)
#define PORT_PWR_20NS		(0x2)
#define PORT_PWR_10NS		(0x3)

#define PORT_FUNC_PRT		(0x0)
#define PORT_FUNC_MAIN		(0x1)
#define PORT_FUNC_ALTER		(0x2)
#define PORT_FUNC_REDEF		(0x3)


void GPIO_InitOutput(gpio_pin_t* pin)
{
    pin->MDR_PORTx->ANALOG |= 1 << pin->pinMask;
	pin->MDR_PORTx->OE 	  |= 1 << pin->pinMask;
	pin->MDR_PORTx->PWR 	  |= PORT_PWR_20NS << (pin->pinMask * 2);
}

void GPIO_InitInput(gpio_pin_t * pin)
{
    pin->MDR_PORTx->ANALOG |= 1 << pin->pinMask;
	pin->MDR_PORTx->OE 	  &= ~(1 << pin->pinMask);
	pin->MDR_PORTx->PWR 	  |= PORT_PWR_OFF << (pin->pinMask * 2);
}

void GPIO_WritePin(gpio_pin_t * pin, bool state)
{
	if(state)//включить 
	{
		// определяем какой уровень является включением и выключением
		(pin->active_state)? (pin->MDR_PORTx->RXTX |= 1 << pin->pinMask) : (pin->MDR_PORTx->RXTX &= ~(1 << pin->pinMask));
	}
	else //выключить
	{   
		// определяем какой уровень является включением и выключением
		(pin->active_state)? (pin->MDR_PORTx->RXTX &= ~(1 << pin->pinMask)) : (pin->MDR_PORTx->RXTX |= 1 << pin->pinMask);
	}
}

void GPIO_TogglePin(gpio_pin_t * pin)
{
		pin->MDR_PORTx->RXTX ^= 1 << pin->pinMask; 
}

bool GPIO_ReadPin(gpio_pin_t * pin)
{
	uint32_t pinMask = (1 << pin->pinMask);
	return (pin->MDR_PORTx->RXTX & pinMask) == pinMask; 
}