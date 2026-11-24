#include "fsm_automatic.h"
#include "global.h"
#include "traffic_light.h"
#include "software_timer.h"

#include <stdint.h>

typedef enum {
    AUTO_RED_GREEN,
    AUTO_RED_AMBER,
    AUTO_GREEN_RED,
    AUTO_AMBER_RED
} AutomaticState_t;

static AutomaticState_t auto_state;
static uint8_t automatic_initialized = 0;

static uint32_t valid_time(int32_t value)
{
    if (value < 1) return 1;
    if (value > 99) return 99;
    return (uint32_t)value;
}

static void automatic_enter_state(AutomaticState_t next_state)
{
    auto_state = next_state;

    switch (auto_state)
    {
    case AUTO_RED_GREEN:
        traffic_set(1, RED);
        traffic_set(2, GREEN);
        setTimer(TIMER_AUTO_PHASE, (int)(valid_time(time_green) * 1000UL));
        break;

    case AUTO_RED_AMBER:
        traffic_set(1, RED);
        traffic_set(2, AMBER);
        setTimer(TIMER_AUTO_PHASE, (int)(valid_time(time_amber) * 1000UL));
        break;

    case AUTO_GREEN_RED:
        traffic_set(1, GREEN);
        traffic_set(2, RED);
        setTimer(TIMER_AUTO_PHASE, (int)(valid_time(time_green) * 1000UL));
        break;

    case AUTO_AMBER_RED:
        traffic_set(1, AMBER);
        traffic_set(2, RED);
        setTimer(TIMER_AUTO_PHASE, (int)(valid_time(time_amber) * 1000UL));
        break;

    default:
        break;
    }
}

void fsm_automatic_init(void)
{
    automatic_initialized = 1;
    automatic_enter_state(AUTO_RED_GREEN);
}

void fsm_automatic_run(void)
{
    if (!automatic_initialized)
    {
        fsm_automatic_init();
        return;
    }

    if (timer_flag[TIMER_AUTO_PHASE] == 0)
    {
        return;
    }
    timer_flag[TIMER_AUTO_PHASE] = 0;

    switch (auto_state)
    {
    case AUTO_RED_GREEN:
        automatic_enter_state(AUTO_RED_AMBER);
        break;
    case AUTO_RED_AMBER:
        automatic_enter_state(AUTO_GREEN_RED);
        break;
    case AUTO_GREEN_RED:
        automatic_enter_state(AUTO_AMBER_RED);
        break;
    case AUTO_AMBER_RED:
    default:
        automatic_enter_state(AUTO_RED_GREEN);
        break;
    }
}

TrafficColor_t fsm_automatic_get_color(uint8_t road)
{
    if (road == 1)
    {
        switch (auto_state)
        {
        case AUTO_RED_GREEN:
        case AUTO_RED_AMBER: return RED;
        case AUTO_GREEN_RED: return GREEN;
        case AUTO_AMBER_RED: return AMBER;
        default:             return RED;
        }
    }
    else if (road == 2)
    {
        switch (auto_state)
        {
        case AUTO_RED_GREEN: return GREEN;
        case AUTO_RED_AMBER: return AMBER;
        case AUTO_GREEN_RED:
        case AUTO_AMBER_RED: return RED;
        default:             return RED;
        }
    }
    return RED;
}

uint16_t fsm_automatic_get_remaining(uint8_t road)
{
    if (!automatic_initialized || (road != 1 && road != 2)) return 0;

    uint32_t remaining_ms  = getTimerRemainingMs(TIMER_AUTO_PHASE);
    uint32_t remaining_sec = (remaining_ms + 999UL) / 1000UL;
    uint32_t amber_sec     = valid_time(time_amber);

    if (road == 1)
    {
        return (auto_state == AUTO_RED_GREEN) ? (uint16_t)(remaining_sec + amber_sec)
                                              : (uint16_t)remaining_sec;
    }
    else
    {
        return (auto_state == AUTO_GREEN_RED) ? (uint16_t)(remaining_sec + amber_sec)
                                              : (uint16_t)remaining_sec;
    }
}
