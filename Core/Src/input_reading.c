#include "main.h"
#include "input_reading.h"

#define N0_OF_BUTTONS                4
#define DURATION_FOR_AUTO_INCREASING 100   // 100 * 10ms = 1s
#define AUTO_INCREASE_PERIOD         20    // 20 * 10ms  = 200ms (5 lần/giây

#define BUTTON_IS_PRESSED            GPIO_PIN_RESET
#define BUTTON_IS_RELEASED           GPIO_PIN_SET

static GPIO_TypeDef* buttonPorts[N0_OF_BUTTONS] = {
    BTN_1_GPIO_Port,
    BTN_2_GPIO_Port,
    BTN_3_GPIO_Port,
    BTN_4_GPIO_Port
};

static uint16_t buttonPins[N0_OF_BUTTONS] = {
    BTN_1_Pin,
    BTN_2_Pin,
    BTN_3_Pin,
    BTN_4_Pin
};

static GPIO_PinState buttonBuffer[N0_OF_BUTTONS]          = {BUTTON_IS_RELEASED, BUTTON_IS_RELEASED, BUTTON_IS_RELEASED, BUTTON_IS_RELEASED};
static GPIO_PinState debounceButtonBuffer1[N0_OF_BUTTONS] = {BUTTON_IS_RELEASED, BUTTON_IS_RELEASED, BUTTON_IS_RELEASED, BUTTON_IS_RELEASED};
static GPIO_PinState debounceButtonBuffer2[N0_OF_BUTTONS] = {BUTTON_IS_RELEASED, BUTTON_IS_RELEASED, BUTTON_IS_RELEASED, BUTTON_IS_RELEASED};

static uint8_t  flagForButtonPress1s[N0_OF_BUTTONS]    = {0};
static uint16_t counterForButtonPress1s[N0_OF_BUTTONS] = {0};
static uint16_t counterAutoIncrease[N0_OF_BUTTONS]     = {0};

static volatile uint8_t buttonPressEvents[N0_OF_BUTTONS]    = {0};
static volatile uint8_t buttonHoldAutoEvents[N0_OF_BUTTONS] = {0};

void button_read(void)
{
    for (int i = 0; i < N0_OF_BUTTONS; i++)
    {
        GPIO_PinState previousState = buttonBuffer[i];
        debounceButtonBuffer2[i] = debounceButtonBuffer1[i];
        debounceButtonBuffer1[i] = HAL_GPIO_ReadPin(buttonPorts[i], buttonPins[i]);

        if (debounceButtonBuffer1[i] == debounceButtonBuffer2[i])
        {
            buttonBuffer[i] = debounceButtonBuffer1[i];
        }

        if (previousState == BUTTON_IS_RELEASED && buttonBuffer[i] == BUTTON_IS_PRESSED)
        {
            buttonPressEvents[i] = 1;
        }

        if (buttonBuffer[i] == BUTTON_IS_PRESSED)
        {
            if (counterForButtonPress1s[i] < DURATION_FOR_AUTO_INCREASING)
            {
                counterForButtonPress1s[i]++;
            }
            else
            {
                flagForButtonPress1s[i] = 1;
                counterAutoIncrease[i]++;
                if (counterAutoIncrease[i] >= AUTO_INCREASE_PERIOD)
                {
                    counterAutoIncrease[i] = 0;
                    buttonHoldAutoEvents[i] = 1;
                }
            }
        }
        else
        {
            counterForButtonPress1s[i] = 0;
            counterAutoIncrease[i]     = 0;
            flagForButtonPress1s[i]    = 0;
            buttonHoldAutoEvents[i]    = 0;
        }
    }
}

unsigned char is_button_pressed(uint8_t index)
{
    if (index >= N0_OF_BUTTONS) return 0;
    return (buttonBuffer[index] == BUTTON_IS_PRESSED);
}

unsigned char is_button_pressed_1s(unsigned char index)
{
    if (index >= N0_OF_BUTTONS) return 0;
    return (flagForButtonPress1s[index] == 1);
}

unsigned char consume_button_press(unsigned char index)
{
    if (index >= N0_OF_BUTTONS) return 0;
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    uint8_t pressed = buttonPressEvents[index];
    buttonPressEvents[index] = 0;
    __set_PRIMASK(primask);
    return pressed;
}

unsigned char consume_button_hold_auto(unsigned char index)
{
    if (index >= N0_OF_BUTTONS) return 0;
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    uint8_t autoEvent = buttonHoldAutoEvents[index];
    buttonHoldAutoEvents[index] = 0;
    __set_PRIMASK(primask);
    return autoEvent;
}
