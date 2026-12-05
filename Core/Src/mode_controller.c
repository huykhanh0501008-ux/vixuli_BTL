#include "mode_controller.h"
#include "global.h"
#include "button.h"
#include "traffic_light.h"
#include "lcd.h"
#include "dht20.h"
#include "fsm_automatic.h"
#include "fsm_manual.h"
#include "fsm_tuning.h"
#include <stdio.h>
#include <stdint.h>


#define MODE_BUTTON_INDEX  0

static uint8_t mode_btn_prev = 0;


static uint8_t mode_button_event(void) {
    uint8_t cur = isButtonPressed(MODE_BUTTON_INDEX) ? 1 : 0;
    uint8_t ev  = (cur && !mode_btn_prev) ? 1 : 0;
    mode_btn_prev = cur;
    return ev;
}

static void validate_traffic_times(void) {
    if (time_amber < 1) time_amber = 1;
    if (time_green < 1) time_green = 1;

    if (time_red != (time_green + time_amber)) {
        time_red = time_green + time_amber;
    }
}

static const char *mode_name(SystemMode_t m) {
    switch (m) {
    case MODE_AUTO:   return "MODE: AUTO";
    case MODE_MANUAL: return "MODE: MANUAL";
    case MODE_TUNING: return "MODE: TUNING";
    default:          return "MODE: ?";
    }
}


static void show_env(void) {
    char line[LCD_COLS + 1];
    if (!dht20_is_valid()) {
        lcd_print_line(1, "Sensor error");
        return;
    }
    snprintf(line, sizeof(line), "T:%2dC   H:%2d%%",
             (int)dht20_get_temp(), (int)dht20_get_humi());
    lcd_print_line(1, line);
}

static void switch_mode(SystemMode_t next_mode) {
    current_mode = next_mode;


    switch (next_mode) {
    case MODE_AUTO:
        validate_traffic_times();
        traffic_set(1, RED);
        traffic_set(2, GREEN);
        break;
    case MODE_MANUAL:
    case MODE_TUNING:
        traffic_set(1, RED);
        traffic_set(2, RED);
        break;
    default:
        break;
    }

    lcd_print_line(0, mode_name(next_mode));
    if (next_mode == MODE_TUNING) lcd_print_line(1, "");
    else                          show_env();


    switch (next_mode) {
    case MODE_AUTO:   fsm_automatic_init(); break;
    case MODE_MANUAL: fsm_manual_init();    break;
    case MODE_TUNING: fsm_tuning_init();    break;
    default: break;
    }
}

void mode_controller_init(void) {
    mode_btn_prev = 0;
    switch_mode(MODE_AUTO);
}

void mode_controller_run(void) {
    if (mode_button_event()) {
        if (current_mode == MODE_AUTO) {
            switch_mode(MODE_MANUAL);
        } else if (current_mode == MODE_MANUAL) {
            switch_mode(MODE_TUNING);
        } else {
            switch_mode(MODE_AUTO);
        }
        return;
    }

    switch (current_mode) {
    case MODE_AUTO:
        fsm_automatic_run();
        break;
    case MODE_MANUAL:
        fsm_manual_run();
        break;
    case MODE_TUNING:
        fsm_tuning_run();
        break;
    default:
        switch_mode(MODE_AUTO);
        break;
    }
}

void mode_display_run(void) {
    if (current_mode != MODE_TUNING) show_env();
}
