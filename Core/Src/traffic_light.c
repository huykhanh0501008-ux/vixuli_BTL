#include "traffic_light.h"
#include "main.h"

static void traffic_write_bits(uint8_t road, GPIO_PinState a, GPIO_PinState b)
{
    if (road == 1)
    {
        HAL_GPIO_WritePin(TL1_A_GPIO_Port, TL1_A_Pin, a);
        HAL_GPIO_WritePin(TL1_B_GPIO_Port, TL1_B_Pin, b);
    }
    else if (road == 2)
    {
        HAL_GPIO_WritePin(TL2_A_GPIO_Port, TL2_A_Pin, a);
        HAL_GPIO_WritePin(TL2_B_GPIO_Port, TL2_B_Pin, b);
    }
}


void traffic_set(uint8_t road, LightColor_t color)
{
    if (road != 1 && road != 2) return;

    switch (color)
    {
    case RED:
        traffic_write_bits(road, GPIO_PIN_SET, GPIO_PIN_SET);     // 11
        break;
    case GREEN:
        traffic_write_bits(road, GPIO_PIN_SET, GPIO_PIN_RESET);   // 10
        break;
    case AMBER:
        traffic_write_bits(road, GPIO_PIN_RESET, GPIO_PIN_SET);   // 01
        break;
    default: // Tắt
        traffic_write_bits(road, GPIO_PIN_RESET, GPIO_PIN_RESET); // 00
        break;
    }
}

void traffic_all_off(void)
{
    traffic_write_bits(1, GPIO_PIN_RESET, GPIO_PIN_RESET);
    traffic_write_bits(2, GPIO_PIN_RESET, GPIO_PIN_RESET);
}

void traffic_light_init(void)
{
    traffic_set(1, RED);
    traffic_set(2, RED);
}
