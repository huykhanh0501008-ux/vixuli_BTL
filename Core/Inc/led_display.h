/*
 * led_display.h
 *
 *  Created on: Oct 6, 2026
 *      Author: Admin
 */

#ifndef INC_LED_DISPLAY_H_
#define INC_LED_DISPLAY_H_
void updateLEDBuffer(int seg7counter, int another_seg7counter);
void scan7SEG(void);
void update7SEG(int index);
extern int red_dur;
extern int yellow_dur;
extern int green_dur;
extern int red_dur;
extern int yellow_dur;
extern int green_dur;
extern int red_state;
extern int yellow_state;
extern int green_state;
extern int other_red_state;
extern int other_yellow_state;
extern int other_green_state;
extern int count;
extern int seg7counter;
extern int another_seg7counter;
extern const int MAX_LED;
void display7SEG_inwhile(void);
void displayManualMode(void);
void resetTrafficFSM(void);
void displayMode1(void);
void displayMode2(void);
void displayMode3(void);
void displayMode4(void);
void clearLED(void);
void resetstate(void);


#endif /* INC_LED_DISPLAY_H_ */
