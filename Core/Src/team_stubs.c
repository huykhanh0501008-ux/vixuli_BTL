#include "button.h"
#include "traffic_light.h"
#include "software_timer.h"
#include "fsm_automatic.h"
#include "fsm_manual.h"
#include "fsm_tuning.h"

#define WEAK __attribute__((weak))


WEAK int timer_flag[MAX_TIMERS] = {0};

WEAK void setTimer(int index, int duration_ms) {
    (void)index;
    (void)duration_ms;
}

WEAK void clearTimer(int index) {
    if (index >= 0 && index < MAX_TIMERS) {
        timer_flag[index] = 0;
    }
}

WEAK void timer_run(void) {}


WEAK void button_read(void) {}

WEAK uint8_t isButtonPressed(int index) {
    (void)index;
    return 0;
}

WEAK void traffic_set(uint8_t lane, TrafficColor_t color) {
    (void)lane;
    (void)color;
}

WEAK void fsm_automatic_init(void) {}
WEAK void fsm_automatic_run(void)  {}

WEAK void fsm_manual_init(void)    {}
WEAK void fsm_manual_run(void)     {}

WEAK void fsm_tuning_init(void)    {}
WEAK void fsm_tuning_run(void)     {}
