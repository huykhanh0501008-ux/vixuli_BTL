#include "led_display.h"
#include "main.h"
#include "timer.h"
#include "input_reading.h"
#include <stdio.h>

extern I2C_HandleTypeDef hi2c1;

int red_state = 1, yellow_state = 0, green_state = 0;
int other_red_state = 0, other_yellow_state = 0, other_green_state = 1;

int red_dur = 5;
int yellow_dur = 2;
int green_dur = 3;

int led_buffer[4] = {0, 5, 0, 3};

#define SLAVE_ADDRESS_LCD (0x27 << 1)

static void lcd_send_cmd(char cmd)
{
    char data_u, data_l;
    uint8_t data_t[4];
    data_u = (cmd & 0xf0);
    data_l = ((cmd << 4) & 0xf0);
    data_t[0] = data_u | 0x0C;
    data_t[1] = data_u | 0x08;
    data_t[2] = data_l | 0x0C;
    data_t[3] = data_l | 0x08;
    HAL_I2C_Master_Transmit(&hi2c1, SLAVE_ADDRESS_LCD, (uint8_t *)data_t, 4, 10);
}

static void lcd_send_data(char data)
{
    char data_u, data_l;
    uint8_t data_t[4];
    data_u = (data & 0xf0);
    data_l = ((data << 4) & 0xf0);
    data_t[0] = data_u | 0x0D;
    data_t[1] = data_u | 0x09;
    data_t[2] = data_l | 0x0D;
    data_t[3] = data_l | 0x09;
    HAL_I2C_Master_Transmit(&hi2c1, SLAVE_ADDRESS_LCD, (uint8_t *)data_t, 4, 10);
}

void lcd_init(void)
{
    HAL_Delay(50);
    lcd_send_cmd(0x30);
    HAL_Delay(5);
    lcd_send_cmd(0x30);
    HAL_Delay(1);
    lcd_send_cmd(0x30);
    HAL_Delay(10);
    lcd_send_cmd(0x20);
    HAL_Delay(10);

    lcd_send_cmd(0x28);
    HAL_Delay(1);
    lcd_send_cmd(0x08);
    HAL_Delay(1);
    lcd_send_cmd(0x01);
    HAL_Delay(2);
    lcd_send_cmd(0x06);
    HAL_Delay(1);
    lcd_send_cmd(0x0C);
}

static void lcd_goto_XY(int row, int col)
{
    uint8_t pos_Addr = (row == 0) ? (0x80 + col) : (0xC0 + col);
    lcd_send_cmd(pos_Addr);
}

static void lcd_send_string(char *str)
{
    while (*str) lcd_send_data(*str++);
}

void updateLEDBuffer(int seg7counter, int another_seg7counter)
{
    led_buffer[0] = seg7counter / 10;
    led_buffer[1] = seg7counter % 10;
    led_buffer[2] = another_seg7counter / 10;
    led_buffer[3] = another_seg7counter % 10;
}

void scan7SEG(void)
{
    if (timer0_flag == 1)
    {
        setTimer0(250);
        char line1[17];
        char line2[17];
        int currentMode = getMode();

        if (currentMode == 0) {
            snprintf(line1, sizeof(line1), "MODE 0: MANUAL  ");
            snprintf(line2, sizeof(line2), "BTN2: NEXT PHASE");
        }
        else if (currentMode == 1) {
            int t1 = led_buffer[0] * 10 + led_buffer[1];
            int t2 = led_buffer[2] * 10 + led_buffer[3];
            snprintf(line1, sizeof(line1), "MODE 1: AUTO RUN");
            snprintf(line2, sizeof(line2), "T1:%02ds   T2:%02ds ", t1, t2);
        }
        else if (currentMode == 2) {
            snprintf(line1, sizeof(line1), "MODE 2: SET RED ");
            snprintf(line2, sizeof(line2), "VAL:%02d  SAVED:%02d", getNumber(), red_dur);
        }
        else if (currentMode == 3) {
            snprintf(line1, sizeof(line1), "MODE 3: SET YEL ");
            snprintf(line2, sizeof(line2), "VAL:%02d  SAVED:%02d", getNumber(), yellow_dur);
        }
        else if (currentMode == 4) {
            snprintf(line1, sizeof(line1), "MODE 4: SET GRN ");
            snprintf(line2, sizeof(line2), "VAL:%02d  SAVED:%02d", getNumber(), green_dur);
        }

        lcd_goto_XY(0, 0);
        lcd_send_string(line1);
        lcd_goto_XY(1, 0);
        lcd_send_string(line2);
    }
}

static void setTrafficModule1(uint8_t r, uint8_t y, uint8_t g)
{
    if (r) {
        HAL_GPIO_WritePin(GPIOB, Traffic_Light1_A_Pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOB, Traffic_Light1_B_Pin, GPIO_PIN_SET);
    } else if (y) {
        HAL_GPIO_WritePin(GPIOB, Traffic_Light1_A_Pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOB, Traffic_Light1_B_Pin, GPIO_PIN_RESET);
    } else if (g) {
        HAL_GPIO_WritePin(GPIOB, Traffic_Light1_A_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOB, Traffic_Light1_B_Pin, GPIO_PIN_SET);
    } else {
        HAL_GPIO_WritePin(GPIOB, Traffic_Light1_A_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOB, Traffic_Light1_B_Pin, GPIO_PIN_RESET);
    }
}

static void setTrafficModule2(uint8_t r, uint8_t y, uint8_t g)
{
    if (r) {
        HAL_GPIO_WritePin(GPIOB, Traffic_Light2_A_Pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOB, Traffic_Light2_B_Pin, GPIO_PIN_SET);
    } else if (y) {
        HAL_GPIO_WritePin(GPIOB, Traffic_Light2_A_Pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOB, Traffic_Light2_B_Pin, GPIO_PIN_RESET);
    } else if (g) {
        HAL_GPIO_WritePin(GPIOB, Traffic_Light2_A_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOB, Traffic_Light2_B_Pin, GPIO_PIN_SET);
    } else {
        HAL_GPIO_WritePin(GPIOB, Traffic_Light2_A_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOB, Traffic_Light2_B_Pin, GPIO_PIN_RESET);
    }
}

static void showTrafficLights(uint8_t r1, uint8_t y1, uint8_t g1,
                              uint8_t r2, uint8_t y2, uint8_t g2)
{
    setTrafficModule1(r1, y1, g1);
    setTrafficModule2(r2, y2, g2);
}

void clearLED(void)
{
    showTrafficLights(0, 0, 0, 0, 0, 0);
}

void resetstate(void)
{
    red_state = 1;
    yellow_state = 0;
    green_state = 0;
    other_red_state = 0;
    other_yellow_state = 0;
    other_green_state = 1;
}

typedef enum {
    PHASE_RED_GREEN,
    PHASE_RED_YELLOW,
    PHASE_GREEN_RED,
    PHASE_YELLOW_RED
} TrafficPhase;

static TrafficPhase trafficPhase = PHASE_RED_GREEN;
static int secondsLeft = 0;
static uint8_t isNewPhase = 1;

void resetTrafficFSM(void)
{
    trafficPhase = PHASE_RED_GREEN;
    isNewPhase = 1;
    secondsLeft = 0;
    setTimer1(1000);
}

void displayManualMode(void)
{
    if (consume_button_press(1))
    {
        switch (trafficPhase)
        {
            case PHASE_RED_GREEN: trafficPhase = PHASE_RED_YELLOW; break;
            case PHASE_RED_YELLOW: trafficPhase = PHASE_GREEN_RED; break;
            case PHASE_GREEN_RED: trafficPhase = PHASE_YELLOW_RED; break;
            case PHASE_YELLOW_RED: trafficPhase = PHASE_RED_GREEN; break;
            default: trafficPhase = PHASE_RED_GREEN; break;
        }
        isNewPhase = 1;
    }

    switch (trafficPhase)
    {
        case PHASE_RED_GREEN:
            if (isNewPhase) { showTrafficLights(1, 0, 0, 0, 0, 1); isNewPhase = 0; }
            break;
        case PHASE_RED_YELLOW:
            if (isNewPhase) { showTrafficLights(1, 0, 0, 0, 1, 0); isNewPhase = 0; }
            break;
        case PHASE_GREEN_RED:
            if (isNewPhase) { showTrafficLights(0, 0, 1, 1, 0, 0); isNewPhase = 0; }
            break;
        case PHASE_YELLOW_RED:
            if (isNewPhase) { showTrafficLights(0, 1, 0, 1, 0, 0); isNewPhase = 0; }
            break;
        default:
            resetTrafficFSM();
            break;
    }
}

void displayMode1(void)
{
    switch (trafficPhase)
    {
        case PHASE_RED_GREEN:
            if (isNewPhase)
            {
                secondsLeft = green_dur;
                showTrafficLights(1, 0, 0, 0, 0, 1);
                isNewPhase = 0;
            }
            updateLEDBuffer(secondsLeft + yellow_dur, secondsLeft);
            if (timer1_flag == 1)
            {
                setTimer1(1000);
                secondsLeft--;
                if (secondsLeft <= 0) { trafficPhase = PHASE_RED_YELLOW; isNewPhase = 1; }
            }
            break;

        case PHASE_RED_YELLOW:
            if (isNewPhase)
            {
                secondsLeft = yellow_dur;
                showTrafficLights(1, 0, 0, 0, 1, 0);
                isNewPhase = 0;
            }
            updateLEDBuffer(secondsLeft, secondsLeft);
            if (timer1_flag == 1)
            {
                setTimer1(1000);
                secondsLeft--;
                if (secondsLeft <= 0) { trafficPhase = PHASE_GREEN_RED; isNewPhase = 1; }
            }
            break;

        case PHASE_GREEN_RED:
            if (isNewPhase)
            {
                secondsLeft = green_dur;
                showTrafficLights(0, 0, 1, 1, 0, 0);
                isNewPhase = 0;
            }
            updateLEDBuffer(secondsLeft, secondsLeft + yellow_dur);
            if (timer1_flag == 1)
            {
                setTimer1(1000);
                secondsLeft--;
                if (secondsLeft <= 0) { trafficPhase = PHASE_YELLOW_RED; isNewPhase = 1; }
            }
            break;

        case PHASE_YELLOW_RED:
            if (isNewPhase)
            {
                secondsLeft = yellow_dur;
                showTrafficLights(0, 1, 0, 1, 0, 0);
                isNewPhase = 0;
            }
            updateLEDBuffer(secondsLeft, secondsLeft);
            if (timer1_flag == 1)
            {
                setTimer1(1000);
                secondsLeft--;
                if (secondsLeft <= 0) { trafficPhase = PHASE_RED_GREEN; isNewPhase = 1; }
            }
            break;

        default:
            resetTrafficFSM();
            break;
    }
}

void displayMode2(void)
{
    updateLEDBuffer(getNumber(), 22);
    if (timer1_flag == 1)
    {
        red_state = 1 - red_state;
        showTrafficLights(red_state, 0, 0, red_state, 0, 0);
        setTimer1(250);
    }
}

void displayMode3(void)
{
    updateLEDBuffer(getNumber(), 33);
    if (timer1_flag == 1)
    {
        yellow_state = 1 - yellow_state;
        showTrafficLights(0, yellow_state, 0, 0, yellow_state, 0);
        setTimer1(250);
    }
}

void displayMode4(void)
{
    updateLEDBuffer(getNumber(), 44);
    if (timer1_flag == 1)
    {
        green_state = 1 - green_state;
        showTrafficLights(0, 0, green_state, 0, 0, green_state);
        setTimer1(250);
    }
}
