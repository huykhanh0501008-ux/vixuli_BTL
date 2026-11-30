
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
    TUNING_AMBER = 1,
    TUNING_RED   = 2
} TuningState_t;

static TuningState_t tuning_state;
static uint8_t blink_on = 1;


/* Update red duration */
static void update_red_time(void)
{
    time_red = time_green + time_amber;
}


/* Update blinking lights */
static void tuning_update_light(void)
{
    LightColor_t color;

    switch (tuning_state)
    {
        case TUNING_GREEN:
            color = GREEN;
            break;

        case TUNING_AMBER:
            color = AMBER;
            break;

        case TUNING_RED:
            color = RED;
            break;

        default:
            color = RED;
            break;
    }

    if (!blink_on)
    {
        traffic_set(1, OFF);
        traffic_set(2, OFF);
        return;
    }

    traffic_set(2, color);
    traffic_set(1, color);
}


/* Increase duration */
static void tuning_increase(void)
{
    if (time_green + time_amber >= MAX_TIME)
        return;

    switch (tuning_state)
    {
        case TUNING_GREEN:
            time_green++;
            break;

        case TUNING_AMBER:
            time_amber++;
            break;

        case TUNING_RED:
            time_green++;
            break;

        default:
            break;
    }

    update_red_time();
}


/* Decrease duration */
static void tuning_decrease(void)
{
    switch (tuning_state)
    {
        case TUNING_GREEN:
            if (time_green > MIN_TIME)
                time_green--;
            break;

        case TUNING_AMBER:
            if (time_amber > MIN_TIME)
                time_amber--;
            break;

        case TUNING_RED:
            if (time_green > MIN_TIME)
                time_green--;
            break;

        default:
            break;
    }

    update_red_time();
}


/* Initialize tuning mode */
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

    setTimer(TIMER_TUNING_BLINK,
             BLINK_PERIOD_MS);

    tuning_update_light();
}


/* Run tuning FSM */
void fsm_tuning_run(void)
{
    /* Select color */
    if (consume_button_press(BTN_SELECT))
    {
        switch (tuning_state)
        {
            case TUNING_GREEN:
                tuning_state = TUNING_AMBER;
                break;

            case TUNING_AMBER:
                tuning_state = TUNING_RED;
                break;

            case TUNING_RED:
            default:
                tuning_state = TUNING_GREEN;
                break;
        }

        blink_on = 1;

        setTimer(TIMER_TUNING_BLINK,
                 BLINK_PERIOD_MS);

        tuning_update_light();
    }

    /* Read increase and decrease events */
    uint8_t inc_press =
        consume_button_press(BTN_INCREASE);

    uint8_t inc_hold =
        consume_button_hold_auto(BTN_INCREASE);

    uint8_t dec_press =
        consume_button_press(BTN_DECREASE);

    uint8_t dec_hold =
        consume_button_hold_auto(BTN_DECREASE);

    uint8_t inc = inc_press || inc_hold;
    uint8_t dec = dec_press || dec_hold;

    /* Adjust duration */
    if (inc && !dec)
    {
        tuning_increase();
    }
    else if (dec && !inc)
    {
        tuning_decrease();
    }

    /* Blink selected light */
    if (timer_flag[TIMER_TUNING_BLINK] == 1)
    {
        setTimer(TIMER_TUNING_BLINK,
                 BLINK_PERIOD_MS);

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
    switch (tuning_state)
    {
        case TUNING_GREEN:
            return time_green;

        case TUNING_AMBER:
            return time_amber;

        case TUNING_RED:
            return time_red;

        default:
            return 0;
    }
}
