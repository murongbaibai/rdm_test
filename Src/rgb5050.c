#include "main.h"

/**
 * PA2 TIM2_CH3
 * 
 * T0H : 0.2us
 * T0L : 0.8us
 * T1H : 0.8us
 * T1L : 0.2us
 * Reset : >200us
 */
TIM_HandleTypeDef htim2;
DMA_HandleTypeDef hdma_tim2_ch3;
static uint8_t rgb_buf[RGB_BUF_SIZE] = {0};
void rgb5050_init(void)
{
    __HAL_RCC_DMA_CLK_ENABLE();
    __HAL_RCC_TIM2_CLK_ENABLE();

    // GPIO
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_PIN_2;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Alternate = GPIO_AF2_TIM2;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    // TIM2_CH3 0.72MHZ
    TIM_OC_InitTypeDef sConfigOC = {0};
    htim2.Instance = TIM2;
    htim2.Init.Prescaler = 2-1;  
    htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim2.Init.Period = 50-1;
    htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    HAL_TIM_PWM_Init(&htim2);
    sConfigOC.OCMode = TIM_OCMODE_PWM1;
    sConfigOC.Pulse = 0;
    sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;

    HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_3);

    // DMA
    hdma_tim2_ch3.Instance = DMA1_Channel2;
    hdma_tim2_ch3.Init.Direction = DMA_MEMORY_TO_PERIPH;
    hdma_tim2_ch3.Init.PeriphInc = DMA_PINC_DISABLE;
    hdma_tim2_ch3.Init.MemInc = DMA_MINC_ENABLE;
    hdma_tim2_ch3.Init.PeriphDataAlignment = DMA_PDATAALIGN_WORD;
    hdma_tim2_ch3.Init.MemDataAlignment = DMA_MDATAALIGN_BYTE;
    hdma_tim2_ch3.Init.Mode = DMA_NORMAL; 
    hdma_tim2_ch3.Init.Priority = DMA_PRIORITY_HIGH;
    HAL_DMA_Init(&hdma_tim2_ch3);

    __HAL_LINKDMA(&htim2, hdma[TIM_DMA_ID_CC3], hdma_tim2_ch3);
    HAL_DMA_ChannelMap(&hdma_tim2_ch3, DMA_CHANNEL_MAP_TIM2_CH3);

    HAL_NVIC_SetPriority(DMA1_Channel2_3_IRQn, 1, 0); 
    HAL_NVIC_EnableIRQ(DMA1_Channel2_3_IRQn);         

    for(int i = 100; i < RGB_BUF_SIZE; i++)
        rgb_buf[i] = RGB5050_BIT0;
}

void DMA1_Channel2_3_IRQHandler(void)
{
    HAL_DMA_IRQHandler(&hdma_tim2_ch3);
}
void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim)
{
    if(htim->Instance == TIM2 && htim->Channel == HAL_TIM_ACTIVE_CHANNEL_3)
    {
        HAL_TIM_PWM_Stop_DMA(&htim2, TIM_CHANNEL_3);
    }
}


void rgb5050_set(uint8_t index, uint8_t r, uint8_t g, uint8_t b)
{
    uint32_t rgb = (g << 16) | (r << 8) | b;
    for(int i=0; i<24; i++)
        rgb_buf[i+index*24+100] = (rgb >> (23-i))&0x01 ? RGB5050_BIT1 : RGB5050_BIT0;
}

void rgb5050_task_handle(void)
{
    HAL_TIM_PWM_Start_DMA(&htim2, TIM_CHANNEL_3, (uint32_t *)rgb_buf, RGB_BUF_SIZE);
}

