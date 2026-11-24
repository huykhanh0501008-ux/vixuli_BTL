#include "fsm_manual.h"
#include "input_reading.h"
#include "traffic_light.h"

#include <stdint.h>

#define MANUAL_BUTTON_INDEX 1

typedef enum {
    MANUAL_RED_GREEN,
    MANUAL_RED_AMBER,
    MANUAL_GREEN_RED,
    MANUAL_AMBER_RED
} ManualState_t;

static ManualState_t manual_state;

static void manual_update_light(void)
{
    switch (manual_state)
    {
    case MANUAL_RED_GREEN:
        traffic_set(1, RED);
        traffic_set(2, GREEN);
        break;
    case MANUAL_RED_AMBER:
        traffic_set(1, RED);
        traffic_set(2, AMBER);
        break;
    case MANUAL_GREEN_RED:
        traffic_set(1, GREEN);
        traffic_set(2, RED);
        break;
    case MANUAL_AMBER_RED:
        traffic_set(1, AMBER);
        traffic_set(2, RED);
        break;
    default:
        traffic_set(1, RED);
        traffic_set(2, RED);
        break;
    }
}

void fsm_manual_init(void)
{
    manual_state = MANUAL_RED_GREEN;
    consume_button_press(MANUAL_BUTTON_INDEX);
    manual_update_light();
}

void fsm_manual_run(void)
{
    if (!consume_button_press(MANUAL_BUTTON_INDEX))
    {
        return;
    }

    switch (manual_state)
    {
    case MANUAL_RED_GREEN:
        manual_state = MANUAL_RED_AMBER;
        break;
    case MANUAL_RED_AMBER:
        manual_state = MANUAL_GREEN_RED;
        break;
    case MANUAL_GREEN_RED:
        manual_state = MANUAL_AMBER_RED;
        break;
    case MANUAL_AMBER_RED:
    default:
        manual_state = MANUAL_RED_GREEN;
        break;
    }

    manual_update_light();
}

TrafficColor_t fsm_manual_get_color(uint8_t road)
{
    if (road == 1)
    {
        switch (manual_state)
        {
        case MANUAL_RED_GREEN:
        case MANUAL_RED_AMBER: return RED;
        case MANUAL_GREEN_RED: return GREEN;
        case MANUAL_AMBER_RED: return AMBER;
        default:               return RED;
        }
    }
    else if (road == 2)
    {
        switch (manual_state)
        {
        case MANUAL_RED_GREEN: return GREEN;
        case MANUAL_RED_AMBER: return AMBER;
        case MANUAL_GREEN_RED:
        case MANUAL_AMBER_RED: return RED;
        default:               return RED;
        }
    }
    return RED;
}
