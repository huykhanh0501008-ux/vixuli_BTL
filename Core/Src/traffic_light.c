
#include "traffic_light.h"
#include "main.h"

static void traffic_write(
    uint8_t road,
    GPIO_PinState red,
    GPIO_PinState amber,
    GPIO_PinState green
) {
    if (road == 1) {
        HAL_GPIO_WritePin(
            R1_GPIO_Port, R1_Pin, red);

        HAL_GPIO_WritePin(
            Y1_GPIO_Port, Y1_Pin, amber);

        HAL_GPIO_WritePin(
            G1_GPIO_Port, G1_Pin, green);
    }
    else if (road == 2) {
        HAL_GPIO_WritePin(
            R2_GPIO_Port, R2_Pin, red);

        HAL_GPIO_WritePin(
            Y2_GPIO_Port, Y2_Pin, amber);

        HAL_GPIO_WritePin(
            G2_GPIO_Port, G2_Pin, green);
    }
}

void traffic_set(uint8_t road, LightColor_t color) {
    if (road != 1 && road != 2) {
        return;
    }

    switch (color) {
    case RED:
        traffic_write(
            road,
            GPIO_PIN_SET,
            GPIO_PIN_RESET,
            GPIO_PIN_RESET
        );
        break;

    case AMBER:
        traffic_write(
            road,
            GPIO_PIN_RESET,
            GPIO_PIN_SET,
            GPIO_PIN_RESET
        );
        break;

    case GREEN:
        traffic_write(
            road,
            GPIO_PIN_RESET,
            GPIO_PIN_RESET,
            GPIO_PIN_SET
        );
        break;

    default:
        traffic_write(
            road,
            GPIO_PIN_SET,
            GPIO_PIN_RESET,
            GPIO_PIN_RESET
        );
        break;
    }
}

void traffic_all_off(void) {
    traffic_write(
        1,
        GPIO_PIN_RESET,
        GPIO_PIN_RESET,
        GPIO_PIN_RESET
    );

    traffic_write(
        2,
        GPIO_PIN_RESET,
        GPIO_PIN_RESET,
        GPIO_PIN_RESET
    );
}

void traffic_light_init(void) {
    traffic_set(1, RED);
    traffic_set(2, RED);
}
