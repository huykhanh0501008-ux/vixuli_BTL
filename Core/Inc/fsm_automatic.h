#ifndef INC_FSM_AUTOMATIC_H_
#define INC_FSM_AUTOMATIC_H_

#include <stdint.h>
#include "traffic_light.h"

void           fsm_automatic_init(void);
void           fsm_automatic_run(void);
TrafficColor_t fsm_automatic_get_color(uint8_t road);
uint16_t       fsm_automatic_get_remaining(uint8_t road);

#endif /* INC_FSM_AUTOMATIC_H_ */
