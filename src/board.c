#include "board.h"
#include "led.h"

void boardInit(void)
{
    // инициализация тактирования портов 
    //RST_CLK_PCLKcmd(RST_CLK_PCLK_PORTA, ENABLE);
    //RST_CLK_PCLKcmd(RST_CLK_PCLK_PORTB, ENABLE);
    //RST_CLK_PCLKcmd(RST_CLK_PCLK_PORTC, ENABLE);
    RST_CLK_PCLKcmd(RST_CLK_PCLK_PORTD, ENABLE);
    RST_CLK_PCLKcmd(RST_CLK_PCLK_PORTE, ENABLE);
    RST_CLK_PCLKcmd(RST_CLK_PCLK_PORTF, ENABLE);

    led_init(LED_RED); 
    led_init(LED_GREEN);
}
