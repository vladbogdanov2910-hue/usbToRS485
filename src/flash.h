#ifndef INC_FLASH_H_
#define INC_FLASH_H_


#include "MDR32F9Q2I.h"
#include "MDR32FxQI_rst_clk.h"
#include "MDR32FxQI_port.h"
#include "lib/gpio.h"
#include "lib/service.h"
#include "MDR32FxQI_utils.h"
#include "MDR32FxQI_eeprom.h"

#define ID_ADDR (0x08003000)

void initSerialNumber(void);
uint32_t readSerialNumber(void); 


#endif /* INC_FLASH_H_ */