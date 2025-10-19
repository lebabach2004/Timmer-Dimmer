/*
 * timerData.c
 *
 *  Created on: Jun 25, 2021
 *      Author: TranQuangThai
 */
#include "timerData.h"
#include "flash_app.h"

timerData_t dataTime = {10,1,10,false};
extern uint8_t timeOnSetting; //second
extern uint8_t timeOffSetting; //minute
extern bool is_brake;
extern uint8_t timeTriac;
extern uint16_t timeBraking;
extern uint8_t timeOnSetCurrent;
extern uint8_t timeOffSetCurrent;
void timerData_updateToFlash()
{
    dataTime.timeOn = timeOnSetting;
    dataTime.timeOff = timeOffSetting;
    dataTime.data_timeTriac=timeTriac;
    dataTime.data_is_brake=is_brake;
    dataTime.data_timeBraking=timeBraking;
    flash_app_writeBlock((uint8_t *)&dataTime, USER_CONFIG_BLOCK, sizeof(dataTime));
}
void timerData_init()
{
    bool readOk = flash_app_readData((uint8_t*)&dataTime,USER_CONFIG_BLOCK,sizeof(dataTime));

    if(!readOk)
    {
        timerData_updateToFlash();
    }
    else
    {
        timeOnSetting = dataTime.timeOn;
        timeOffSetting = dataTime.timeOff;
        timeOnSetCurrent = timeOnSetting;
        timeOffSetCurrent = timeOffSetting;
        timeTriac=dataTime.data_timeTriac;
        is_brake=dataTime.data_is_brake;
        timeBraking=dataTime.data_timeBraking;
    }
}
