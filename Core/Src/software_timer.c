
#include "software_timer.h"
#include "main.h"

int timer_flag[MAX_TIMERS] = {0};

static uint32_t timer_start[MAX_TIMERS] = {0};
static uint32_t timer_duration[MAX_TIMERS] = {0};
static uint8_t timer_active[MAX_TIMERS] = {0};

void setTimer(int index, int duration_ms)
{
    if (index < 0 || index >= MAX_TIMERS)
        return;

    if (duration_ms <= 0)
    {
        timer_active[index] = 0;
        timer_duration[index] = 0;
        timer_flag[index] = 1;
        return;
    }

    timer_start[index] = HAL_GetTick();
    timer_duration[index] = (uint32_t)duration_ms;

    timer_active[index] = 1;
    timer_flag[index] = 0;
}

void clearTimer(int index)
{
    if (index < 0 || index >= MAX_TIMERS)
        return;

    timer_start[index] = 0;
    timer_duration[index] = 0;
    timer_active[index] = 0;
    timer_flag[index] = 0;
}

uint32_t getTimerRemainingMs(int index)
{
    if (index < 0 || index >= MAX_TIMERS)
        return 0;

    if (!timer_active[index])
        return 0;

    uint32_t elapsed = HAL_GetTick()
                     - timer_start[index];

    if (elapsed >= timer_duration[index])
        return 0;

    return timer_duration[index] - elapsed;
}

void timer_run(void)
{
    uint32_t now = HAL_GetTick();

    for (int i = 0; i < MAX_TIMERS; i++)
    {
        if (timer_active[i])
        {
            uint32_t elapsed = now - timer_start[i];

            if (elapsed >= timer_duration[i])
            {
                timer_active[i] = 0;
                timer_flag[i] = 1;
            }
        }
    }
}
