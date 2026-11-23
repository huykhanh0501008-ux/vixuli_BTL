
#include "fsm_automatic.h"
#include "global.h"
#include "traffic_light.h"
#include "main.h"

#include <stdint.h>

typedef enum {
    AUTO_RED_GREEN,
    AUTO_RED_AMBER,
    AUTO_GREEN_RED,
    AUTO_AMBER_RED
} AutomaticState_t;

static AutomaticState_t auto_state;
static uint32_t phase_start_tick = 0;
static uint32_t phase_duration_ms = 0;
static uint8_t automatic_initialized = 0;

static uint32_t valid_time(int32_t value)
{
    if (value < 1) return 1;
    if (value > 99) return 99;
    return (uint32_t)value;
}

static void automatic_enter_state(
    AutomaticState_t next_state)
{
    auto_state = next_state;
    phase_start_tick = HAL_GetTick();

    switch (auto_state)
    {
    case AUTO_RED_GREEN:
        traffic_set(1, RED);
        traffic_set(2, GREEN);
        phase_duration_ms =
            valid_time(time_green) * 1000UL;
        break;

    case AUTO_RED_AMBER:
        traffic_set(1, RED);
        traffic_set(2, AMBER);
        phase_duration_ms =
            valid_time(time_amber) * 1000UL;
        break;

    case AUTO_GREEN_RED:
        traffic_set(1, GREEN);
        traffic_set(2, RED);
        phase_duration_ms =
            valid_time(time_green) * 1000UL;
        break;

    case AUTO_AMBER_RED:
        traffic_set(1, AMBER);
        traffic_set(2, RED);
        phase_duration_ms =
            valid_time(time_amber) * 1000UL;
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

    uint32_t elapsed =
        HAL_GetTick() - phase_start_tick;

    if (elapsed < phase_duration_ms)
    {
        return;
    }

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

// Lấy số giây còn lại của từng hướng
uint16_t fsm_automatic_get_remaining(uint8_t road)
{
    if (!automatic_initialized ||
        (road != 1 && road != 2))
    {
        return 0;
    }

    uint32_t elapsed =
        HAL_GetTick() - phase_start_tick;

    uint32_t remaining_ms = 0;

    if (elapsed < phase_duration_ms)
    {
        remaining_ms = phase_duration_ms - elapsed;
    }

    // Làm tròn lên thành giây
    uint32_t remaining_sec =
        (remaining_ms + 999UL) / 1000UL;

    uint32_t amber_sec = valid_time(time_amber);

    if (road == 1)
    {
        switch (auto_state)
        {
        case AUTO_RED_GREEN:
            return remaining_sec + amber_sec;

        case AUTO_RED_AMBER:
        case AUTO_GREEN_RED:
        case AUTO_AMBER_RED:
            return remaining_sec;
        }
    }
    else
    {
        switch (auto_state)
        {
        case AUTO_RED_GREEN:
        case AUTO_RED_AMBER:
            return remaining_sec;

        case AUTO_GREEN_RED:
            return remaining_sec + amber_sec;

        case AUTO_AMBER_RED:
            return remaining_sec;
        }
    }

    return 0;
}
