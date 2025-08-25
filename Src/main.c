/**
******************************************************************************
* @author  MURONGBAI
* @brief   RDM测试工程 HAL库编写 裸机开发
* @date    2025.8.11 start
******************************************************************************
* @attention
* @tim
*	TIM1   -> 
*	TIM2   -> 
*	TIM3   -> 
*	TIM6   -> 
*	TIM7   -> 
*	TIM14  -> 
*	TIM15  -> 
*	TIM16  -> 
*	TIM17  ->  
*	System -> HAL时基、DMX_RDM心跳
*
* 
* DMACH1 -> USART1 TX
* DMACH2 ->
* DMACH3 -> 
* DMACH4 -> 
* DMACH5 ->
* DMACH6 ->
* DMACH7 ->
*
* ************************************************************************
 * //////////////////////////////////////////////////////////////////// *
 * //                          _ooOoo_                               // *
 * //                         o8888888o                              // *
 * //                         88" . "88                              // *
 * //                         (| ^_^ |)                              // *
 * //                         O\  =  /O                              // *
 * //                      ____/`---'\____                           // *
 * //                    .'  \\|     |//  `.                         // *
 * //                   /  \\|||  :  |||//  \                        // *
 * //                  /  _||||| -:- |||||-  \                       // *
 * //                  |   | \\\  -  /// |   |                       // *
 * //                  | \_|  ''\---/''  |   |                       // *
 * //                  \  .-\__  `-`  ___/-. /                       // *
 * //                ___`. .'  /--.--\  `. . ___                     // *
 * //              ."" '<  `.___\_<|>_/___.'  >'"".                  // *
 * //            | | :  `- \`.;`\ _ /`;.`/ - ` : | |                 // *
 * //            \  \ `-.   \_ __\ /__ _/   .-` /  /                 // *
 * //      ========`-.____`-.___\_____/___.-`____.-'========         // *
 * //                           `=---='                              // *
 * //      ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^        // *
            		佛祖保佑       永不宕机     永无BUG                       
 * //////////////////////////////////////////////////////////////////// *
 ************************************************************************
*
******************************************************************************
*/
#include "main.h"


static void APP_SystemClockConfig(void);
int main(void)
{
	HAL_Init();
	
	//72MHZ
	APP_SystemClockConfig();

	rgb5050_init();

	dr_line1_init();

    while(1)
    {
        dr_task_handle();
		rgb5050_task_handle();
        HAL_Delay(5);
    }
}

/**
	* @brief  System clock configuration function
	* @param  None
	* @retval None
	*/
static void APP_SystemClockConfig(void)
{
	RCC_OscInitTypeDef RCC_OscInitStruct = {0};
	RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

	/* Oscillator configuration */
	RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
	RCC_OscInitStruct.HSEState = RCC_HSE_ON;
	RCC_OscInitStruct.HSEFreq = RCC_HSE_16_32MHz;
	 
	RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
	RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
	RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL3;
	
	if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
	{
		APP_ErrorHandler();
	}

	RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1;
	RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK; // 使用PLL输出作为系统时钟
	RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
	RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
	
	if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK) // 根据最终频率调整延迟
	{
		APP_ErrorHandler();
	}
}

/**
	* @brief  Error executing function.
	* @param  None
	* @retval None
	*/
void APP_ErrorHandler(void)
{
	while (1)
	{
	}
}

#ifdef  USE_FULL_ASSERT
/**
	* @brief  Reports the name of the source file and the source line number
	*         where the assert_param error has occurred.
	* @param  file: pointer to the source file name
	* @param  line: assert_param error line source number
	* @retval None
	*/
void assert_failed(uint8_t *file, uint32_t line)
{
	/* Users can add their own printing information as needed,
		 for example: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
	/* Infinite loop */
	while (1)
	{
	}
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT Puya *****END OF FILE******************/
