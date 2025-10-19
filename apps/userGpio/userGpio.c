/*
 * userGpio.c
 *
 *  Created on: Jun 24, 2021
 *      Author: TranQuangThai
 */
#include <userGpio.h>
#include "config.h"
#include "timeCheck.h"
#include "led7seg.h"
#include "driverlib.h"
#include "control.h"
volatile uint8_t check_brake_state=1;
extern bool hc595State[24];
#define RELAY1_PIN  6
#define RELAY2_PIN  7
#define TURN_RELAY_1_ON (hc595State[6]=true)
#define TURN_RELAY_1_OFF (hc595State[6]=false)
#define WTD_STATE (hc595State[7])

volatile uint8_t triac_pulse_phase=0;
Control_state control_state=delay_state;

#define TURN_RELAY_2_ON (hc595State[5]=true)
#define TURN_RELAY_2_OFF (hc595State[5]=false)
extern bool isModeTest;
extern volatile uint32_t g_sysTime;
extern bool is_brake;
extern uint8_t flag_Exit_Setting;

uint32_t timeLastZCR = 0;
uint32_t lastTimeControl[2] = {0,0};
bool relaySttCurrent[2] = {false, false};
bool relaySttExpect[2] = {false, false};

void userGpio_wtdFeed()     //10ms
{
    //P2OUT ^= BIT0;
    WTD_STATE ^= 0x01;
}
void userGpio_initZeroCatch()
{
    P1REN |= (BIT1);
    P1OUT |= (BIT1);
    P1IE |= (BIT1);
    P1IES &= ~BIT1;
    P1IFG |= (BIT1);
//    //config EXTI
//    //Enable S1 internal resistance as pull-Up resistance
//    GPIO_setAsInputPinWithPullUpResistor(ZCR_PORT,ZCR_PIN);
//    //S1 interrupt enabled
//    GPIO_enableInterrupt(ZCR_PORT,ZCR_PIN);
//    //S1 Hi/Lo edge
//    GPIO_selectInterruptEdge(ZCR_PORT,ZCR_PIN,GPIO_HIGH_TO_LOW_TRANSITION);
//    //S1 IFG cleared
//    GPIO_clearInterrupt(ZCR_PORT, ZCR_PIN);
}
#if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
#pragma vector=PORT1_VECTOR
__interrupt
#elif defined(__GNUC__)
__attribute__((interrupt(PORT1_VECTOR)))
#endif
void P1_ISR (void)
{
    timeLastZCR = g_sysTime;
    //S1 IFG cleared
    GPIO_clearInterrupt(ZCR_PORT,ZCR_PIN);
    if(triac_enabled){
//        Timer_A_clear(TIMER_A1_BASE);
//        Timer_A_setCompareValue(TIMER_A1_BASE,TIMER_A_CAPTURECOMPARE_REGISTER_0,2000);
        TA1CTL |= TACLR;
        TA1CCR0 = 1000+value_delay_ZCR();
        triac_pulse_phase=1;
        control_state=on_begin;
//        Timer_A_startCounter(TIMER_A1_BASE, TIMER_A_UP_MODE);
        TA1CTL |= MC_1;
        check_brake_state=0;
    }
    else{
        if(is_brake && flag_Exit_Setting){
            if(check_brake_state==0){
                TA1CCR0 = 10000;
                TA1CTL |= MC_1;
            }
            if(check_brake_state==1){
                TA1CCR0 = 1000;
                TA1CTL |= MC_1;
            }
        }
    }
}
void userGpio_init()
{
    //P1DIR |= (BIT7 | BIT6 | BIT0);            //SHCP_PIN   STCP_PIN   DS_PIN
    P1DIR |= (BIT2 | BIT3 | BIT0);              //SHCP_PIN   STCP_PIN   DS_PIN
    //P2DIR |= (BIT0);        //WDI_MCU_PIN

    P1REN |= (BIT4|BIT5|BIT6|BIT7);
    P1OUT |= (BIT4|BIT5|BIT6|BIT7);
//    GPIO_setAsOutputPin(SHCP_PORT, SHCP_PIN);
//    GPIO_setAsOutputPin(STCP_PORT, STCP_PIN);
//    GPIO_setAsOutputPin(DS_PORT, DS_PIN);
//    GPIO_setAsOutputPin(WDI_MCU_PORT, WDI_MCU_PIN);
//
//    GPIO_setAsInputPinWithPullUpResistor(BUTTON1_PORT, BUTTON1_PIN);
//    GPIO_setAsInputPinWithPullUpResistor(BUTTON2_PORT, BUTTON2_PIN);
//    GPIO_setAsInputPinWithPullUpResistor(BUTTON3_PORT, BUTTON3_PIN);
//    GPIO_setAsInputPinWithPullUpResistor(BUTTON4_PORT, BUTTON4_PIN);
//    GPIO_setAsInputPinWithPullUpResistor(BUTTON5_PORT, BUTTON5_PIN);

    userGpio_initZeroCatch();
}
void userGpio_checkControlRelay()
{
//    if(relaySttExpect[RELAY_1] != relaySttCurrent[RELAY_1])
//    {
//        if((elapsedTime(g_sysTime, timeLastZCR) > 13 && elapsedTime(g_sysTime, timeLastZCR) < 15)   //turn after 1cycle 20ms: 13ms + 7ms(delayRelay)
//                || ((elapsedTime(g_sysTime, lastTimeControl[RELAY_1]) > 100) && !isModeTest))                          //hoac timeout do loi ZCR
//        {
//            if(relaySttExpect[RELAY_1] == true) TURN_RELAY_1_ON;
//            else TURN_RELAY_1_OFF;
//
//            relaySttCurrent[RELAY_1] = relaySttExpect[RELAY_1];
//        }
//    }
//    if(relaySttExpect[RELAY_2] != relaySttCurrent[RELAY_2])
//    {
//        if((elapsedTime(g_sysTime, timeLastZCR) > 13 && elapsedTime(g_sysTime, timeLastZCR) < 15)   //turn after 1cycle 20ms: 13ms + 7ms(delayRelay)
//                || ((elapsedTime(g_sysTime, lastTimeControl[RELAY_2]) > 100) && !isModeTest))                          //hoac timeout do loi ZCR
//        {
//            if(relaySttExpect[RELAY_2] == true) TURN_RELAY_2_ON;
//            else TURN_RELAY_2_OFF;
//
//            relaySttCurrent[RELAY_2] = relaySttExpect[RELAY_2];
//        }
//    }
//    TURN_RELAY_2_ON;
    if(relaySttExpect[RELAY_1] != relaySttCurrent[RELAY_1]){
        if(!isModeTest){
            if(relaySttExpect[RELAY_1] == true) TURN_RELAY_1_ON;
            else TURN_RELAY_1_OFF;
            relaySttCurrent[RELAY_1] = relaySttExpect[RELAY_1];
        }
    }
    if(relaySttExpect[RELAY_2] != relaySttCurrent[RELAY_2]){
        if(!isModeTest){
            if(relaySttExpect[RELAY_2] == true) TURN_RELAY_2_ON;
            else TURN_RELAY_2_OFF;
            relaySttCurrent[RELAY_2] = relaySttExpect[RELAY_2];
        }
    }
}
bool userGpio_getRelaySttIsOn(uint8_t relay)
{
    return relaySttCurrent[relay];
}
void userGpio_controlRelay_1(bool isOn)
{
    relaySttExpect[RELAY_1] = isOn;
    lastTimeControl[RELAY_1] = g_sysTime;
}

void userGpio_controlRelay_2(bool isOn)
{
    relaySttExpect[RELAY_2] = isOn;
    lastTimeControl[RELAY_2] = g_sysTime;
}


