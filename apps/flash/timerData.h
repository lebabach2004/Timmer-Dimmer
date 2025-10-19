/*
 * timerData.h
 *
 *  Created on: Jun 25, 2021
 *      Author: TranQuangThai
 */

#ifndef APPS_FLASH_TIMERDATA_H_
#define APPS_FLASH_TIMERDATA_H_

#include "stdint.h"
#include "stdbool.h"
typedef struct
{
    uint8_t timeOn; //second
    uint8_t timeOff; //min
    uint8_t data_timeTriac;
    bool data_is_brake;
    uint16_t data_timeBraking;
} timerData_t;
void timerData_init();
void timerData_updateToFlash();



#endif /* APPS_FLASH_TIMERDATA_H_ */
