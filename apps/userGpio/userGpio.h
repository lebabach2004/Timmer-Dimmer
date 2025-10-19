/*
 * userGpio.h
 *
 *  Created on: Jun 24, 2021
 *      Author: TranQuangThai
 */

#ifndef APPS_USERGPIO_USERGPIO_H_
#define APPS_USERGPIO_USERGPIO_H_

#include "stdbool.h"
#include "stdint.h"
enum
{
    RELAY_1 = 0,
    RELAY_2 = 1
};


extern volatile uint8_t triac_pulse_phase;
typedef enum{
    delay_state,
    on_begin,
    on_second
} Control_state;
extern Control_state control_state;


void userGpio_wtdFeed();
void userGpio_init();

bool userGpio_getRelaySttIsOn(uint8_t relay);
void userGpio_checkControlRelay();
void userGpio_controlRelay_1(bool isOn);
void userGpio_controlRelay_2(bool isOn);
#endif /* APPS_USERGPIO_USERGPIO_H_ */
