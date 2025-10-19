/*
 * led7seg.c
 *
 *  Created on: Jun 24, 2021
 *      Author: TranQuangThai
 */
#include <led7seg.h>
#include "gpio.h"
#include "driverlib.h"
#include "timeCheck.h"
//#include "stdlib.h"
//#include "string.h"
#define HC595_DS_1  (P1OUT |= BIT0)
#define HC595_DS_0  (P1OUT &= ~BIT0)

#define HC595_STCP_1    (P1OUT |= BIT3)
#define HC595_STCP_0    (P1OUT &= ~BIT3)
#define HC595_SHCP_1    (P1OUT |= BIT2)
#define HC595_SHCP_0    (P1OUT &= ~BIT2)


const uint8_t CODE_7SEG[NUM_OF_CODE7] = {0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90,0xFF};
uint8_t s_codeLed7displays[LED_7COM_IDX_MAX] = {0xFF, 0xFF, 0xFF, 0xFF};        //CODE_OFF
//chi co cac led data7seg thi  = 0, cac led con lai 1 la off
bool hc595State[24] = {false, false, false, false, false, false, false, false, true, true, true, true, true, true, true, true, false, false, false, false, false, false, false, false};

uint8_t led7ComBitIdx[4] = {11,12,13,14};
uint8_t ledSingleIdx[2] = {9,10};
//uint8_t led7Segment[8] = {16,17,18,19,20,21,22,23}; //abcdefgh
uint8_t led7Segment[8] = {17,21,16,20,19,23,18,22}; //bfaedhcg

void led7seg_serial595()    //200us
{
   int8_t i = 0;
   for(i = 23; i >= 0; i--)
   {
       if(hc595State[i] != 0)
       {
           HC595_DS_1;
       }
       else
       {
           HC595_DS_0;
       }
       HC595_SHCP_0;
       HC595_SHCP_1;
   }
   HC595_STCP_0;
   HC595_STCP_1;
}
void led7seg_setLedCom(uint8_t ledComIdx)
{
    hc595State[led7ComBitIdx[LED_7COM_IDX_1]] = true;
    hc595State[led7ComBitIdx[LED_7COM_IDX_2]] = true;
    hc595State[led7ComBitIdx[LED_7COM_IDX_3]] = true;
    hc595State[led7ComBitIdx[LED_7COM_IDX_4]] = true;
    hc595State[led7ComBitIdx[ledComIdx]] = false;  //on
}
void led7seg_decodeSegment(uint8_t code)
{
//    uint8_t i = 0;
//    for(i = 8; i > 0; i--)
//    {
//        hc595State[(8 -i)+16] = ((code & ((uint8_t)1<<(8-i))) == 0) ? false : true;
//    }
//    hc595State[i+0] = ((code & (0x01)) == 0) ? false : true;
//          hc595State[i+1] = (code & (0x02) == 0) ? false : true;
//          hc595State[i+2] = (code & (0x04) == 0) ? false : true;
//          hc595State[i+3] = (code & (0x08) == 0) ? false : true;
//          hc595State[i+4] = (code & (0x10) == 0) ? false : true;
//          hc595State[i+5] = (code & (0x20) == 0) ? false : true;
//          hc595State[i+6] = (code & (0x40) == 0) ? false : true;
//          hc595State[i+7] = (code & (0x80) == 0) ? false : true;

//            hc595State[18] = ((code & (0x01)) == 0) ? false : true;  //b
//            hc595State[16] = ((code & (0x02))>>1 == 0) ? false : true;   //f
//            hc595State[22] = ((code & (0x04))>>2 == 0) ? false : true;   //a
//            hc595State[20] = ((code & (0x08))>>3 == 0) ? false : true;   //e
//            hc595State[19] = ((code & (0x10))>>4 == 0) ? false : true;   //d
//            hc595State[17] = ((code & (0x20))>>5 == 0) ? false : true;   //h
//            hc595State[23] = ((code & (0x40))>>6 == 0) ? false : true;   //c
//            hc595State[21] = ((code & (0x80))>>7 == 0) ? false : true;   //g

           hc595State[23] = ((code & (0x01)) == 0) ? false : true;  //g
           hc595State[17] = ((code & (0x02))>>1 == 0) ? false : true;   //b
           hc595State[21] = ((code & (0x04))>>2 == 0) ? false : true;   //e
           hc595State[19] = ((code & (0x08))>>3 == 0) ? false : true;   //d
           hc595State[18] = ((code & (0x10))>>4 == 0) ? false : true;   //h
           hc595State[22] = ((code & (0x20))>>5 == 0) ? false : true;   //c
           hc595State[16] = ((code & (0x40))>>6 == 0) ? false : true;   //f
           hc595State[20] = ((code & (0x80))>>7 == 0) ? false : true;   //a
}

void led7segScan()  //1ms
{
    static uint8_t indexLed7seg = LED_7COM_IDX_1;
    indexLed7seg++;
    if(indexLed7seg == LED_7COM_IDX_MAX) indexLed7seg = LED_7COM_IDX_1;
    led7seg_setLedCom(indexLed7seg);
    led7seg_decodeSegment(s_codeLed7displays[indexLed7seg]);

}
void led_setLed(uint8_t ledIdx, bool isOn)
{
    hc595State[ledSingleIdx[ledIdx]] = !isOn;
}

//time on:second, timeoff minute
void led7seg_displayTimeOnOffSetting(uint8_t timeOn, uint8_t timeOff)
{
    if(timeOn > 99) return;
    if(timeOff > 99) return;

    s_codeLed7displays[LED_7COM_IDX_3] = CODE_7SEG[timeOn/10];
    s_codeLed7displays[LED_7COM_IDX_4] = CODE_7SEG[timeOn%10];   //luon on led dp

    s_codeLed7displays[LED_7COM_IDX_1] = CODE_7SEG[timeOff/10];
    s_codeLed7displays[LED_7COM_IDX_2] = CODE_7SEG[timeOff%10] & 0x7F;
}
// setting %Triac
void led7seg_displayTimeTriac(uint8_t timeTriac)
{

    s_codeLed7displays[LED_7COM_IDX_1] = 0xAF & 0x7F;
    s_codeLed7displays[LED_7COM_IDX_2] = CODE_7SEG[timeTriac/100] ;
    s_codeLed7displays[LED_7COM_IDX_3] = CODE_7SEG[(timeTriac/10)%10] ;
    s_codeLed7displays[LED_7COM_IDX_4] = CODE_7SEG[timeTriac % 10] ;
}
// Setting Time braking
void led7seg_displayTimeBrakingMotor(uint16_t timeBraking)
{
    s_codeLed7displays[LED_7COM_IDX_1] = 0x8F & 0x7F;
    s_codeLed7displays[LED_7COM_IDX_2] = CODE_7SEG[timeBraking/100] ;
    s_codeLed7displays[LED_7COM_IDX_3] = CODE_7SEG[(timeBraking/10)%10] ;
    s_codeLed7displays[LED_7COM_IDX_4] = CODE_7SEG[timeBraking % 10] ;
}
// enable/disable brakemotor
void led7seg_displaybrakeMotor(bool is_brake)
{
    if(!is_brake){
        s_codeLed7displays[LED_7COM_IDX_1] = 0x83 & 0x7F ;
        s_codeLed7displays[LED_7COM_IDX_2] = 0xc0 ;
        s_codeLed7displays[LED_7COM_IDX_3] = 0x8E ;
        s_codeLed7displays[LED_7COM_IDX_4] = 0x8E ;
    }
    else{
        s_codeLed7displays[LED_7COM_IDX_1] = 0x83 & 0x7F ;
        s_codeLed7displays[LED_7COM_IDX_3] = 0xc0 ;
        s_codeLed7displays[LED_7COM_IDX_4] = 0xAB ;
        s_codeLed7displays[LED_7COM_IDX_2] = 0xFF ;
    }
}
//time on:second, xem xet hien thi theo cach mm:ss neu timeOn > 59s
void led7seg_displayTimeOnRunning(uint32_t timeOnSecond)
{
    if(timeOnSecond > 99) return;

    s_codeLed7displays[LED_7COM_IDX_1] = CODE_7SEG[CODE_OFF];
    s_codeLed7displays[LED_7COM_IDX_2] = CODE_7SEG[CODE_OFF] & 0x7F;   //luon on led dp

    s_codeLed7displays[LED_7COM_IDX_3] = CODE_7SEG[timeOnSecond/10];
    s_codeLed7displays[LED_7COM_IDX_4] = CODE_7SEG[timeOnSecond%10];
}


//time on:second
void led7seg_displayTimeOffRunning(uint32_t timeOffSecond)
{
    if(timeOffSecond < 60)
    {
       s_codeLed7displays[LED_7COM_IDX_1] = CODE_7SEG[CODE_OFF];
       s_codeLed7displays[LED_7COM_IDX_2] = CODE_7SEG[CODE_OFF] & 0x7F;   //luon on led dp

       s_codeLed7displays[LED_7COM_IDX_3] = CODE_7SEG[timeOffSecond/10];
       s_codeLed7displays[LED_7COM_IDX_4] = CODE_7SEG[timeOffSecond%10];
    }
    else
    {
        uint8_t minute = timeOffSecond/60;
        uint8_t second = timeOffSecond%60;
        s_codeLed7displays[LED_7COM_IDX_1] = CODE_7SEG[minute/10];
        s_codeLed7displays[LED_7COM_IDX_2] = CODE_7SEG[minute%10] & 0x7F;   //luon on led dp

        s_codeLed7displays[LED_7COM_IDX_3] = CODE_7SEG[second/10];
        s_codeLed7displays[LED_7COM_IDX_4] = CODE_7SEG[second%10];
    }

}

bool isOneTimeDisplay = false;

uint8_t state_disp = 0;
uint32_t time_disp = 0;
uint8_t idx;
extern volatile uint32_t g_sysTime;
void led7seg_displayTest()
{
    if(isOneTimeDisplay == false)
    {
        switch(state_disp)
        {
            case 0:
                s_codeLed7displays[LED_7COM_IDX_1] = 0x87;  //'t'
                s_codeLed7displays[LED_7COM_IDX_2] = 0x86;  //'E
                s_codeLed7displays[LED_7COM_IDX_3] = CODE_7SEG[5]; //'S'
                s_codeLed7displays[LED_7COM_IDX_4] = 0x87;   //'t'
                state_disp = 1;
                time_disp = g_sysTime;
                break;
            case 1:
                if(((uint32_t)(g_sysTime - time_disp)) > 800)
                {
                    time_disp = g_sysTime;
//                    memset(s_codeLed7displays, 0xFF, 4);
                    idx = 8;
                    state_disp = 2;
                }
                break;
            case 2:
                if(((uint32_t)(g_sysTime - time_disp)) > 400)
                {
                    time_disp = g_sysTime;
//                    memset(s_codeLed7displays, ~(1<<(8 - idx)), 4);
                    led_setLed(LED_RED, idx%2);
                    led_setLed(LED_BLUE, !(idx%2));
                    idx--;
                    if(idx == 0)
                    {
                        state_disp = 3;
                        idx = 4;
                    }
                }
                break;
            case 3:
                if(((uint32_t)(g_sysTime - time_disp)) > 400)
                {
                    time_disp = g_sysTime;
                    led_setLed(LED_RED, idx%2);
                    led_setLed(LED_BLUE, !(idx%2));
//                    memset(s_codeLed7displays,0xFF, 4);
                    s_codeLed7displays[4 - idx] = 0x00;
                    idx--;
                    if(idx == 0)
                    {
                        state_disp = 4;
                    }
                }
                break;
            case 4:
                if(((uint32_t)(g_sysTime - time_disp)) > 400)
                {
                    s_codeLed7displays[LED_7COM_IDX_1] = 0x87;  //'t'
                    s_codeLed7displays[LED_7COM_IDX_2] = 0x86;  //'E
                    s_codeLed7displays[LED_7COM_IDX_3] = CODE_7SEG[5]; //'S'
                    s_codeLed7displays[LED_7COM_IDX_4] = 0x87;   //'t'
                    state_disp = 0;
                    isOneTimeDisplay = true;
                }
                break;
        }

    }
}
