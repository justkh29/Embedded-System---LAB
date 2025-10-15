/*
 * software_timer.c
 */

/* Includes */
#include "software_timer.h"
#include "tim.h"

#include "led_7seg.h"

/* Variables */
uint8_t timer_flag[5];
uint16_t timer_counter[5];


/**
 * @brief  	Init timer interrupt
 * @param  	None
 * @retval 	None
 */
void timer_init(void) {
	HAL_TIM_Base_Start_IT(&htim2);
}

/**
 * @brief	Set duration of software timer interrupt
 * @param	duration Duration of software timer interrupt
 * @retval 	None
 */

void setTimer(int index, int ms)
{
	timer_flag[index] = 0;
	timer_counter[index] = ms / TIMER_CYCLE;
}

/**
 * @brief  	Timer interrupt routine
 * @param  	htim TIM Base handle
 * @note	This callback function is called by system
 * @retval 	None
 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
	if (htim->Instance == TIM2)
	{
		for (int i = 0; i < 5;i++)
		{
			if (timer_counter[i] > 0)
			{
				timer_counter[i]--;
				if (timer_counter[i] == 0)
				{
					timer_flag[i] = 1;
				}
			}
		}
	}
}

