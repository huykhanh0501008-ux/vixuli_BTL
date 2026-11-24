#include "fsm_tuning.h"
#include "global.h"
#include "input_reading.h"
#include "traffic_light.h"
#include "software_timer.h"

#include <stdint.h>

#define BTN_SELECT      1
#define BTN_INCREASE    2
#define BTN_DECREASE    3

#define MIN_TIME        1
#define MAX_TIME        99
#define BLINK_PERIOD_MS 250

typedef enum {
    TUNING_GREEN = 0,
    TUNING_AMBER = 1
} TuningState_t;

static TuningState_t tuning_state;
static uint8_t blink_on = 1;

static void update_red_time(void)
{
    time_red = time_green + time_amber;
}

static void tuning_update_light(void)
{
    if (!blink_on)
    {
        traffic_all_off();
        return;
    }

    TrafficColor_t color = (tuning_state == TUNING_GREEN) ? GREEN : AMBER;
    traffic_set(1, color);
    traffic_set(2, color);
}

static void tuning_increase(void)
{
    if (time_green + time_amber >= MAX_TIME) return;

    if (tuning_state == TUNING_GREEN) time_green++;
    else                              time_amber++;

    update_red_time();
}

static void tuning_decrease(void)
{
    if (tuning_state == TUNING_GREEN)
    {
        if (time_green > MIN_TIME) time_green--;
    }
    else
    {
        if (time_amber > MIN_TIME) time_amber--;
    }

    update_red_time();
}

void fsm_tuning_init(void)
{
    tuning_state = TUNING_GREEN;

    consume_button_press(BTN_SELECT);
    consume_button_press(BTN_INCREASE);
    consume_button_press(BTN_DECREASE);
    consume_button_hold_auto(BTN_INCREASE);
    consume_button_hold_auto(BTN_DECREASE);

    update_red_time();

    blink_on = 1;
    setTimer(TIMER_TUNING_BLINK, BLINK_PERIOD_MS);
    tuning_update_light();
}

void fsm_tuning_run(void)
{
    if (consume_button_press(BTN_SELECT))
    {
        tuning_state = (tuning_state == TUNING_GREEN) ? TUNING_AMBER : TUNING_GREEN;
        blink_on = 1;
        setTimer(TIMER_TUNING_BLINK, BLINK_PERIOD_MS);
        tuning_update_light();
    }

    uint8_t inc = consume_button_press(BTN_INCREASE) || consume_button_hold_auto(BTN_INCREASE);
    uint8_t dec = consume_button_press(BTN_DECREASE) || consume_button_hold_auto(BTN_DECREASE);

    if (inc && !dec)      tuning_increase();
    else if (dec && !inc) tuning_decrease();

    if (timer_flag[TIMER_TUNING_BLINK] == 1)
    {
        setTimer(TIMER_TUNING_BLINK, BLINK_PERIOD_MS);
        blink_on = !blink_on;
        tuning_update_light();
    }
}

uint8_t fsm_tuning_get_selected(void)
{
    return (uint8_t)tuning_state;
}

int fsm_tuning_get_value(void)
{
    return (tuning_state == TUNING_GREEN) ? time_green : time_amber;
}
