#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#include <stdint.h>

#define MAX_TIMERS          4
#define TIMER_TICK_MS       10

#define TIMER_AUTO_PHASE    0
#define TIMER_TUNING_BLINK  1
#define TIMER_DHT_LIGHT     2

extern int timer_flag[MAX_TIMERS];

void     setTimer(int index, int duration_ms);
void     clearTimer(int index);
uint32_t getTimerRemainingMs(int index);
void     timer_run(void);

#endif /* INC_SOFTWARE_TIMER_H_ */
