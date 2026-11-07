/*
 * timer.h
 *
 *  Created on: Oct 6, 2026
 *      Author: Admin
 */
#ifndef INC_TIMER_H_
#define INC_TIMER_H_
void setTimer0(int duration);
void setTimer1(int duration);
void timer_run();
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim);
extern volatile int timer0_flag;
extern volatile int timer1_flag;

#endif /* INC_TIMER_H_ */
