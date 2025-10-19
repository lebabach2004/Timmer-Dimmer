/*
 * button.h
 *
 *  Created on: Jun 24, 2021
 *      Author: TranQuangThai
 */

#ifndef APPS_USERGPIO_BUTTON_H_
#define APPS_USERGPIO_BUTTON_H_

#include "driverlib.h"
typedef enum
{
    BTN_ID_1 = 0,
    BTN_ID_2,
    BTN_ID_3,
    BTN_ID_4,
    NUM_BUTTON
} btn_id_t;
//#define BTN_ID_SET      BTN_ID_1
//#define BTN_ID_ON_PLUS  BTN_ID_3
//#define BTN_ID_ON_MIN   BTN_ID_4
//#define BTN_ID_OFF_PLUS BTN_ID_1
//#define BTN_ID_OFF_MIN  BTN_ID_2

#define BTN_ID_ON_PLUS  BTN_ID_4
#define BTN_ID_ON_MIN   BTN_ID_2
#define BTN_ID_OFF_PLUS BTN_ID_3
#define BTN_ID_OFF_MIN  BTN_ID_1

typedef enum
{
    BTN_STATE_RELEASE = 0,
    BTN_STATE_DEBOUNCE,
    BTN_STATE_PRESS,
    BTN_STATE_HOLD1,
    BTN_STATE_HOLD2,
    BTN_STATE_HOLD3,
    BTN_STATE_HOLD4,
    BTN_STATE_HOLD5,
    BTN_STATE_HOLD6,
} btn_state_t;


typedef struct
{
    uint8_t id_btn;
    btn_state_t state_btn;
    uint32_t timeStartPress;            //thoi diem nhan
    uint32_t timePress;
}   btn_profile_t;

typedef enum
{
    ACTIVE_LOW = 0,
    ACTIVE_HIGH = 1
} btn_press_active_t;
#define TIME_DEBOUNCE 30        //ms
#define TIME_HOLDING_1 1000     //ms
#define TIME_HOLDING_2 2000     //ms
#define TIME_HOLDING_3 11000    //ms
#define TIME_HOLDING_4 5000     //ms
#define TIME_HOLDING_5 8000     //ms
#define TIME_HOLDING_6 15000    //ms
#define BTN_PIN_PRESSED(gpioPort,gpioPin, active) (GPIO_getInputPinValue(gpioPort,gpioPin) == active)
#define BTN_PIN_RELEASED(gpioPort,gpioPin, active) (GPIO_getInputPinValue(gpioPort,gpioPin) != active)

void btn_eventTask();
void btn_checkFast();
void check_save_setting();
#endif /* APPS_USERGPIO_BUTTON_H_ */
