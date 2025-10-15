/*
 * software_timer.h
 */

#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

/* Includes */
#include "stdint.h"

/* Includes */
#define TIMER_CYCLE 1


/* Variables */
extern uint8_t timer_flag[5];

/* Functions */
extern void timer_init(void);

extern void setTimer(int index, int ms);
#endif /* INC_SOFTWARE_TIMER_H_ */
