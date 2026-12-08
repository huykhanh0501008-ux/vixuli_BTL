#include "fsm_tuning.h"
#include "global.h"
#include "input_reading.h"

#define BTN_SELECT      1
#define BTN_INCREASE    2
#define BTN_DECREASE    3

#define MIN_TIME        1
#define MAX_TIME        99

typedef enum {
    TUNING_GREEN = 0,
    TUNING_AMBER = 1
} TuningState_t;

static TuningState_t tuning_state;
static int tuning_green;
static int tuning_amber;

static void tuning_increase(void)
{
    if (tuning_green + tuning_amber >= MAX_TIME)
    {
        tuning_green = MIN_TIME;
        return;
    }

    if (tuning_state == TUNING_GREEN) tuning_green++;
    else                             tuning_amber++;
}

static void tuning_decrease(void)
{
    if (tuning_state == TUNING_GREEN)
    {
        if (tuning_green > MIN_TIME) tuning_green--;
    }
    else
    {
        if (tuning_amber > MIN_TIME) tuning_amber--;
    }
}

void fsm_tuning_init(void)
{
    tuning_state = TUNING_GREEN;
    tuning_green = time_green;
    tuning_amber = time_amber;

    consume_button_press(BTN_SELECT);
    consume_button_press(BTN_INCREASE);
    consume_button_press(BTN_DECREASE);
    consume_button_hold_auto(BTN_INCREASE);
    consume_button_hold_auto(BTN_DECREASE);
}

void fsm_tuning_run(void)
{
    if (consume_button_press(BTN_SELECT))
    {
        tuning_state = (tuning_state == TUNING_GREEN) ? TUNING_AMBER : TUNING_GREEN;
    }

    uint8_t inc = consume_button_press(BTN_INCREASE) || consume_button_hold_auto(BTN_INCREASE);
    uint8_t dec = consume_button_press(BTN_DECREASE) || consume_button_hold_auto(BTN_DECREASE);

    if (inc && !dec)      tuning_increase();
    else if (dec && !inc) tuning_decrease();
}

void fsm_tuning_save(void)
{
    time_green = tuning_green;
    time_amber = tuning_amber;
    time_red = fsm_tuning_get_red_time();
}

uint8_t fsm_tuning_get_selected(void)
{
    return (uint8_t)tuning_state;
}

int fsm_tuning_get_value(void)
{
    return (tuning_state == TUNING_GREEN) ? tuning_green : tuning_amber;
}

int fsm_tuning_get_red_time(void)
{
    return tuning_green + tuning_amber;
}
