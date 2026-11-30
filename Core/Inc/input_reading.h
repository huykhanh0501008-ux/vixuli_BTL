#ifndef INC_INPUT_READING_H_
#define INC_INPUT_READING_H_

#include <stdint.h>

void button_read(void);
unsigned char is_button_pressed(uint8_t index);
unsigned char is_button_pressed_1s(unsigned char index);
unsigned char consume_button_press(unsigned char index);
unsigned char consume_button_hold_auto(unsigned char index);

#endif /* INC_INPUT_READING_H_ */
