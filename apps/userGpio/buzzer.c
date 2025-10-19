/*
 * buzzer.c
 *
 *  Created on: Jun 25, 2021
 *      Author: TranQuangThai
 */
#include "buzzer.h"
#include "timer_a.h"
#include "driverlib.h"
#include "time.h"
#include "string.h"
#include "msp430fr2676.h"
#include "timeCheck.h"

//de neu stop time time thi OUTPUT pin van la gia tri truoc do (co the la 0 hoac 1),
//de tat di thi phai chuyen ve output mode roi set ve 0
//start lai thi chuyen lai ve mode pwm (reset_set)
#define BUZZER_ON   {TA1CCTL1 |= OUTMOD_7; Timer_A_startCounter(TIMER_A1_BASE, TIMER_A_UP_MODE);}
#define BUZZER_OFF  {Timer_A_stop(TIMER_A1_BASE);     TA1R = 0; TA1CCTL1 &= ~OUTMOD_7;/*set 3 bit = 0, do OUTMOD_7 = 111*/   TA1CCTL1 &= ~BIT2;}
extern volatile uint32_t g_sysTime;
bool buzzerIsOn = false;
void buzzer_turnOn(bool isOn)
{
    if(isOn)
    {
        BUZZER_ON;
    }
    else{
        BUZZER_OFF;
    }
    buzzerIsOn = isOn;
}
/*luu y timer msp430
 *
 * chia thanh 2 nhom timer groupA timer groupB
 * groupA vd fr2676 co cac timer ki hieu theo datasheet nhu TA0, TA1, TA2, TA3, fr2422 thi chi co TA0 TA1 (trong datasheet thi dat ten la Timer0_A3, Timer1_A3)
 * groupB vd fr2676 co cac timer ki hieu theo datasheet nhu TB0
 * voi moi timer TAx co cac thanh ghi CCRx de cau hinh period and duty, thuong CCR0 lam period, cac CCRx con lai duty cho cac mode
 * capture hay compare pwm... tuong ung CCRx. doi voi cu the pin nao thi xem trong
 * timer chapter va trong Input/Output diagram datasheet de cau hinh dung pin dung function hoac remap
 *
 * 1 so bo timer vi du TA0 TA1 tren 2422, TA0 trên 2676  CCR0 thi k noi chan nao, chi dung cho ngat period, va co the enable 2 ngat: CCIFG0 len 1 thi vao ngat TIMERx_A0, TA0IFG len 1 thi vao ngat TIMERx_A1
 *      cac CCRx thi co co ngat TIMERx_A1
 *
 * cac chan PWM hay Inpput captrue nhu: TAx.1 thuoc timer TAx va CCR1, TAx.2 thuoc timer TAx va CCR2 ...
 *
 * neu su dung mode timer continuous thi co the dung CCR0 nhu cac CCRx khac, luc nay period la 0xFFFF, va van su dung chan TAx.0 nhu binh thuong, tuy nhien period la fix
 *
 * ngat theo bang vector ngat trong file lnk_msp430fr2xx4xx.cmd
 * :
 *                            TIMERx_A0: ngat period, TIMERx_A1: event cac mode khac
 *                            TIMERx_B0: ngat period, TIMERx_B1: event cac mode khac
 *
 * */
void buzzer_setFrequency(uint16_t hz)
{
    if(hz <245) return;
    uint16_t freqValue = 16000000/hz - 1;
    TA1CCR0 = freqValue;
    TA1CCR1 = freqValue/2;//default duty 50%
}
void buzzer_init()
{

    P2DIR |=(BIT2);
//    P2SEL0 |= (BIT2);
//    P2SEL1 &= ~(BIT2);

//    TA1CCR0 = 16000-1;                         // PWM Period
//    TA1CCTL1 = OUTMOD_5;                      // CCR1 reset
//    TA1CCR1= 8000;
//    TA1CTL = TASSEL__SMCLK | MC__UP | TACLR;  // SMCLK, up mode, clear TAR
//    TA1CTL &= ~MC_3;
//    TA1IV |= (BIT2);
//    buzzer_setFrequency(1000);
//    delay(500);
//    buzzer_onSave();

//    GPIO_setAsPeripheralModuleFunctionOutputPin(     //see detail port pin function  in datasheet
//          GPIO_PORT_P2,
//          GPIO_PIN2,
//          GPIO_PRIMARY_MODULE_FUNCTION
//          );
//
//    //Generate PWM - Timer runs in Up-Down mode
//    Timer_A_outputPWMParam param = {0};
//    param.clockSource = TIMER_A_CLOCKSOURCE_SMCLK;
//    param.clockSourceDivider = TIMER_A_CLOCKSOURCE_DIVIDER_1;
//    param.timerPeriod = 16000;      //1kHz
//    param.compareRegister = TIMER_A_CAPTURECOMPARE_REGISTER_1;
//    param.compareOutputMode = TIMER_A_OUTPUTMODE_RESET_SET;
//    param.dutyCycle = 8000;
//    Timer_A_outputPWM(TIMER_A1_BASE, &param);
//    Timer_A_stop(TIMER_A1_BASE);
//    buzzer_setFrequency(1000);
//    delay(500);
//    buzzer_onSave();
}




char myMusicSave[] = "cdeee";
char durationSave[] = "11111";

char myMusicTouch[] =  "ec";
char durationTouch[] = "12";

char names[] =        { 'c', 'd', 'e', 'f', 'g', 'a', 'b', 'C' ,'D'};
int tones_primary[] = { 2093,2350,2637,2793,3136,3520,3951,4186,4682};

void buzzer_playNode(uint8_t node, uint8_t duration)
{
    uint8_t i;
    for(i = 0; i < 9; i++)
    {
        if(node == names[i])
        {
            buzzer_setFrequency(tones_primary[i]);
            buzzer_turnOn(true);
            delay(120*(duration - 0x30));
            break;
        }
    }
    buzzer_turnOn(false);
    delay(5);
}
void buzzer_test(bool isOnMelody)
{
    if(!isOnMelody)
    {
        uint8_t i;
        for(i = 0; i < strlen(myMusicSave); i++)
        {
            buzzer_playNode(myMusicSave[i], durationSave[i]);
        }
    }
    else
    {
        buzzer_playNode('a', '1');
        buzzer_playNode('b', '1');
        buzzer_playNode('C', '2');
    }
    buzzer_turnOn(false);
    buzzer_setFrequency(4000);
}

void buzzer_playMusic(char* music, char* durat)
{
    uint8_t i;
    for(i = 0; i < strlen(music); i++)
    {
        buzzer_playNode(music[i], durat[i]);
    }
}

bool isNeedOnPress = false;
bool isNeedOnRelease = false;
uint8_t stateOnBuzz = 0;
uint32_t timeOnCheck = 0;
void buzzer_taskOnTouch()
{
    if(isNeedOnPress)
    {
        switch(stateOnBuzz)
        {
        case 0:
            buzzer_setFrequency(2637);  //'e'
            buzzer_turnOn(true);
            timeOnCheck = g_sysTime;
            stateOnBuzz = 1;
        case 1:
            if(elapsedTime(g_sysTime, timeOnCheck) > 120)
            {
                buzzer_turnOn(false);
                stateOnBuzz = 2;
                timeOnCheck = g_sysTime;
                isNeedOnPress = false;
            }
            break;
        }
    }
    if(isNeedOnRelease)
    {
        switch(stateOnBuzz)
        {
            case 2:
                buzzer_setFrequency(2093);  //'c'
                buzzer_turnOn(true);
                timeOnCheck = g_sysTime;
                stateOnBuzz = 3;
                break;
            case 3:
                if(elapsedTime(g_sysTime, timeOnCheck) > 80)
                {
                    buzzer_turnOn(false);
                    stateOnBuzz = 0;
                    timeOnCheck = g_sysTime;
                    isNeedOnRelease = false;
                }
                break;
        }
    }

}
void buzzer_onTouch()
{
    stateOnBuzz = 0;
    isNeedOnPress = true;
    isNeedOnRelease = false;
//    buzzer_playMusic((char*)myMusicTouch, (char*)durationTouch);
}

void buzzer_onRelease()
{
//    stateOnBuzz = 2;
    isNeedOnRelease = true;
//    isNeedOnPress = false;
//    buzzer_playMusic((char*)myMusicTouch, (char*)durationTouch);
}


void buzzer_onSave()
{
    buzzer_playMusic((char*)myMusicSave, (char*)durationSave);
}
