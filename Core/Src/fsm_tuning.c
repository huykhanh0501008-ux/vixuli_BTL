
#include "fsm_tuning.h"
#include "global.h"
#include "input_reading.h"
#include "traffic_light.h"
#include "lcd.h"
#include "main.h"

#include <stdint.h>
#include <stdio.h>

#define BTN_SELECT 1
#define BTN_INCREASE 2
#define BTN_DECREASE 3

#define MIN_TIME 1
#define MAX_TIME 99

#define BLINK_PERIOD_MS 250

typedef enum {
    TUNING_GREEN,
    TUNING_AMBER
} TuningState_t;

static TuningState_t tuning_state;

static uint32_t blink_tick = 0;
static uint8_t blink_on = 1;

static void update_red_time(void)
{
    time_red = time_green + time_amber;
}

static void tuning_display(void)
{
    char line[LCD_COLS + 1];

    if (tuning_state == TUNING_GREEN)
    {
        snprintf(line, sizeof(line),
                 "GREEN:%02d RED:%02d",
                 (int)time_green,
                 (int)time_red);
    }
    else
    {
        snprintf(line, sizeof(line),
                 "AMBER:%02d RED:%02d",
                 (int)time_amber,
                 (int)time_red);
    }

    lcd_print_line(1, line);
}

static void tuning_update_light(void)
{
    LightColor_t color;

    if (!blink_on)
    {
        traffic_all_off();
        return;
    }

    if (tuning_state == TUNING_GREEN)
    {
        color = GREEN;
    }
    else
    {
        color = AMBER;
    }

    traffic_set(1, color);
    traffic_set(2, color);
}

static void tuning_increase(void)
{
    if (time_green + time_amber >= MAX_TIME)
    {
        return;
    }

    if (tuning_state == TUNING_GREEN)
    {
        time_green++;
    }
    else
    {
        time_amber++;
    }

    update_red_time();
}

static void tuning_decrease(void)
{
    if (tuning_state == TUNING_GREEN)
    {
        if (time_green > MIN_TIME)
            time_green--;
    }
    else
    {
        if (time_amber > MIN_TIME)
            time_amber--;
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
    blink_tick = HAL_GetTick();

    tuning_update_light();
    tuning_display();
}

void fsm_tuning_run(void)
{
    if (consume_button_press(BTN_SELECT))
    {
        if (tuning_state == TUNING_GREEN)
            tuning_state = TUNING_AMBER;
        else
            tuning_state = TUNING_GREEN;

        blink_on = 1;
        blink_tick = HAL_GetTick();

        tuning_update_light();
        tuning_display();
    }

    uint8_t increase =
        consume_button_press(BTN_INCREASE);

    uint8_t increase_hold =
        consume_button_hold_auto(BTN_INCREASE);

    uint8_t decrease =
        consume_button_press(BTN_DECREASE);

    uint8_t decrease_hold =
        consume_button_hold_auto(BTN_DECREASE);

    uint8_t inc = increase || increase_hold;
    uint8_t dec = decrease || decrease_hold;

    if (inc && !dec)
    {
        tuning_increase();
        tuning_display();
    }
    else if (dec && !inc)
    {
        tuning_decrease();
        tuning_display();
    }

    uint32_t now = HAL_GetTick();

    if (now - blink_tick >= BLINK_PERIOD_MS)
    {
        blink_tick = now;
        blink_on = !blink_on;

        tuning_update_light();
    }
}
