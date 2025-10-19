/*
 * button.c
 *
 *  Created on: Jun 24, 2021
 *      Author: TranQuangThai
 */

#include <button.h>
#include <buzzer.h>
#include <config.h>
#include <control.h>
#include <stdbool.h>
#include <sys/_stdint.h>
#include <timeCheck.h>
#include <userGpio.h>

extern volatile uint32_t g_sysTime;
extern bool isSettingMode;
extern bool isSettingMode2 ;
extern bool isSettingMode3;
extern bool isSettingMode4;
static uint8_t btnPort[NUM_BUTTON] = {BUTTON1_PORT, BUTTON2_PORT, BUTTON3_PORT,BUTTON4_PORT}; /*chi so phan tu chinh la btn_id*/
static uint16_t btnPin[NUM_BUTTON] = {BUTTON1_PIN, BUTTON2_PIN, BUTTON3_PIN,BUTTON4_PIN}; /*chi so phan tu chinh la btn_id*/
btn_profile_t btn[NUM_BUTTON];
bool isFast[NUM_BUTTON] = {0,0,0,0};
uint32_t timeout_setting = 0;
bool isModeTest = false;
extern bool isOneTimeDisplay;
void btn_Pressed_cb(btn_id_t btnId)
{
//    if(btnId == BTN_ID_OFF_PLUS)
//    {
//        if(btn[BTN_ID_OFF_MIN].state_btn >= BTN_STATE_PRESS /*&& btn[BTN_ID_OFF_PLUS].state_btn >= BTN_STATE_PRESS*/)
//        {
//            isModeTest = true;
//            isOneTimeDisplay = false;
//        }
//    }
    //if(btnId != BTN_ID_SET && !isSettingMode) return;
    buzzer_onTouch();
}

void btn_Released_cb(btn_id_t btn, uint32_t timePress)
{
    if(isModeTest)
    {
        if(btn == BTN_ID_ON_MIN)
        {
            userGpio_controlRelay_1(true);
        }
        if(btn == BTN_ID_ON_PLUS)
        {
            userGpio_controlRelay_2(true);
        }
        if(btn == BTN_ID_OFF_MIN)
        {
            userGpio_controlRelay_1(false);
        }
        if(btn == BTN_ID_OFF_PLUS)
        {
            userGpio_controlRelay_2(false);
        }
    }

//    if(btn != BTN_ID_SET)
//    {
    if((isSettingMode) && (timePress < TIME_HOLDING_1))
    {
        control_changeTimeCallback(btn);
        buzzer_onRelease();
    }
    if((isSettingMode2) && (timePress < TIME_HOLDING_1))
    {
        control_changeTriacCallback(btn);
        buzzer_onRelease();
    }
    if((isSettingMode3) && (timePress < TIME_HOLDING_1))
    {
        control_changebrakeMotorCallback(btn);
        buzzer_onRelease();
    }
    if((isSettingMode4) && (timePress < TIME_HOLDING_1))
    {
        control_changeTimebrakingMotorCallback(btn);
        buzzer_onRelease();
    }
    //}
    isFast[btn] = false;

}

void btn_checkFast()
{
    uint8_t i;
    for(i = 0; i < NUM_BUTTON; i++)
    {
        if(isFast[i])
        {
            control_changeTimeCallback((btn_id_t)i);
        }
    }
}

void check_save_setting()
{
    if((btn[BTN_ID_ON_PLUS].state_btn != BTN_STATE_RELEASE) || (btn[BTN_ID_ON_MIN].state_btn != BTN_STATE_RELEASE)
     || (btn[BTN_ID_OFF_PLUS].state_btn != BTN_STATE_RELEASE) || (btn[BTN_ID_OFF_MIN].state_btn != BTN_STATE_RELEASE))
    {
        timeout_setting=g_sysTime;
    }
    else if((elapsedTime(g_sysTime, timeout_setting) > 5000)) //5s
    {
        control_enterSettingCallback();
    }
}
void btn_Hold_cb(btn_id_t btnId, uint32_t timeHold)
{
//    if(isSettingMode == false)
//    {
        if (timeHold == TIME_HOLDING_2)
        {
            //timeout_setting=g_sysTime;
            if(flag_setting==1){
                control_enterSettingCallback();
            }
            else{
                exit_SettingMode();
            }
        }
        if (timeHold == TIME_HOLDING_4)
        {
            //timeout_setting=g_sysTime;
            control_triacSettingCallback();
        }
        if (timeHold == TIME_HOLDING_5)
        {
            //timeout_setting=g_sysTime;
            control_brakeMotorSettingCallback();
        }
        if(timeHold == TIME_HOLDING_3)
        {
            control_timebrakingMotorSettingCallback();
        }

    //}
//    else
//    {
//        if(timeHold == TIME_HOLDING_2)
//        {
//            if(isSettingMode)
//                isFast[btnId] = true;
//        }
//    }
}
void btn_eventTask()
{
    uint8_t i;
    for(i = 0; i < NUM_BUTTON; i++)
    {
        if(btn[i].state_btn != BTN_STATE_RELEASE && btn[i].state_btn != BTN_STATE_DEBOUNCE)
        {
            if(BTN_PIN_RELEASED(btnPort[i],btnPin[i], ACTIVE_LOW))
            {
                btn[i].timePress = g_sysTime - btn[i].timeStartPress;
                btn_Released_cb((btn_id_t)i, btn[i].timePress);                         //event released
                btn[i].state_btn = BTN_STATE_RELEASE;
            }
        }
        switch(btn[i].state_btn)
        {
            case BTN_STATE_RELEASE:
            {
                if(BTN_PIN_PRESSED(btnPort[i],btnPin[i], ACTIVE_LOW))
                {
                    btn[i].state_btn = BTN_STATE_DEBOUNCE;
                    btn[i].timeStartPress = g_sysTime;
                }
                break;
            }
            case BTN_STATE_DEBOUNCE:
            {
                if(elapsedTime(g_sysTime,btn[i].timeStartPress) > TIME_DEBOUNCE)
                {
                    if(BTN_PIN_PRESSED(btnPort[i],btnPin[i], ACTIVE_LOW))
                    {
                        // log_info("event press, timeStartPress %d",btn[i].timeStartPress);
                        btn_Pressed_cb((btn_id_t)i);
                        btn[i].state_btn = BTN_STATE_PRESS;       //event pressed
                    }
                    else btn[i].state_btn = BTN_STATE_RELEASE;
                }
                break;
            }
            case BTN_STATE_PRESS:
                if(elapsedTime(g_sysTime, btn[i].timeStartPress) > TIME_HOLDING_1)
                {
                    // log_info("time holding 1: %d",elapsedTime(g_sysTime, btn[i].timeStartPress));
                    btn[i].state_btn = BTN_STATE_HOLD1;
                    btn_Hold_cb((btn_id_t)i, TIME_HOLDING_1);
                }
                break;
            case BTN_STATE_HOLD1:
                if(elapsedTime(g_sysTime, btn[i].timeStartPress) > TIME_HOLDING_2)
                {
                    // log_info("time holding 2: %d",elapsedTime(g_sysTime, btn[i].timeStartPress));
                    btn[i].state_btn = BTN_STATE_HOLD2;
                    btn_Hold_cb((btn_id_t)i, TIME_HOLDING_2);
                }
            break;
            case BTN_STATE_HOLD2:
                if(elapsedTime(g_sysTime, btn[i].timeStartPress) > TIME_HOLDING_4)
                {
                    // log_info("time holding 3: %d",elapsedTime(g_sysTime, btn[i].timeStartPress));
                    btn[i].state_btn = BTN_STATE_HOLD4;
                    btn_Hold_cb((btn_id_t)i, TIME_HOLDING_4);
                }
                    break;
            case BTN_STATE_HOLD4:
                if(elapsedTime(g_sysTime, btn[i].timeStartPress) > TIME_HOLDING_5)
                 {
                    // log_info("time holding 3: %d",elapsedTime(g_sysTime, btn[i].timeStartPress));
                    btn[i].state_btn = BTN_STATE_HOLD5;
                    btn_Hold_cb((btn_id_t)i, TIME_HOLDING_5);
                }
                    break;
            case BTN_STATE_HOLD5:
                if(elapsedTime(g_sysTime, btn[i].timeStartPress) > TIME_HOLDING_3)
                 {
                    // log_info("time holding 3: %d",elapsedTime(g_sysTime, btn[i].timeStartPress));
                    btn[i].state_btn = BTN_STATE_HOLD3;
                    btn_Hold_cb((btn_id_t)i, TIME_HOLDING_3);
                }
                    break;
            case BTN_STATE_HOLD3:
                if(elapsedTime(g_sysTime, btn[i].timeStartPress) > TIME_HOLDING_6)
                 {
                    // log_info("time holding 3: %d",elapsedTime(g_sysTime, btn[i].timeStartPress));
                    btn[i].state_btn = BTN_STATE_HOLD6;
                    btn_Hold_cb((btn_id_t)i, TIME_HOLDING_6);
                }
            break;
            case BTN_STATE_HOLD6:
            break;
        }
    }
}

