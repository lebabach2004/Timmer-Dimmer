/*
 * control.h
 *
 *  Created on: Jun 24, 2021
 *      Author: TranQuangThai
 */

#ifndef APPS_CONTROL_H_
#define APPS_CONTROL_H_

#include "button.h"
enum
{
    STATE_CONTROL_NONE = 0,
    STATE_CONTROL_TIME_ON,
    STATE_CONTROL_TIME_OFF,
    STATE_CONTROL_MAX

};
extern volatile bool triac_enabled ;
extern uint8_t flag_setting;
void control_init();
void exit_SettingMode();
void control_triacSettingCallback();
void control_enterSettingCallback();
void control_brakeMotorSettingCallback();
void control_timebrakingMotorSettingCallback();
void control_changeTimeCallback(btn_id_t btn);
void control_changeTriacCallback(btn_id_t btn);
void control_changebrakeMotorCallback(btn_id_t btn);
void control_changeTimebrakingMotorCallback(btn_id_t btn);
void control_controlMotor();
uint16_t value_delay_ZCR();
#endif /* APPS_CONTROL_H_ */
