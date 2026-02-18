#include "service.h"
__IO uint32_t uwTick;
uint32_t cpuId; 

const char hex_table[] = "0123456789ABCDEF";

void initService(void)
{
  cpuId = SCB->CPUID&0xFFFFFFFFU;
}
// Простейшая функция задержки через NOP 
void nopDelay(int waitTicks)
{
  int i;
  for (i = 0; i < waitTicks; i++) {
    __NOP();
  }
}

/******************SysTimer************************/
// задержка по системному таймеру 
void IncTick(void)
{
    uwTick += 1; 
}

uint32_t GetTick(void)
{
  return uwTick;
}

void SysDelay(uint32_t Delay)
{
  uint32_t tickstart = GetTick();
  uint32_t wait = Delay;

  // Add a freq to guarantee minimum wait 
  if (wait < MAX_DELAY)
  {
    wait += (uint32_t)(1);
  }

  while((GetTick() - tickstart) < wait)
  {
  }
}

void SysTick_Handler()
{
	IncTick(); 	
}

//
// Функция для переворота байтов в 32-битном слове
uint32_t reverseBytes(uint32_t value) {
    return ((value & 0x000000FF) << 24) |
           ((value & 0x0000FF00) << 8) |
           ((value & 0x00FF0000) >> 8) |
           ((value & 0xFF000000) >> 24);

}

// Функция для переворота байтов в 16-битном слове
uint16_t reverseBytes16(uint16_t value) {
    return ((value & 0x00FF) << 8) |
           ((value & 0xFF00) >> 8);

}


void system_hex32(char *out, uint32_t val)
{
	char *p = out + 8;
	*p-- = 0;
	while (p >= out) {
		uint8_t nybble = val & 0x0F;
		if (nybble < 10)
			*p = '0' + nybble;
		else
			*p = 'A' + nybble - 10;
		val >>= 4;
		p--;
	}
} 


// Disable all interrupts
void system_irq_disable(void)
{
        __disable_irq();
        __DSB();
        __ISB();
}


// Enable all interrupts
void system_irq_enable(void)
{
        __enable_irq();
}

uint32_t getCPUID(void)
{
  return cpuId; 
}


/*uint32_t* DWordToHex8(uint32_t num, uint8_t* s) {
    if ((s[0] = '0' + ((num >> 28) & 15)) > '9') s[0] += 'A' - '9' - 1;
    if ((s[1] = '0' + ((num >> 24) & 15)) > '9') s[1] += 'A' - '9' - 1;
    if ((s[2] = '0' + ((num >> 20) & 15)) > '9') s[2] += 'A' - '9' - 1;
    if ((s[3] = '0' + ((num >> 16) & 15)) > '9') s[3] += 'A' - '9' - 1;
    if ((s[4] = '0' + ((num >> 12) & 15)) > '9') s[4] += 'A' - '9' - 1;
    if ((s[5] = '0' + ((num >> 8) & 15)) > '9') s[5] += 'A' - '9' - 1;
    if ((s[6] = '0' + ((num >> 4) & 15)) > '9') s[6] += 'A' - '9' - 1;
    if ((s[7] = '0' + (num & 15)) > '9') s[7] += 'A' - '9' - 1;
    s[8] = 0;

    return s;
}*/
uint8_t intToChar(uint32_t num) {
  return hex_table[num&0xF]; 
}

// 
uint8_t* DWordToHexTable(uint32_t num, uint8_t* s, int num_chars) {
    if (num_chars > 8) {
        num_chars = 8; // Ограничиваем максимальное количество символов до 8
    }

    for (int i = 0; i < num_chars; i++) {
        s[i] = (uint8_t)hex_table[(num >> (((num_chars-1)*4) - (4 * i))) & 15];
    }

   /* if (num_chars < 8) {
        s[num_chars] = 0; // Добавляем завершающий нуль, если количество символов меньше 8
    }*/

    return s;
}

uint8_t* DWordToHexTableFill0(uint32_t num, uint8_t* s, int num_chars) {
    /*if (num_chars > 8) {
        num_chars = 8; // Ограничиваем максимальное количество символов до 8
    }*/

    for (int i = 0; i < num_chars; i++) {
        s[i] = hex_table[(num >> (28 - 4 * i)) & 15];
    }

   /* if (num_chars < 8) {
        s[num_chars] = 0; // Добавляем завершающий нуль, если количество символов меньше 8
    }*/

    return s;
}

/*uint32_t* DWordToHex3(uint32_t num, uint8_t* s) {
    // Проверка, что число в диапазоне от 0 до 0x7FF
    if (num > 0x7FF) {
        return 0;
    }

    // Преобразование числа в шестнадцатеричную строку
    if ((s[0] = '0' + ((num >> 8) & 15)) > '9') s[0] += 'A' - '9' - 1;
    if ((s[1] = '0' + ((num >> 4) & 15)) > '9') s[1] += 'A' - '9' - 1;
    if ((s[2] = '0' + (num & 15)) > '9') s[2] += 'A' - '9' - 1;
    s[3] = 0;

    return s;
}*/

uint8_t byteAciiToHex(uint8_t data)
{
    if (data >= '0' && data <= '9')
        return data - '0';
    if (data >= 'A' && data <= 'F')
        return data - 'A' + 10;
    if (data >= 'a' && data <= 'f')
        return data - 'a' + 10;
    return 0; // Обработка ошибок
 
}
