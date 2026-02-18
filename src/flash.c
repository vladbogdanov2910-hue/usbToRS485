#include "flash.h"

uint32_t serialNumber = 0;
#define SIZE_SERIAL_NUMBER_CHAR 8
uint8_t serial_descriptor[0x12];

//const uint32_t myConstant __attribute__((at(ID_ADDR))) = 0xABCD1234;
//int myvar __attribute__((section(".mySection"))) = 0x00000000;

/*// Строковый дескриптор для серийного номера
const uint8_t serial_descriptor[] = {
    0x12,                       // bLength: Размер дескриптора в байтах
    0x03,                       // bDescriptorType: Тип дескриптора (3 для строкового дескриптора)
    '0', 0x00,                  // '1'
    '0', 0x00,                  // '2'
    '0', 0x00,                  // '3'
    '0', 0x00,                  // '4'
    '0', 0x00,                  // '5'
    '0', 0x00,                  // '6'
    '0', 0x00,                  // '7'
    '0', 0x00,                  // '8'
};*/

void initSerialNumber(void)
{
    DELAY_Init(DELAY_MODE_PROGRAM); 
    serialNumber = 0xFFFF; //*(uint32_t *)ID_ADDR; 
    ///serialNumber = EEPROM_ReadWord(ID_ADDR, EEPROM_Main_Bank_Select); 
    serial_descriptor[0] = 0x12;
    serial_descriptor[1] = 0x03;
    serial_descriptor[2] = intToChar((serialNumber>>28)&0x0F); 
    serial_descriptor[3] = 0; 
    serial_descriptor[4] = intToChar((serialNumber>>24)&0x0F);//2
    serial_descriptor[5] = 0; 
    serial_descriptor[6] = intToChar((serialNumber>>20)&0x0F);//3
    serial_descriptor[7] = 0; 
    serial_descriptor[8] = intToChar((serialNumber>>16)&0x0F);//4
    serial_descriptor[9] = 0; 
    serial_descriptor[10] = intToChar((serialNumber>>12)&0x0F);//5
    serial_descriptor[11] = 0; 
    serial_descriptor[12] = intToChar((serialNumber>>8)&0x0F);//6
    serial_descriptor[13] = 0; 
    serial_descriptor[14] = intToChar((serialNumber>>4)&0x0F);//7
    serial_descriptor[15] = 0; 
    serial_descriptor[16] = intToChar((serialNumber>>0)&0x0F);//8
    serial_descriptor[17] = 0; 
}

uint32_t readSerialNumber(void)
{
    return serialNumber;
}

