/*
 * control.c
 *
 *  Created on: Jun 24, 2021
 *      Author: TranQuangThai
 */
#include "control.h"
#include "led7seg.h"
#include "button.h"
#include "userGpio.h"
#include "timeCheck.h"
#include "buzzer.h"
#include "timerData.h"
extern volatile uint32_t g_sysTime;
extern volatile uint8_t check_brake_state;
uint8_t stateControl = STATE_CONTROL_NONE;
uint8_t timeOnSetting = 10; //second
uint8_t timeOffSetting = 1; //minute
bool is_brake=false;
extern uint8_t flag_setting=1;
extern volatile uint8_t buzzer_enabled;
uint8_t timeOnSetCurrent = 10;
uint8_t timeOffSetCurrent = 1;
uint8_t timeTriac=10;
uint16_t timeBraking = 649;
bool isSettingMode = true;
bool isSettingMode2 = false;
bool isSettingMode3 = false;
bool isSettingMode4 = false;
extern bool isModeTest;
uint8_t flag_Exit_Setting=0;
uint32_t timeRunningOn = 0;
uint32_t timeRunningOff = 0;
volatile bool triac_enabled= false;
void control_brakeMotorSettingCallback()
{
    if(isModeTest) return;
    if(!isSettingMode3){
        isSettingMode3 = true;
        isSettingMode2 = false;
        isSettingMode = false;
        flag_setting=2;
        led7seg_displaybrakeMotor(is_brake);
        buzzer_enabled=1;
    }
}
void control_triacSettingCallback()
{
    if(isModeTest) return;
    if(!isSettingMode2){
        isSettingMode2 = true;
        isSettingMode = false;
        flag_setting=2;
        led7seg_displayTimeTriac(timeTriac);
        buzzer_enabled=1;
    }
}
void control_timebrakingMotorSettingCallback(){
    if(isModeTest) return;
    if(!isSettingMode4){
        isSettingMode4 = true;
        isSettingMode3 = false;
        isSettingMode2 = false;
        isSettingMode = false;
        flag_setting=2;
        led7seg_displayTimeBrakingMotor(timeBraking);
        buzzer_enabled=1;
    }
}
void exit_SettingMode(){
    if(flag_setting==2){
        if(isSettingMode2){
            isSettingMode2 = false;
        }
        if(isSettingMode3){
            isSettingMode3 = false;
        }
        if(isSettingMode4){
            isSettingMode4 = false;
        }
        timerData_updateToFlash();
        flag_setting=1;
        stateControl = STATE_CONTROL_TIME_OFF;
        timeRunningOff = 3;
        flag_Exit_Setting=0;
        buzzer_enabled=1;
    }
}
void control_enterSettingCallback()
{
    if(isModeTest) return;

    if(isSettingMode)
    {
        //save flash
        timeOnSetting = timeOnSetCurrent;
        timeOffSetting = timeOffSetCurrent;
        timerData_updateToFlash();
        isSettingMode = false;
        //buzzer on
//        buzzer_onSave();
        buzzer_enabled=1;

        //run
        timeRunningOn = (uint32_t)timeOnSetting;
        timeRunningOff = (uint32_t)timeOffSetting*60;
        stateControl = STATE_CONTROL_TIME_OFF;
        timeRunningOff = 3;
        flag_Exit_Setting=0;
    }
    else
    {
        isSettingMode = true;
        //buzzer on
//        buzzer_onSave();
        buzzer_enabled=1;
        userGpio_controlRelay_1(false);
        userGpio_controlRelay_2(false);
        timeOnSetCurrent = timeOnSetting;
        timeOffSetCurrent = timeOffSetting;
        led7seg_displayTimeOnOffSetting(timeOnSetCurrent, timeOffSetCurrent);
    }
}
void control_changeTimebrakingMotorCallback(btn_id_t btn){
    if(isModeTest) return;
    if(!isSettingMode4) return;
    if(btn == BTN_ID_ON_PLUS){
        if(timeBraking  <= 990 )
            timeBraking+=10;
        else if(timeBraking!=999)
            timeBraking=999;
        else    timeBraking=100;
    }
    else if(btn == BTN_ID_ON_MIN){
        if(timeBraking>=110)
            timeBraking-=10;
        else if(timeBraking!=100)
            timeBraking=100;
        else    timeBraking=999;
    }
    led7seg_displayTimeBrakingMotor(timeBraking);
}
void control_changebrakeMotorCallback(btn_id_t btn)
{
    if(isModeTest) return;
    if(!isSettingMode3) return;
    if(btn == BTN_ID_ON_PLUS)
    {
        is_brake= true;
    }
    else if(btn == BTN_ID_ON_MIN)
    {
        is_brake= false;
    }
    led7seg_displaybrakeMotor(is_brake);
}
void control_changeTriacCallback(btn_id_t btn)
{
    if(isModeTest) return;
    if(!isSettingMode2) return;
    if(btn == BTN_ID_ON_PLUS)
    {
        if(timeTriac  < 100 )
            timeTriac++;
        else timeTriac = 0;
    }
    else if(btn == BTN_ID_ON_MIN)
    {
        if(timeTriac > 0)
            timeTriac--;
        else timeTriac = 100;
    }
    led7seg_displayTimeTriac(timeTriac);
}
void control_changeTimeCallback(btn_id_t btn)
{
    if(isModeTest) return;
    if(!isSettingMode) return;
    if(btn == BTN_ID_ON_PLUS)
    {
        if(timeOnSetCurrent < 99)
            timeOnSetCurrent++;
        else timeOnSetCurrent = 1;
    }
    else if(btn == BTN_ID_ON_MIN)
    {
        if(timeOnSetCurrent > 1)
            timeOnSetCurrent--;
        else timeOnSetCurrent = 99;
    }
    else if(btn == BTN_ID_OFF_PLUS)
    {
        if(timeOffSetCurrent < 99)
            timeOffSetCurrent++;
        else timeOffSetCurrent = 1;
    }
    else if(btn == BTN_ID_OFF_MIN)
    {
        if(timeOffSetCurrent > 1)
            timeOffSetCurrent--;
        else timeOffSetCurrent = 99;
    }
    led7seg_displayTimeOnOffSetting(timeOnSetCurrent, timeOffSetCurrent);
}


uint32_t timeLastStep = 0;
void control_init()
{
    led7seg_displayTimeOnOffSetting(timeOnSetting, timeOffSetting);
    isSettingMode = false;
    //run
    timeRunningOn = (uint32_t)timeOnSetting;
    timeRunningOff = (uint32_t)timeOffSetting*60;
    stateControl = STATE_CONTROL_TIME_OFF;
    timeRunningOff = 3;
}
void control_controlMotor()
{
    if(!isModeTest)
    {
        if(/*userGpio_getRelaySttIsOn(RELAY_1) || */ userGpio_getRelaySttIsOn(RELAY_2) && (triac_enabled) )
        {
           led_setLed(LED_RED, true);
           led_setLed(LED_BLUE, false);
        }
        else
        {
           led_setLed(LED_RED, false);
           led_setLed(LED_BLUE, true);
        }
    }


    if(isModeTest)
    {
        led7seg_displayTest();
        return;
    }

    if(isSettingMode || isSettingMode2 || isSettingMode3 || isSettingMode4)
    {
        return;
    }

    if(elapsedTime(g_sysTime, timeLastStep) > 999) //1s
    {
        timeLastStep = g_sysTime;
        switch(stateControl)
        {
            //timeon thi dc2 luon on, timeoff thi dc2 luon off, dc1 on som hon va off muon hon 3s
            case STATE_CONTROL_NONE:
                break;
            case STATE_CONTROL_TIME_ON:
               flag_Exit_Setting=1;
               userGpio_controlRelay_2(true);
                triac_enabled=true;
               timeRunningOn--;
               led7seg_displayTimeOnRunning(timeRunningOn);
               if(timeRunningOn == 0)
               {
                   timeRunningOff = (uint32_t)timeOffSetting*60;
                   stateControl = STATE_CONTROL_TIME_OFF;
               }
               break;
            case STATE_CONTROL_TIME_OFF:
                if(check_brake_state == 0 || check_brake_state ==3){
                    userGpio_controlRelay_2(false);
                }

                triac_enabled=false;
                timeRunningOff--;
                led7seg_displayTimeOffRunning(timeRunningOff);
                if(timeRunningOff == ((uint32_t)timeOffSetting * 60 - 4))
                {
//                    userGpio_controlRelay_1(false);
                }
                if(timeRunningOff < 3)
                {
//                    userGpio_controlRelay_1(true);
                }
                if(timeRunningOff == 0)
                {
                    timeRunningOn = (uint32_t)timeOnSetting;
                    stateControl = STATE_CONTROL_TIME_ON;
                }
               break;
            case STATE_CONTROL_MAX:
               break;
        }
    }
}
uint16_t value_delay_ZCR(){
    return (100-timeTriac)*7200/100;
}
