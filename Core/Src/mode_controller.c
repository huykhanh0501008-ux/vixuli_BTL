#include "mode_controller.h"
#include "global.h"
#include "input_reading.h"

#include "fsm_automatic.h"
#include "fsm_manual.h"
#include "fsm_tuning.h"

#define MODE_BUTTON_INDEX 0

static void switch_to_next_mode(void)
{
    switch (current_mode)
    {
    case MODE_AUTO:
        current_mode = MODE_MANUAL;
        fsm_manual_init();
        break;

    case MODE_MANUAL:
        current_mode = MODE_TUNING;
        fsm_tuning_init();
        fsm_automatic_init();
        break;

    case MODE_TUNING:
        fsm_tuning_save();
        current_mode = MODE_DHT20;
        break;

    case MODE_DHT20:
        current_mode = MODE_AUTO;
        break;

    default:
        mode_controller_init();
        break;
    }
}

void mode_controller_init(void)
{
    consume_button_press(MODE_BUTTON_INDEX);
    current_mode = MODE_AUTO;
    fsm_automatic_init();
}

void mode_controller_run(void)
{
    if (consume_button_press(MODE_BUTTON_INDEX))
    {
        switch_to_next_mode();
    }

    switch (current_mode)
    {
    case MODE_AUTO:
    case MODE_DHT20:
        fsm_automatic_run();
        break;

    case MODE_MANUAL:
        fsm_manual_run();
        break;

    case MODE_TUNING:
        fsm_tuning_run();
        fsm_automatic_run();
        break;

    default:
        mode_controller_init();
        break;
    }
}
