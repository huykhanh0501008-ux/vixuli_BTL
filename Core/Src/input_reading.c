#include "main.h"
#include "input_reading.h"
#include "led_display.h"
// we aim to work with more than one buttons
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

// timer interrupt duration is 10ms, so to pass 1 second,
// we need to jump to the interrupt service routine 100 time
#define DURATION_FOR_AUTO_INCREASING 100

#define BUTTON_IS_PRESSED GPIO_PIN_RESET
#define BUTTON_IS_RELEASED GPIO_PIN_SET

// the buffer that the final result is stored after
// debouncing
static GPIO_PinState buttonBuffer[N0_OF_BUTTONS] = {GPIO_PIN_SET, GPIO_PIN_SET, GPIO_PIN_SET, GPIO_PIN_SET};

// we define two buffers for debouncing
static GPIO_PinState debounceButtonBuffer1[N0_OF_BUTTONS] = {GPIO_PIN_SET, GPIO_PIN_SET, GPIO_PIN_SET, GPIO_PIN_SET};
static GPIO_PinState debounceButtonBuffer2[N0_OF_BUTTONS] = {GPIO_PIN_SET, GPIO_PIN_SET, GPIO_PIN_SET, GPIO_PIN_SET};

// we define a flag for a button pressed more than 1 second.
static uint8_t flagForButtonPress1s[N0_OF_BUTTONS];

// we define counter for automatically increasing the value
// after the button is pressed more than 1 second.
static uint16_t counterForButtonPress1s[N0_OF_BUTTONS];
static volatile int number = 0;
static int mode = 0;
static volatile uint8_t buttonPressEvents[N0_OF_BUTTONS];

int getNumber(void) {
    return number;
}
void clearNumber(void){
	number = 0;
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
            // if a button is pressed, we start counting
            if (counterForButtonPress1s[i] < DURATION_FOR_AUTO_INCREASING) {
                counterForButtonPress1s[i]++;
                HAL_GPIO_WritePin(TEST_LED_GPIO_Port, TEST_LED_Pin,SET);

            } else {
                // the flag is turned on when 1 second has passed
                // since the button is pressed.
                flagForButtonPress1s[i] = 1;
                // todo


            }
        } else {
            counterForButtonPress1s[i] = 0;
            flagForButtonPress1s[i] = 0;
            HAL_GPIO_WritePin(TEST_LED_GPIO_Port, TEST_LED_Pin,RESET);

        }
    }
}
unsigned char is_button_pressed(uint8_t index){
	if(index >= N0_OF_BUTTONS) return 0;
	return (buttonBuffer[index] == BUTTON_IS_PRESSED);
}//kiểm tra nhấn
unsigned char is_button_pressed_1s(unsigned char index){
	if(index >= N0_OF_BUTTONS) return 0xff;
	return (flagForButtonPress1s[index] == 1);
}//kiểm tra đè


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

    if (mode != 0) consume_button_press(1);
    int increase = consume_button_press(2);
    int decrease = consume_button_press(3);
    if (mode >= 2 && mode <= 4)
    {
        int minimum = mode == 2 ? yellow_dur + 1 : 1;
        int maximum = mode == 3 ? red_dur - 1 : 99;
        int value = number + increase - decrease;
        if (value < minimum) value = minimum;
        if (value > maximum) value = maximum;
        number = value;
        if (mode == 2) red_dur = value;
        else if (mode == 3) yellow_dur = value;
        else green_dur = value;
    }
}
