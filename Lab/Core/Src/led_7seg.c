/*
 * led_7seg.c
 */

/* Includes */
#include <led_7seg.h>
#include "spi.h"
#include "software_timer.h"
/* Variables */
uint8_t led_7seg[4] = { 0, 1, 2, 3 };
uint8_t led_7seg_map_of_output[10] = { 0x03, 0x9f, 0x25, 0x0d, 0x99, 0x49, 0x41,
		0x1f, 0x01, 0x09 };
uint16_t led_7seg_index = 0;
uint16_t spi_buffer = 0xffff;

/* Functions */
/**
 * @brief  	Init led 7 segment
 * @param  	None
 * @retval 	None
 */
void led_7seg_init() {
	HAL_GPIO_WritePin(LD_LATCH_GPIO_Port, LD_LATCH_Pin, 1);
}

/**
 * @brief	Scan led 7 segment
 * @param	None
 * @note	Call in 1ms interrupt
 * @retval 	None
 */
void led_7seg_display() {
	spi_buffer &= 0x00ff;
	spi_buffer |= led_7seg[led_7seg_index] << 8;

	switch (led_7seg_index) {
	case 0:
		spi_buffer |= 0x00b0;
		spi_buffer &= 0xffbf;
		break;
	case 1:
		spi_buffer |= 0x00d0;
		spi_buffer &= 0xffdf;
		break;
	case 2:
		spi_buffer |= 0x00e0;
		spi_buffer &= 0xffef;
		break;
	case 3:
		spi_buffer |= 0x0070;
		spi_buffer &= 0xff7f;
		break;
	default:
		break;
	}

	led_7seg_index = (led_7seg_index + 1) % 4;

	HAL_GPIO_WritePin(LD_LATCH_GPIO_Port, LD_LATCH_Pin, 0);
	HAL_SPI_Transmit(&hspi1, (void*) &spi_buffer, 2, 1);
	HAL_GPIO_WritePin(LD_LATCH_GPIO_Port, LD_LATCH_Pin, 1);
}

/**
 * @brief  	Display a digit at a position of led 7-segment
 * @param  	num	Number displayed
 * @param  	pos	The position displayed (index from 0)
 * @param  	show_dot Show dot in the led or not
 * @retval 	None
 */
void led_7seg_set_digit(int num, int position, uint8_t show_dot) {
	if (num >= 0 && num <= 9) {
		led_7seg[position] = led_7seg_map_of_output[num] - show_dot;
	}
}

/**
 * @brief	Control the colon led
 * @param	status Status applied to the colon (1: turn on, 0: turn off)
 *          This parameter can be one of the following values:
 *				@arg 0: Turn off
 *				@arg 1: Turn on
 * @retval None
 */
void led_7seg_set_colon(uint8_t status) {
	if (status == 1)
		spi_buffer &= ~(1 << 3);
	else
		spi_buffer |= (1 << 3);
}

/**
 * @brief  	Turn on one of three led at top-right corner of the board
 * @param  	index Index of the led
 *          This parameter can be one of the following values:
 *            	@arg 6
 *            	@arg 7
 *            	@arg 8
 * @retval None
 */
void led_7seg_debug_turn_on(uint8_t index) {
	if (index >= 6 && index <= 8) {
		spi_buffer |= 1 << (index - 6);
	}
}

/**
 * @brief  	Turn off one of three led at top-right corner of the board
 * @param  	index Index of the led
 *			This parameter can be one of the following values:
 *            	@arg 6
 *            	@arg 7
 *            	@arg 8
 * @retval None
 */
void led_7seg_debug_turn_off(uint8_t index) {
	if (index >= 6 && index <= 8) {
		spi_buffer &= ~(1 << (index - 6));
	}
}

void mul_freq(int *index)
{
	switch(*index)
	{
		case 1:
			if(timer_flag[1] == 1)
			{
				led_7seg_display();
				setTimer(1, 250);
			}
			if(timer_flag[2] == 1)
			{
				*index = 10;
				setTimer(2, 5000);
			}
			break;
		case 10:
			if (timer_flag[1] == 1)
			{
				led_7seg_display();
				setTimer(1, 25);
			}
			if(timer_flag[2] == 1)
			{
				*index = 100;
				setTimer(2, 5000);
			}
			break;
		case 100:
			if (timer_flag[1] == 1)
			{
				led_7seg_display();
				setTimer(1, 2.5);
			}
			if(timer_flag[2] == 1)
			{
				*index = 1;
				setTimer(2, 5000);
			}
			break;
	}
}

void timeClock(int *hour, int *minute, int *second)
{
    if (timer_flag[3] == 1)
    {
        (*second)++;
        if (*second >= 60)
        {
            (*minute)++;
            *second = 0;
            led_7seg_set_digit((*minute) / 10, 2, 0);
            led_7seg_set_digit((*minute) % 10, 3, 0);
        }

        if (*minute >= 60)
        {
            (*hour)++;
            *minute = 0;
            led_7seg_set_digit((*hour) / 10, 0, 0);
            led_7seg_set_digit((*hour) % 10, 1, 0);
            led_7seg_set_digit((*minute) / 10, 2, 0);
            led_7seg_set_digit((*minute) % 10, 3, 0);
        }

        if (*hour >= 24)
        {
            *hour = 0;
            led_7seg_set_digit(0, 0, 0);
            led_7seg_set_digit(0, 1, 0);
            led_7seg_set_digit(0, 2, 0);
            led_7seg_set_digit(0, 3, 0);
        }

        setTimer(3, 1000);
    }
}

