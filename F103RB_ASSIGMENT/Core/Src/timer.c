#include "main.h"
#include "input_reading.h"
#include "timer.h"
#include "led_display.h"
static volatile int timer0_counter = 0;
static volatile int timer1_counter = 0;
volatile int timer0_flag = 0;
volatile int timer1_flag = 0;
int TIMER_CYCLE = 10;

void setTimer0(int duration){
	timer0_counter = duration / TIMER_CYCLE;
	timer0_flag = 0;
}
void setTimer1(int duration){
	timer1_counter = duration / TIMER_CYCLE;
	timer1_flag = 0;
}
void timer_run(){
	if(timer0_counter > 0){
		timer0_counter--;
		if(timer0_counter == 0) timer0_flag = 1;
	}
	if(timer1_counter > 0){
	    timer1_counter--;
	    if(timer1_counter == 0) timer1_flag = 1;
	}
}
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if (htim->Instance == TIM2)
	    {
	        timer_run();
	        button_reading();
	    }
}
