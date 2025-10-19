/*
 * config.h
 *
 *  Created on: Jun 24, 2021
 *      Author: TranQuangThai
 */

#ifndef CONFIG_H_
#define CONFIG_H_
#include "gpio.h"


#define SHCP_PORT   GPIO_PORT_P1
#define SHCP_PIN    GPIO_PIN2

#define STCP_PORT   GPIO_PORT_P1
#define STCP_PIN    GPIO_PIN3

#define DS_PORT     GPIO_PORT_P1
#define DS_PIN      GPIO_PIN0


#define ZCR_PORT    GPIO_PORT_P1
#define ZCR_PIN     GPIO_PIN1


#define BUTTON1_PORT    GPIO_PORT_P1
#define BUTTON1_PIN     GPIO_PIN4

#define BUTTON2_PORT    GPIO_PORT_P1
#define BUTTON2_PIN     GPIO_PIN5

#define BUTTON3_PORT    GPIO_PORT_P1
#define BUTTON3_PIN     GPIO_PIN6

#define BUTTON4_PORT    GPIO_PORT_P1
#define BUTTON4_PIN     GPIO_PIN7

//#define BUTTON5_PORT    GPIO_PORT_P1
//#define BUTTON5_PIN     GPIO_PIN7
//
//#define WDI_MCU_PORT    GPIO_PORT_P2
//#define WDI_MCU_PIN     GPIO_PIN0

#define BUZZER_PORT     GPIO_PORT_P3
#define BUZZER_PIN      GPIO_PIN3


#endif /* CONFIG_H_ */
