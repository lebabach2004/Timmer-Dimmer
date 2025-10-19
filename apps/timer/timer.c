/*
 * timer.c
 *
 *  Created on: Apr 19, 2021
 *      Author: TranQuangThai
 */
#include "stdint.h"
#include <msp430.h>                      // Generic MSP430 Device Include
#include <userGpio.h>
#include "driverlib.h"
#include "gpio.h"
#include "led7seg.h"
#include "control.h"
#define TIMER_PERIOD 3200      //200us

volatile uint32_t g_sysTime = 0;
volatile uint8_t g_run1msFlag = 0;
volatile uint8_t g_run200usFlag = 0;
volatile uint8_t s_200usTick = 0;
volatile uint16_t s_1000msCnt = 0;
volatile uint32_t g_sysTimeS = 0;
volatile uint8_t cnt_timer=0;
extern volatile uint8_t check_brake_state;
extern volatile bool g_beforemain;
volatile uint8_t is_pulse_phalse_off=0;
extern bool is_brake;
extern uint16_t timeBraking;
extern uint8_t flag_Exit_Setting;
volatile uint8_t buzzer_enabled =0;
volatile uint16_t buzzer_tick =0;
//******************************************************************************
//
//This is the TIMER1_A0 interrupt vector service routine.
//
//******************************************************************************
#if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
#pragma vector=TIMER0_A0_VECTOR
__interrupt
#elif defined(__GNUC__)
__attribute__((interrupt(TIMER0_A0_VECTOR)))
#endif
void TIMERA0_ISR (void)
{
    userGpio_checkControlRelay();
    if (buzzer_enabled){
        if(++buzzer_tick==1000){
            buzzer_enabled=0;
            buzzer_tick=0;
        }
        P2OUT ^= BIT2;
    }
    else{
        P2OUT &= ~BIT2;
    }
    if(++s_200usTick == 5)
    {
        s_200usTick = 0;
        g_sysTime ++;
        g_run1msFlag = 1;
        if(++s_1000msCnt == 1000)
        {
            s_1000msCnt = 0;
        }
        if(g_beforemain)
        {
            userGpio_wtdFeed();
        }
        led7segScan();
    }
    led7seg_serial595();
    g_run200usFlag = 1;
}
uint16_t t2 = 0;
#if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
#pragma vector = TIMER1_A0_VECTOR
__interrupt void TIMER1_A0_ISR(void)
#elif defined(__GNUC__)
void __attribute__ ((interrupt(TIMER1_A0_VECTOR))) TIMER1_A0_ISR(void)
#else
#error Compiler not supported!
#endif
{
    Timer_A_clearCaptureCompareInterrupt(TIMER_A1_BASE, TIMER_A_CAPTURECOMPARE_REGISTER_0);
    if(triac_enabled)
    {
        if (triac_pulse_phase==1){
            triac_pulse_phase = 2;
            userGpio_controlRelay_1(true);
            userGpio_checkControlRelay();
            led7seg_serial595();
    //        Timer_A_setCompareValue(TIMER_A1_BASE,TIMER_A_CAPTURECOMPARE_REGISTER_0,170 - 1);
    //        Timer_A_clear(TIMER_A1_BASE);
    //        Timer_A_startCounter(TIMER_A1_BASE, TIMER_A_UP_MODE);
            t2 = 10000 - value_delay_ZCR();
            if(t2 > 2000) t2 = 2000;
            TA1CCR0 = t2;
            TA1CTL |= TACLR;
            TA1CTL |= MC_1;
           }
           else if(triac_pulse_phase==2){
               if(control_state==on_begin){
                   triac_pulse_phase = 1;
                   userGpio_controlRelay_1(false);
                   userGpio_checkControlRelay();
                   led7seg_serial595();
    //               GPIO_setOutputLowOnPin(GPIO_PORT_P2, GPIO_PIN0);
//                   Timer_A_setCompareValue(TIMER_A1_BASE,TIMER_A_CAPTURECOMPARE_REGISTER_0,10000 - 1);
//                   Timer_A_clear(TIMER_A1_BASE);
//                   Timer_A_startCounter(TIMER_A1_BASE, TIMER_A_UP_MODE);
                   TA1CCR0 = 10000 - t2;
                   TA1CTL |= TACLR;
                   TA1CTL |= MC_1;
                   control_state=on_second;
               }
               else if(control_state==on_second){
                   triac_pulse_phase=0;
                   userGpio_controlRelay_1(false);
                   userGpio_checkControlRelay();
                   led7seg_serial595();
    //               GPIO_setOutputLowOnPin(GPIO_PORT_P2, GPIO_PIN0);
    //               Timer_A_stop(TIMER_A1_BASE);
                   TA1CTL &= ~MC_3;
                   control_state=delay_state;
               }
           }
    }
    else{
        if(is_brake && flag_Exit_Setting){
            switch(check_brake_state){
            case 0:
                cnt_timer++;
                userGpio_controlRelay_1(false);
                userGpio_controlRelay_2(false);
                userGpio_checkControlRelay();
                led7seg_serial595();
                if(cnt_timer == ( (timeBraking+1)/10) ){
                    check_brake_state=1;
                    cnt_timer=0;
                }
                break;
            case 1:
                if(!is_pulse_phalse_off){
                    cnt_timer++;
                    is_pulse_phalse_off=1;
                    userGpio_controlRelay_1(true);
                    userGpio_controlRelay_2(true);
                    userGpio_checkControlRelay();
                    led7seg_serial595();
                    TA1CCR0 = 2000 - 1;
                    TA1CTL |= TACLR;
                    TA1CTL |= MC_1;
                }
                else{
                    is_pulse_phalse_off=0;
                    userGpio_controlRelay_1(false);
                    userGpio_checkControlRelay();
                    led7seg_serial595();
                    TA1CTL &= ~MC_3;
                }
                if(cnt_timer==31){
                    check_brake_state=2;
                    cnt_timer=0;
                }
                break;
            case 2:
                userGpio_controlRelay_1(false);
                userGpio_controlRelay_2(false);
                userGpio_checkControlRelay();
                led7seg_serial595();
                check_brake_state=3;
            default:
                break;
            }
        }
    }
}
void timerInit()
{
    TA0CCTL0 |= CCIE;
    TA0CCR0 = 3200;
    TA0CTL |= TASSEL__SMCLK | MC__UP ;


    TA1CCTL0 = CCIE;
    TA1CCR0 = 20000 - 1;
    TA1EX0 = TAIDEX_1;
    TA1CTL = TASSEL__SMCLK | ID_3 | MC_0 ;

//        //Start timer
//   Timer_A_clearTimerInterrupt(TIMER_A0_BASE);
//
//   Timer_A_initUpModeParam param = {0};
//   param.clockSource = TIMER_A_CLOCKSOURCE_SMCLK;
//   param.clockSourceDivider = TIMER_A_CLOCKSOURCE_DIVIDER_1;
//   param.timerPeriod = TIMER_PERIOD;
//   param.timerInterruptEnable_TAIE = TIMER_A_TAIE_INTERRUPT_DISABLE;
//   param.captureCompareInterruptEnable_CCR0_CCIE = TIMER_A_CAPTURECOMPARE_INTERRUPT_ENABLE;
//   param.timerClear = TIMER_A_DO_CLEAR;
//   param.startTimer = true;
//   Timer_A_initUpMode(TIMER_A0_BASE, &param);
//   Timer_A_startCounter(TIMER_A0_BASE,TIMER_A_UP_MODE);

//    Timer_A_initUpModeParam timer1Config = {
//           .clockSource = TIMER_A_CLOCKSOURCE_SMCLK,
//           .clockSourceDivider = TIMER_A_CLOCKSOURCE_DIVIDER_16,
//           .timerPeriod = 20000 - 1,
//           .timerInterruptEnable_TAIE = TIMER_A_TAIE_INTERRUPT_DISABLE,
//           .captureCompareInterruptEnable_CCR0_CCIE = TIMER_A_CCIE_CCR0_INTERRUPT_ENABLE,
//           .timerClear = TIMER_A_DO_CLEAR,
//           .startTimer = false
//    };
//    Timer_A_initUpMode(TIMER_A1_BASE, &timer1Config);


}
