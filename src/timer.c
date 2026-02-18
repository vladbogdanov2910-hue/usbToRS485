#include "timer.h"
TIMER_CntInitTypeDef sTIM_CntInit;

void initTimer(void)
{
    //example 
    /* Configure TIMER1 pins: CH1, CH1N, CH2, CH2N, CH3 */
    /* Configure PORTA pins 1, 2, 3, 4, 5 */
    /*PORT_StructInit(&PORT_InitStructure);
    PORT_InitStructure.PORT_Pin   = (PORT_Pin_1 | PORT_Pin_2 | PORT_Pin_3 |
                                     PORT_Pin_4 | PORT_Pin_5);
    PORT_InitStructure.PORT_OE    = PORT_OE_OUT;
    PORT_InitStructure.PORT_FUNC  = PORT_FUNC_ALTER;
    PORT_InitStructure.PORT_MODE  = PORT_MODE_DIGITAL;
    PORT_InitStructure.PORT_SPEED = PORT_SPEED_FAST;
    PORT_Init(MDR_PORTA, &PORT_InitStructure); */

    // timer 
    RST_CLK_PCLKcmd(RST_CLK_PCLK_TIMER3, ENABLE);
    //Делитель тактовой частоты ядра на таймер регистр MDR_RST_CLK->TIM_CLOCK
    TIMER_BRGInit(MDR_TIMER3, TIMER_HCLKdiv1);

    TIMER_DeInit(MDR_TIMER3);
    /* Initializes the TIMERx Counter */

    //Делитель частоты при счете основного счетчика PSG
    sTIM_CntInit.TIMER_Prescaler = 1600-1; //20us
    //Основание счета основного счетчика ARR
    sTIM_CntInit.TIMER_Period = 49999; 
    //Режим счета основного счетчика, фиксированное направление 
    // MDR_TIMERx->CNTRL [7..6] биты(CNT_MODE)
    sTIM_CntInit.TIMER_CounterMode = TIMER_CntMode_ClkFixedDir; 
    //Направление счета основного счетчика: // MDR_TIMERx->CNTRL 3 бит
    sTIM_CntInit.TIMER_CounterDirection = TIMER_CntDir_Up; 
    //Сигналом для изменения CNT, Биты выбора источника событий:
    /// MDR_TIMERx->CNTRL 11..8 биты(EVENT_SEL)
    sTIM_CntInit.TIMER_EventSource = TIMER_EvSrc_TIM_CLK;
    //Частота семплирования данных FDTS:
    /// MDR_TIMERx->CNTRL 5..4 биты(FDTS)
    sTIM_CntInit.TIMER_FilterSampling = TIMER_FDTS_TIMER_CLK_div_1; 
    //Разрешение обновления ARR при завершении счета CNT
    /// MDR_TIMERx->CNTRL 1 бит (ARRB_EN)
    sTIM_CntInit.TIMER_ARR_UpdateMode = TIMER_ARR_Update_Immediately; 

    //Цифровой фильтр на входе ETR.
    // MDR_BRKETR_CNTRL 1 бит (ETR FILTER[3:0])
    sTIM_CntInit.TIMER_ETR_FilterConf = TIMER_Filter_1FF_at_TIMER_CLK;
    //Асинхронный предделитель внешней частоты:    
    // MDR_BRKETR_CNTRL 1 бит (ETRPSC[1:0])
    sTIM_CntInit.TIMER_ETR_Prescaler = TIMER_ETR_Prescaler_None; 
    //Инверсия входа ETR:
    // MDR_BRKETR_CNTRL 1 бит (ETR INV)
    sTIM_CntInit.TIMER_ETR_Polarity = TIMER_ETRPolarity_NonInverted;
    //Инверсия входа BRK:
    // MDR_BRKETR_CNTRL 0 бит (BRK INV)
    sTIM_CntInit.TIMER_BRK_Polarity = TIMER_BRKPolarity_NonInverted; 
    TIMER_CntInit(MDR_TIMER3, &sTIM_CntInit);
   
    TIMER_ITConfig(MDR_TIMER3, TIMER_STATUS_CNT_ZERO, DISABLE); 

    TIMER_Cmd(MDR_TIMER3, ENABLE);
    
}

uint16_t getTimerCnt(void)
{
    return MDR_TIMER3->CNT;
} 

