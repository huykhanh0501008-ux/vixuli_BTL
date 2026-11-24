#ifndef INC_FSM_TUNING_H_
#define INC_FSM_TUNING_H_

#include <stdint.h>

void    fsm_tuning_init(void);
void    fsm_tuning_run(void);
uint8_t fsm_tuning_get_selected(void);
int     fsm_tuning_get_value(void);

#endif /* INC_FSM_TUNING_H_ */
