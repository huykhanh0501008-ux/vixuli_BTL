
#include "led_display.h"
#include "main.h"
#include "timer.h"
#include "input_reading.h"

static void setSegmentPins(uint8_t a, uint8_t b, uint8_t c, uint8_t d, uint8_t e, uint8_t f, uint8_t g)
{
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, a ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, b ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, c ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_3, d ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, e ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, f ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, g ? GPIO_PIN_RESET : GPIO_PIN_SET);
}

void display7SEG(int num)
{
    switch (num)
    {
        case 0: setSegmentPins(1, 1, 1, 1, 1, 1, 0); break;
        case 1: setSegmentPins(0, 1, 1, 0, 0, 0, 0); break;
        case 2: setSegmentPins(1, 1, 0, 1, 1, 0, 1); break;
        case 3: setSegmentPins(1, 1, 1, 1, 0, 0, 1); break;
        case 4: setSegmentPins(0, 1, 1, 0, 0, 1, 1); break;
        case 5: setSegmentPins(1, 0, 1, 1, 0, 1, 1); break;
        case 6: setSegmentPins(1, 0, 1, 1, 1, 1, 1); break;
        case 7: setSegmentPins(1, 1, 1, 0, 0, 0, 0); break;
        case 8: setSegmentPins(1, 1, 1, 1, 1, 1, 1); break;
        case 9: setSegmentPins(1, 1, 1, 1, 0, 1, 1); break;
        default: setSegmentPins(0, 0, 0, 0, 0, 0, 0); break;
    }
}

int led_butter[4] = {5, 5, 8, 5};

void updateLEDBuffer(int seg7counter, int another_seg7counter)
{
    led_butter[0] = seg7counter / 10;
    led_butter[1] = seg7counter % 10;
    led_butter[2] = another_seg7counter / 10;
    led_butter[3] = another_seg7counter % 10;
}

void update7SEG(int index)
{
    switch (index)
    {
        case 0:
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_9, GPIO_PIN_SET);
            display7SEG(led_butter[0]);
            break;

        case 1:
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_9, GPIO_PIN_SET);
            display7SEG(led_butter[1]);
            break;

        case 2:
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_9, GPIO_PIN_SET);
            display7SEG(led_butter[2]);
            break;

        case 3:
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_9, GPIO_PIN_RESET);
            display7SEG(led_butter[3]);
            break;

        default:
            break;
    }
}

const int MAX_LED = 4;
int index_led = 0;

void resetstate(void)
{
    red_state = 1;
    yellow_state = 0;
    green_state = 0;
    other_red_state = 0;
    other_yellow_state = 0;
    other_green_state = 1;
}

typedef enum {
    PHASE_RED_GREEN,
    PHASE_RED_YELLOW,
    PHASE_GREEN_RED,
    PHASE_YELLOW_RED
} TrafficPhase;

static TrafficPhase trafficPhase = PHASE_RED_GREEN;
static int secondsLeft = 0;
static uint8_t isNewPhase = 1;

static void showTrafficLights(uint8_t r1, uint8_t y1, uint8_t g1,
                              uint8_t r2, uint8_t y2, uint8_t g2)
{
    HAL_GPIO_WritePin(red_GPIO_Port, red_Pin, r1 ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(yellow_GPIO_Port, yellow_Pin, y1 ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(green_GPIO_Port, green_Pin, g1 ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(other_red_GPIO_Port, other_red_Pin, r2 ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(other_yellow_GPIO_Port, other_yellow_Pin, y2 ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(other_green_GPIO_Port, other_green_Pin, g2 ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void resetTrafficFSM(void)
{
    trafficPhase = PHASE_RED_GREEN;
    isNewPhase = 1;
    secondsLeft = 0;
    setTimer1(1000);
}

void displayManualMode(void)
{
    if (consume_button_press(1))
    {
        switch (trafficPhase)
        {
            case PHASE_RED_GREEN: trafficPhase = PHASE_RED_YELLOW; break;
            case PHASE_RED_YELLOW: trafficPhase = PHASE_GREEN_RED; break;
            case PHASE_GREEN_RED: trafficPhase = PHASE_YELLOW_RED; break;
            case PHASE_YELLOW_RED: trafficPhase = PHASE_RED_GREEN; break;
            default: trafficPhase = PHASE_RED_GREEN; break;
        }
        isNewPhase = 1;
    }

    switch (trafficPhase)
    {
        case PHASE_RED_GREEN:
            if (isNewPhase)
            {
                showTrafficLights(1, 0, 0, 0, 0, 1);
                isNewPhase = 0;
            }
            break;

        case PHASE_RED_YELLOW:
            if (isNewPhase)
            {
                showTrafficLights(1, 0, 0, 0, 1, 0);
                isNewPhase = 0;
            }
            break;

        case PHASE_GREEN_RED:
            if (isNewPhase)
            {
                showTrafficLights(0, 0, 1, 1, 0, 0);
                isNewPhase = 0;
            }
            break;

        case PHASE_YELLOW_RED:
            if (isNewPhase)
            {
                showTrafficLights(0, 1, 0, 1, 0, 0);
                isNewPhase = 0;
            }
            break;

        default:
            resetTrafficFSM();
            break;
    }
}
void displayMode1(void)
{
    switch (trafficPhase)
    {
        case PHASE_RED_GREEN:
            if (isNewPhase)
            {
                secondsLeft = red_dur - yellow_dur;
                showTrafficLights(1, 0, 0, 0, 0, 1);
                isNewPhase = 0;
            }

            updateLEDBuffer(secondsLeft + yellow_dur, secondsLeft);

            if (timer1_flag == 1)
            {
                setTimer1(1000);
                secondsLeft--;

                if (secondsLeft <= 0)
                {
                    trafficPhase = PHASE_RED_YELLOW;
                    isNewPhase = 1;
                }
            }
            break;

        case PHASE_RED_YELLOW:
            if (isNewPhase)
            {
                secondsLeft = yellow_dur;
                showTrafficLights(1, 0, 0, 0, 1, 0);
                isNewPhase = 0;
            }

            updateLEDBuffer(secondsLeft, secondsLeft);

            if (timer1_flag == 1)
            {
                setTimer1(1000);
                secondsLeft--;

                if (secondsLeft <= 0)
                {
                    trafficPhase = PHASE_GREEN_RED;
                    isNewPhase = 1;
                }
            }
            break;

        case PHASE_GREEN_RED:
            if (isNewPhase)
            {
                secondsLeft = green_dur;
                showTrafficLights(0, 0, 1, 1, 0, 0);
                isNewPhase = 0;
            }

            updateLEDBuffer(secondsLeft, secondsLeft + yellow_dur);

            if (timer1_flag == 1)
            {
                setTimer1(1000);
                secondsLeft--;

                if (secondsLeft <= 0)
                {
                    trafficPhase = PHASE_YELLOW_RED;
                    isNewPhase = 1;
                }
            }
            break;

        case PHASE_YELLOW_RED:
            if (isNewPhase)
            {
                secondsLeft = yellow_dur;
                showTrafficLights(0, 1, 0, 1, 0, 0);
                isNewPhase = 0;
            }

            updateLEDBuffer(secondsLeft, secondsLeft);

            if (timer1_flag == 1)
            {
                setTimer1(1000);
                secondsLeft--;

                if (secondsLeft <= 0)
                {
                    trafficPhase = PHASE_RED_GREEN;
                    isNewPhase = 1;
                }
            }
            break;

        default:
            resetTrafficFSM();
            break;
    }
}

void displayMode2(void)
{
    updateLEDBuffer(getNumber(), 22);

    if (timer1_flag == 1)
    {
        red_state = 1 - red_state;

        HAL_GPIO_WritePin(red_GPIO_Port, red_Pin, red_state);
        HAL_GPIO_WritePin(other_red_GPIO_Port, other_red_Pin, red_state);

        setTimer1(250);
    }
}

void displayMode3(void)
{
    updateLEDBuffer(getNumber(), 33);

    if (timer1_flag == 1)
    {
        yellow_state = 1 - yellow_state;

        HAL_GPIO_WritePin(yellow_GPIO_Port, yellow_Pin, yellow_state);
        HAL_GPIO_WritePin(other_yellow_GPIO_Port, other_yellow_Pin, yellow_state);

        setTimer1(250);
    }
}

void displayMode4(void)
{
    updateLEDBuffer(getNumber(), 44);

    if (timer1_flag == 1)
    {
        green_state = 1 - green_state;

        HAL_GPIO_WritePin(green_GPIO_Port, green_Pin, green_state);
        HAL_GPIO_WritePin(other_green_GPIO_Port, other_green_Pin, green_state);

        setTimer1(250);
    }
}

void scan7SEG(void)
{
	if (timer0_flag == 1)
	    {
	        setTimer0(250);
	        update7SEG(index_led);
	        index_led = (index_led + 1) % MAX_LED;
	    }
}

void clearLED(void)
{
    HAL_GPIO_WritePin(red_GPIO_Port, red_Pin, RESET);
    HAL_GPIO_WritePin(yellow_GPIO_Port, yellow_Pin, RESET);
    HAL_GPIO_WritePin(green_GPIO_Port, green_Pin, RESET);

    HAL_GPIO_WritePin(other_red_GPIO_Port, other_red_Pin, RESET);
    HAL_GPIO_WritePin(other_yellow_GPIO_Port, other_yellow_Pin, RESET);
    HAL_GPIO_WritePin(other_green_GPIO_Port, other_green_Pin, RESET);
}
