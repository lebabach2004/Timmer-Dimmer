/*
 * led7seg.h
 *
 *  Created on: Jun 24, 2021
 *      Author: TranQuangThai
 */

#ifndef APPS_USERGPIO_LED7SEG_H_
#define APPS_USERGPIO_LED7SEG_H_

#include "stdbool.h"
#include "stdint.h"

enum
{
    LED_BLUE = 0,
    LED_RED,
    LED_NUM
};
enum{
    LED_7COM_IDX_1 = 0,
    LED_7COM_IDX_2,
    LED_7COM_IDX_3,
    LED_7COM_IDX_4,
    LED_7COM_IDX_MAX,
};
typedef enum
{
    CODE_0 = 0,
    CODE_1,
    CODE_2,
    CODE_3,
    CODE_4,
    CODE_5,
    CODE_6,
    CODE_7,
    CODE_8,
    CODE_9,
    CODE_OFF,       //tat  het led
    NUM_OF_CODE7
} code7seg_id_t;
void led7seg_displayTest();
void led7seg_serial595();
void led7segScan();
void led_setLed(uint8_t ledIdx, bool isOn);
void led7seg_displayTimeOnOffSetting(uint8_t timeOn, uint8_t timeOff);
void led7seg_displayTimeOnRunning(uint32_t timeOnSecond);
void led7seg_displayTimeOffRunning(uint32_t timeOffSecond);
void led7seg_displayTimeTriac(uint8_t timeTriac);
void led7seg_displaybrakeMotor(bool is_brake);
void led7seg_displayTimeBrakingMotor(uint16_t timeBraking);
#endif /* APPS_USERGPIO_LED7SEG_H_ */
