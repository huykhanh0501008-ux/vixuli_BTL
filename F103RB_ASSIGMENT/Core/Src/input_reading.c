#include "main.h"
#include "input_reading.h"
#include "led_display.h"

#define N0_OF_BUTTONS 4

static GPIO_TypeDef* buttonPorts[N0_OF_BUTTONS] = {
    BUTTON_1_GPIO_Port,
    BUTTON_2_GPIO_Port,
    BUTTON_3_GPIO_Port,
    BUTTON_4_GPIO_Port
};

static uint16_t buttonPins[N0_OF_BUTTONS] = {
    BUTTON_1_Pin,
    BUTTON_2_Pin,
    BUTTON_3_Pin,
    BUTTON_4_Pin
};

#define DURATION_FOR_AUTO_INCREASING 100
#define AUTO_INCREASE_PERIOD 20

#define BUTTON_IS_PRESSED GPIO_PIN_RESET
#define BUTTON_IS_RELEASED GPIO_PIN_SET

static GPIO_PinState buttonBuffer[N0_OF_BUTTONS] = {GPIO_PIN_SET, GPIO_PIN_SET, GPIO_PIN_SET, GPIO_PIN_SET};
static GPIO_PinState debounceButtonBuffer1[N0_OF_BUTTONS] = {GPIO_PIN_SET, GPIO_PIN_SET, GPIO_PIN_SET, GPIO_PIN_SET};
static GPIO_PinState debounceButtonBuffer2[N0_OF_BUTTONS] = {GPIO_PIN_SET, GPIO_PIN_SET, GPIO_PIN_SET, GPIO_PIN_SET};

static uint8_t flagForButtonPress1s[N0_OF_BUTTONS];
static uint16_t counterForButtonPress1s[N0_OF_BUTTONS];
static uint16_t counterAutoIncrease[N0_OF_BUTTONS];

static volatile int number = 1;
static int mode = 0;
static volatile uint8_t buttonPressEvents[N0_OF_BUTTONS];
static volatile uint8_t buttonHoldAutoEvents[N0_OF_BUTTONS];

int getNumber(void) {
    return number;
}

void clearNumber(void){
    number = 1;
}

int getMode(void){
    return mode;
}

void button_reading(void) {
    for (int i = 0; i < N0_OF_BUTTONS; i++) {
        GPIO_PinState previousState = buttonBuffer[i];
        debounceButtonBuffer2[i] = debounceButtonBuffer1[i];
        debounceButtonBuffer1[i] = HAL_GPIO_ReadPin(buttonPorts[i], buttonPins[i]);

        if (debounceButtonBuffer1[i] == debounceButtonBuffer2[i]) {
            buttonBuffer[i] = debounceButtonBuffer1[i];
        }
        if (previousState == BUTTON_IS_RELEASED && buttonBuffer[i] == BUTTON_IS_PRESSED) {
            buttonPressEvents[i] = 1;
        }

        if (buttonBuffer[i] == BUTTON_IS_PRESSED) {
            if (counterForButtonPress1s[i] < DURATION_FOR_AUTO_INCREASING) {
                counterForButtonPress1s[i]++;
                HAL_GPIO_WritePin(LED_1_GPIO_Port, LED_1_Pin, SET);
            } else {
                flagForButtonPress1s[i] = 1;
                counterAutoIncrease[i]++;

                if (counterAutoIncrease[i] >= AUTO_INCREASE_PERIOD) {
                    counterAutoIncrease[i] = 0;
                    buttonHoldAutoEvents[i] = 1;
                }
            }
        } else {
            counterForButtonPress1s[i] = 0;
            counterAutoIncrease[i] = 0;
            flagForButtonPress1s[i] = 0;
            buttonHoldAutoEvents[i] = 0;
            HAL_GPIO_WritePin(LED_1_GPIO_Port, LED_1_Pin, RESET);
        }
    }
}

unsigned char is_button_pressed(uint8_t index){
    if(index >= N0_OF_BUTTONS) return 0;
    return (buttonBuffer[index] == BUTTON_IS_PRESSED);
}

unsigned char is_button_pressed_1s(unsigned char index){
    if(index >= N0_OF_BUTTONS) return 0xff;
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

static unsigned char consume_button_hold_auto(unsigned char index)
{
    if (index >= N0_OF_BUTTONS) return 0;
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    uint8_t autoEvent = buttonHoldAutoEvents[index];
    buttonHoldAutoEvents[index] = 0;
    __set_PRIMASK(primask);
    return autoEvent;
}

void process_input_buttons(void)
{
    if (consume_button_press(0))
    {
        mode = (mode + 1) % 5;
        consume_button_press(1);
        consume_button_press(2);
        consume_button_press(3);
        if (mode == 2) number = red_dur;
        else if (mode == 3) number = yellow_dur;
        else if (mode == 4) number = green_dur;
    }

    if (mode != 0)
    {
        if (mode >= 2 && mode <= 4)
        {
            if (consume_button_press(1))
            {
                number++;
                if (number > 99) number = 1;
            }

            consume_button_press(3);
            if (consume_button_hold_auto(3))
            {
                number++;
                if (number > 99) number = 1;
            }

            if (consume_button_press(2))
            {
                if (mode == 2) {
                    red_dur = number;
                    if (red_dur <= yellow_dur) yellow_dur = 1;
                    green_dur = red_dur - yellow_dur;
                    if (green_dur < 1) {
                        green_dur = 1;
                        red_dur = green_dur + yellow_dur;
                    }
                }
                else if (mode == 3) {
                    yellow_dur = number;
                    if (green_dur + yellow_dur > 99) {
                        green_dur = 99 - yellow_dur;
                    }
                    red_dur = green_dur + yellow_dur;
                }
                else if (mode == 4) {
                    green_dur = number;
                    if (green_dur + yellow_dur > 99) {
                        yellow_dur = 99 - green_dur;
                        if (yellow_dur < 1) {
                            yellow_dur = 1;
                            green_dur = 98;
                        }
                    }
                    red_dur = green_dur + yellow_dur;
                }
            }
        }
        else
        {
            consume_button_press(1);
            consume_button_press(2);
            consume_button_press(3);
        }
    }
    else
    {
        consume_button_press(2);
        consume_button_press(3);
    }
}
