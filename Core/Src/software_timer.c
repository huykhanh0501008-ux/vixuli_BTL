#include "software_timer.h"

int timer_flag[MAX_TIMERS] = {0};
static int timer_counter[MAX_TIMERS] = {0};

void setTimer(int index, int duration_ms)
{
    if (index < 0 || index >= MAX_TIMERS) return;

    if (duration_ms <= 0)
    {
        timer_counter[index] = 0;
        timer_flag[index]    = 1;
        return;
    }

    int ticks = duration_ms / TIMER_TICK_MS;
    if (ticks == 0) ticks = 1;

    timer_counter[index] = ticks;
    timer_flag[index]    = 0;
}

void clearTimer(int index)
{
    if (index < 0 || index >= MAX_TIMERS) return;

    timer_counter[index] = 0;
    timer_flag[index]    = 0;
}

uint32_t getTimerRemainingMs(int index)
{
    if (index < 0 || index >= MAX_TIMERS) return 0;
    return (uint32_t)timer_counter[index] * TIMER_TICK_MS;
}

void timer_run(void)
{
    for (int i = 0; i < MAX_TIMERS; i++)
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
