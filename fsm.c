
#include "main.h"
#include "fsm.h"
#include "led_display.h"
#include "input_reading.h"
#include "timer.h"

extern int red_state;
extern int yellow_state;
extern int green_state;

typedef enum {
    MODE_1 = 1,
    MODE_2,
    MODE_3,
    MODE_4
} FSM_State;

static FSM_State status = MODE_1;
static uint8_t isNewState = 1;

static void changeState(FSM_State nextState)
{
    status = nextState;
    isNewState = 1;
}

void fsm_init(void)
{
    status = MODE_1;
    isNewState = 1;
}

void fsm_run(void)
{
    switch (status)
    {
        case MODE_1:
            if (isNewState)
            {
                clearLED();
                resetstate();
                resetTrafficFSM();
                isNewState = 0;
            }

            displayMode1();

            if (getMode() == 2)
            {
                changeState(MODE_2);
            }
            break;

        case MODE_2:
            if (isNewState)
            {
                clearLED();
                clearNumber();
                red_state = 0;
                setTimer1(250);
                isNewState = 0;
            }

            displayMode2();

            if (getMode() == 3)
            {
                changeState(MODE_3);
            }
            break;

        case MODE_3:
            if (isNewState)
            {
                clearLED();
                clearNumber();
                yellow_state = 0;
                setTimer1(250);
                isNewState = 0;
            }

            displayMode3();

            if (getMode() == 4)
            {
                changeState(MODE_4);
            }
            break;

        case MODE_4:
            if (isNewState)
            {
                clearLED();
                clearNumber();
                green_state = 0;
                setTimer1(250);
                isNewState = 0;
            }

            displayMode4();

            if (getMode() == 1)
            {
                changeState(MODE_1);
            }
            break;

        default:
            changeState(MODE_1);
            break;
    }
}
