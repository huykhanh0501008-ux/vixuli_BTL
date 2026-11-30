#include "mode_controller.h"
#include "global.h"
#include "input_reading.h"
#include "traffic_light.h"
#include "software_timer.h"

#include "fsm_automatic.h"
#include "fsm_manual.h"
#include "fsm_tuning.h"
#include "fsm_dht20.h"
#include <stdint.h>

#define MODE_BUTTON_INDEX 0
#define MIN_TIME          1
#define MAX_TIME          99

static void validate_traffic_times(void)
{
    if (time_green < MIN_TIME) time_green = MIN_TIME;
    if (time_amber < MIN_TIME) time_amber = MIN_TIME;

    if (time_green > MAX_TIME - MIN_TIME) time_green = MAX_TIME - MIN_TIME;
    if (time_amber > MAX_TIME - time_green) time_amber = MAX_TIME - time_green;

    time_red = time_green + time_amber;
}
static void switch_mode(SystemMode_t next_mode)
{
    clearTimer(TIMER_AUTO_PHASE);
    clearTimer(TIMER_TUNING_BLINK);
    clearTimer(TIMER_DHT_LIGHT);

    traffic_set(1, RED);
    traffic_set(2, RED);

    current_mode = next_mode;

    switch (current_mode)
    {
        case MODE_AUTO:
            validate_traffic_times();
            fsm_automatic_init();
            break;

        case MODE_MANUAL:
            fsm_manual_init();
            break;

        case MODE_TUNING:
            fsm_tuning_init();
            break;

        case MODE_DHT20:
            validate_traffic_times();
            fsm_dht_init();
            break;

        default:
            current_mode = MODE_AUTO;
            validate_traffic_times();
            fsm_automatic_init();
            break;
    }
}

void mode_controller_init(void)
{
    consume_button_press(MODE_BUTTON_INDEX);
    switch_mode(MODE_AUTO);
}

void mode_controller_run(void)
{
    if (consume_button_press(MODE_BUTTON_INDEX))
    {
        switch (current_mode)
        {
            case MODE_AUTO:
                switch_mode(MODE_MANUAL);
                break;

            case MODE_MANUAL:
                switch_mode(MODE_TUNING);
                break;

            case MODE_TUNING:
                switch_mode(MODE_DHT20);
                break;

            case MODE_DHT20:
            default:
                switch_mode(MODE_AUTO);
                break;
        }

        return;
    }

    switch (current_mode)
    {
        case MODE_AUTO:
            fsm_automatic_run();
            break;

        case MODE_MANUAL:
            fsm_manual_run();
            break;

        case MODE_TUNING:
            fsm_tuning_run();
            break;

        case MODE_DHT20:
            fsm_dht_run();
            break;

        default:
            switch_mode(MODE_AUTO);
            break;
    }
}
