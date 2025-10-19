/*
 * userUart.h
 *
 *  Created on: Jan 13, 2022
 *      Author: tranq
 */

#ifndef APPS_USERUART_USERUART_H_
#define APPS_USERUART_USERUART_H_
#include "stdint.h"

void userUart_process();
void userUart_init();
void userUart_transmitData(uint8_t* data, uint16_t len);

#endif /* APPS_USERUART_USERUART_H_ */
