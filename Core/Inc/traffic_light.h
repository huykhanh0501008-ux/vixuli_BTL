#ifndef INC_TRAFFIC_LIGHT_H_
#define INC_TRAFFIC_LIGHT_H_

#include <stdint.h>

typedef enum {
    OFF = 0,
    RED,
    AMBER,
    GREEN
} TrafficColor_t;

typedef TrafficColor_t LightColor_t;
void traffic_set(uint8_t lane, TrafficColor_t color);
void traffic_light_init(void);
void traffic_all_off(void);
#endif /* INC_TRAFFIC_LIGHT_H_ */
