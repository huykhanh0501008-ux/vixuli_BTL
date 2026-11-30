
#include "fsm_dht20.h"
#include "traffic_light.h"
#include "software_timer.h"

#include <stdint.h>

#define DHT_LIGHT_DURATION_MS 1000

typedef enum {
    DHT_RED,
    DHT_AMBER,
    DHT_GREEN
} DHTState_t;

static DHTState_t dht_state;
static uint8_t dht_initialized = 0;


static void dht_enter_state(DHTState_t next_state)
{
    dht_state = next_state;

    switch (dht_state)
    {
        case DHT_RED:
            traffic_set(1, RED);
            traffic_set(2, RED);
            break;

        case DHT_AMBER:
            traffic_set(1, AMBER);
            traffic_set(2, AMBER);
            break;

        case DHT_GREEN:
            traffic_set(1, GREEN);
            traffic_set(2, GREEN);
            break;

        default:
            traffic_set(1, RED);
            traffic_set(2, RED);
            break;
    }

    setTimer(TIMER_DHT_LIGHT,
             DHT_LIGHT_DURATION_MS);
}


void fsm_dht_init(void)
{
    dht_initialized = 1;

    dht_enter_state(DHT_RED);
}


void fsm_dht_run(void)
{
    if (!dht_initialized)
    {
        fsm_dht_init();
        return;
    }

    if (timer_flag[TIMER_DHT_LIGHT] == 0)
    {
        return;
    }

    timer_flag[TIMER_DHT_LIGHT] = 0;

    switch (dht_state)
    {
        case DHT_RED:
            dht_enter_state(DHT_AMBER);
            break;

        case DHT_AMBER:
            dht_enter_state(DHT_GREEN);
            break;

        case DHT_GREEN:
        default:
            dht_enter_state(DHT_RED);
            break;
    }
}
