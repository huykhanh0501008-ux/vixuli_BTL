#ifndef FSM_AUTOMATIC_H
#define FSM_AUTOMATIC_H

#include <stdint.h>

void fsm_automatic_init(void);
void fsm_automatic_run(void);

uint16_t fsm_automatic_get_remaining(uint8_t road);
TrafficColor_t fsm_automatic_get_color(uint8_t road);
#endif
