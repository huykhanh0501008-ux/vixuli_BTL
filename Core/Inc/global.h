#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include <stdint.h>


typedef enum {
    MODE_INIT = 0,
    MODE_AUTO,
    MODE_MANUAL,
    MODE_TUNING,
	MODE_DHT20
} SystemMode_t;


extern SystemMode_t current_mode;
extern int status_auto;
extern int status_manual;
extern int status_tuning;


extern int time_red;
extern int time_green;
extern int time_amber;

#endif /* INC_GLOBAL_H_ */
