
#include "main.h"
#include "fsm.h"
#include "led_display.h"
#include "input_reading.h"
#include "timer.h"

extern int red_state;
extern int yellow_state;
extern int green_state;

typedef enum {
    MODE_MANUAL = 0,
    MODE_1,
    MODE_2,
    MODE_3,
    MODE_4
} FSM_State;

static FSM_State status = MODE_MANUAL;
static uint8_t isNewState = 1;

static void changeState(FSM_State nextState)
{
    status = nextState;
    isNewState = 1;
}

void fsm_init(void)
{
    status = MODE_MANUAL;
    isNewState = 1;
}

void fsm_run(void)
{
	scan7SEG();
    process_input_buttons();
    if ((int)status != getMode())
    {
        changeState((FSM_State)getMode());
    }
    switch (status)
    {
        case MODE_MANUAL:
            if (isNewState)
            {
                clearLED();
                resetstate();
                resetTrafficFSM();
                isNewState = 0;
            }
            displayManualMode();
            break;

        case MODE_1:
            if (isNewState)
            {
                clearLED();
                resetstate();
                resetTrafficFSM();
                isNewState = 0;
            }

            displayMode1();

            break;

        case MODE_2:
            if (isNewState)
            {
                clearLED();
                red_state = 0;
                setTimer1(250);
                isNewState = 0;
            }

            displayMode2();

            break;

        case MODE_3:
            if (isNewState)
            {
                clearLED();
                yellow_state = 0;
                setTimer1(250);
                isNewState = 0;
            }

            displayMode3();

            break;

        case MODE_4:
            if (isNewState)
            {
                clearLED();
                green_state = 0;
                setTimer1(250);
                isNewState = 0;
            }
            displayMode4();
            break;

        default:
            changeState(MODE_MANUAL);
            break;
    }
}
