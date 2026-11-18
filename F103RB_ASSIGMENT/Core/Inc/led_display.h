#ifndef INC_LED_DISPLAY_H_
#define INC_LED_DISPLAY_H_

#include "main.h"

extern int red_state;
extern int yellow_state;
extern int green_state;
extern int other_red_state;
extern int other_yellow_state;
extern int other_green_state;

extern int red_dur;
extern int yellow_dur;
extern int green_dur;

void lcd_init(void);
void updateLEDBuffer(int seg7counter, int another_seg7counter);
void scan7SEG(void);
void resetstate(void);
void resetTrafficFSM(void);
void displayManualMode(void);
void displayMode1(void);
void displayMode2(void);
void displayMode3(void);
void displayMode4(void);
void clearLED(void);

#endif /* INC_LED_DISPLAY_H_ */
