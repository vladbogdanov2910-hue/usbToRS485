#ifndef _SERVICE_H_
#define _SERVICE_H_

#include <MDR32FxQI_config.h>
#include <MDR32F9Q2I.h>
#include <MDR32FxQI_rst_clk.h>
#include <MDR32FxQI_port.h>
#include <MDR32FxQI_rst_clk.h>
#include <MDR32FxQI_can.h>
#include "stdbool.h"

#define UNUSED(X) (void)X      /* To avoid gcc/g++ warnings */
#define MAX_DELAY      0xFFFFFFFFU

#define SET_BIT(REG, BIT) ((REG) |= (BIT))
#define CLEAR_BIT(REG, BIT) ((REG) &= ~(BIT))
#define READ_BIT(REG, BIT) ((REG) & (BIT))
#define CLEAR_REG(REG) ((REG) = (0x0))

#define MODIFY_REG(REG, CLEARMASK, SETMASK) WRITE_REG((REG), (((READ_REG(REG)) & (~(CLEARMASK))) | (SETMASK)))
#define WRITE_REG(REG, VAL)  ((REG) = (VAL))
#define READ_REG(REG)  ((REG))
#define MODIFY_REG(REG, CLEARMASK, SETMASK)  WRITE_REG((REG), (((READ_REG(REG)) & (~(CLEARMASK))) | (SETMASK)))

void initService(void);

void nopDelay(int waitTicks);
void SysDelay(uint32_t Delay); 
uint32_t GetTick(void); 

uint32_t reverseBytes(uint32_t value); 
uint16_t reverseBytes16(uint16_t value);

void system_hex32(char *out, uint32_t val);
// Disable all interrupts
void system_irq_disable(void);
// Enable all interrupts
void system_irq_enable(void);


uint32_t getCPUID(void);
/*uint32_t* DWordToHex8(uint32_t num, uint8_t* s);
uint32_t* DWordToHex3(uint32_t num, uint8_t* s);*/
uint8_t* DWordToHexTable(uint32_t num, uint8_t* s, int num_chars);
typedef union {
    uint32_t value;    // 32-битное число
    uint8_t bytes[4];  // Массив из 4 байт
} ByteToUint32;


typedef union {
    CAN_DataTypeDef data;
    uint8_t bytes[8];
} ByteToCanTxData; 

uint8_t byteAciiToHex(uint8_t data);
uint8_t intToChar(uint32_t num);

#endif // _SERVOCE_H_
