/*
 * userUart.c
 *
 *  Created on: Jan 8, 2022
 *      Author: tranq
 */
#include "userUart.h"
#include "stdint.h"
#include "eusci_a_uart.h"
#include "string.h"
#include "stdlib.h"
#include "stdio.h"
#include "stdbool.h"
#include "timerData.h"
#include "buzzer.h"
#include <userGpio.h>
#include <led7seg.h>
#include "control.h"
#include "timer.h"
#define MAX_NUM_BUF 50
#define DE_485_TX_MODE (hc595State[1]=true)
#define DE_485_RX_MODE (hc595State[1]=false)
volatile static uint8_t rx_char;
uint8_t buffer_rx[MAX_NUM_BUF];
static uint16_t buffer_index = 0;
volatile uint16_t cntTimeRev = 10;

extern uint8_t timeOnSetting; //second
extern uint8_t timeOffSetting; //minute
extern uint8_t timeOnSetCurrent;
extern uint8_t timeOffSetCurrent;
extern uint32_t timeRunningOn;
extern uint32_t timeRunningOff;
extern bool is_brake;
extern uint8_t flag_Exit_Setting;
extern volatile uint8_t buzzer_enabled;
extern uint8_t timeTriac;
extern bool hc595State[24];
extern uint8_t stateControl;
extern bool isSettingMode;
extern bool isModeTest;
extern bool isOneTimeDisplay;
void userUart_transmitData(uint8_t* data, uint16_t len)
{
    uint16_t i= 0;
    DE_485_TX_MODE;
    led7seg_serial595();
    for(i = 0; i< len; i++)
    {
        EUSCI_A_UART_transmitData(EUSCI_A0_BASE, data[i]);

//        while(!EUSCI_A_UART_getInterruptStatus(EUSCI_A0_BASE, EUSCI_A_UART_TRANSMIT_INTERRUPT_FLAG); //trong ham transmit da check roi
    }
    __delay_cycles(160000);
    DE_485_RX_MODE;
    led7seg_serial595();

}

void userUart_init(void)
{
    SYSCFG3 |= 0x01;

    P2SEL0 |= BIT0;
    P2SEL1 &= ~BIT0;
    P2SEL0 |= BIT1;
    P2SEL1 &= ~BIT1;

    UCA0CTLW0 |= UCSWRST;                     // Put eUSCI in reset
    UCA0CTLW0 |= UCSSEL__SMCLK;

    UCA0BR0 = 104;

    UCA0MCTLW = 0xD600 | 0x0020 | UCOS16;

    UCA0CTLW0 &= ~UCSWRST;                    // Initialize eUSCI
    UCA0IE |= UCRXIE;                         // Enable USCI_A0 RX interrupt


}
uint16_t CRC16(uint8_t *buf, uint16_t len )
{
    static const uint16_t table[2] = {0x0000, 0xA001};
    uint16_t crc = 0xFFFF;
    char bit = 0;
    unsigned int xor = 0;

    while(len--)
    {
        crc ^= (*buf++);

        for( bit = 0; bit < 8; bit++ )
        {
            xor = crc & 1;
            crc >>= 1;
            crc ^= table[xor];
        }
    }
    return crc;
} // End: CRC16
void receive_Changetime(uint16_t timeOn, uint16_t timeOff,uint8_t timeSetTriac,bool is_set_brake)
{
    isSettingMode = false;
    timeOnSetting = timeOn;
    timeOffSetting = timeOff;
    timeOnSetCurrent = timeOnSetting;
    timeOffSetCurrent = timeOffSetting;
    timeTriac=timeSetTriac;
    is_brake=is_set_brake;
    timerData_updateToFlash();
    userGpio_controlRelay_1(false);
    userGpio_controlRelay_2(false);
//    buzzer_onSave();
    buzzer_enabled=1;
    //run
    timeRunningOn = (uint32_t)timeOnSetting;
    timeRunningOff = (uint32_t)timeOffSetting*60;
    stateControl = STATE_CONTROL_TIME_OFF;
    timeRunningOff = 3;
    flag_Exit_Setting=0;
}

uint8_t buf[20];
void userUart_process()
{
    if(cntTimeRev)
    {
        cntTimeRev--;
        if(cntTimeRev == 0)
        {
            uint8_t i=0;
            uint16_t crc_check=0;
            uint16_t timeOn=0;
            uint16_t timeOff=0;
            uint8_t timeSetTriac=0;
            bool is_set_brake=false;
            bool dataValue_ok=true;
            uint16_t crc_send;
            uint8_t address_offset;
            uint8_t num_reg;

//            for(i=0;i<buffer_index;i++)
//            {
                if((buffer_index == 17) && (buffer_rx[i] == 0xAA) && (buffer_rx[i+1] == 0x10)) //master set time(4 register)
                {
                    address_offset = buffer_rx[i+3];
                    num_reg=buffer_rx[i+5];
                    crc_check = ((uint16_t)(buffer_rx[i+16]<<8) | buffer_rx[i+15]);
                    if((CRC16(&buffer_rx[i],15) == crc_check) && (address_offset == 0x01) && (num_reg == 0x04))
                    {
                        dataValue_ok=true;
                        if((buffer_rx[i+7] != 0) || (buffer_rx[i+9] != 0) || (buffer_rx[i+11] != 0) || (buffer_rx[i+13] != 0) ||(buffer_rx[i+8] > 0x63)
                                || (buffer_rx[i+10] > 0x63) || (buffer_rx[i+8] == 0) || (buffer_rx[i+10] == 0) || (buffer_rx[i+12] > 0x64) )
                        {
                            dataValue_ok=false;
                        }
                        if(dataValue_ok)
                        {
                            buf[0] = buffer_rx[i];
                            buf[1] = buffer_rx[i+1];
                            buf[2] = buffer_rx[i+2];
                            buf[3] = buffer_rx[i+3];
                            buf[4] = buffer_rx[i+4];
                            buf[5] = buffer_rx[i+5];
                            crc_send = CRC16(buf,6);
                            buf[6] = (uint8_t)(crc_send & 0x00FF);  //crc low
                            buf[7] = (uint8_t)(crc_send >> 8);      //crc high
                            userUart_transmitData(buf, 8);
                            timeOn = ((buffer_rx[i+8]));
                            timeOff = ((buffer_rx[i+10]));
                            timeSetTriac=((buffer_rx[i+12]));
                            is_set_brake=((buffer_rx[i+14]));
                            receive_Changetime(timeOn,timeOff,timeSetTriac,is_set_brake);
                        }
                        else
                        {
                            buf[0] = buffer_rx[i];
                            buf[1] = 0x90;
                            buf[2] = 0x03;
                            crc_send = CRC16(buf,3);
                            buf[3] = (uint8_t)(crc_send & 0x00FF);  //crc low
                            buf[4] = (uint8_t)(crc_send >> 8);      //crc high
                            userUart_transmitData(buf, 5);
                         }
                    }
                }
                else if((buffer_index == 11) && (buffer_rx[i] == 0xAA) && (buffer_rx[i+1] == 0x10)) //master set time(1 register)
                {
                    address_offset = buffer_rx[i+3];
                    num_reg=buffer_rx[i+5];
                    crc_check = ((uint16_t)(buffer_rx[i+10]<<8) | buffer_rx[i+9]);
                    if((CRC16(&buffer_rx[i],9) == crc_check) && (num_reg == 0x01) && (address_offset >= 0x01 && address_offset <= 0x04))
                    {
                        dataValue_ok=true;
                        if((buffer_rx[i+7] != 0) || ( (buffer_rx[i+8] > 0x63) && (address_offset!=4) && (address_offset !=3) )
                                || ((buffer_rx[i+8] == 0) && (address_offset!=4) && (address_offset !=3) ) || ( (buffer_rx[i+8] > 0x64) && (address_offset == 3) ) )
                        {
                            dataValue_ok=false;
                        }
                        if(dataValue_ok){
                            buf[0] = buffer_rx[i];
                            buf[1] = buffer_rx[i+1];
                            buf[2] = buffer_rx[i+2];
                            buf[3] = buffer_rx[i+3];
                            buf[4] = buffer_rx[i+4];
                            buf[5] = buffer_rx[i+5];
                            crc_send = CRC16(buf,6);
                            buf[6] = (uint8_t)(crc_send & 0x00FF);  //crc low
                            buf[7] = (uint8_t)(crc_send >> 8);      //crc high
                            userUart_transmitData(buf, 8);
                            switch (address_offset)
                            {
                                case 0x01: timeOn  = buffer_rx[i+8]; break;
                                case 0x02: timeOff = buffer_rx[i+8]; break;
                                case 0x03: timeSetTriac = buffer_rx[i+8]; break;
                                case 0x04:
                                    is_set_brake = buffer_rx[i+8]; break;
                            }
                            if (address_offset != 0x01) timeOn  = timeOnSetCurrent;   // set_Time_On
                            if (address_offset != 0x02) timeOff = timeOffSetCurrent;  // set_Time_off
                            if (address_offset != 0x03) timeSetTriac = timeTriac;     // set_duty_Triac
                            if (address_offset != 0x04)  // set enable braking
                                is_set_brake = is_brake;
                            receive_Changetime(timeOn, timeOff, timeSetTriac, is_set_brake);
                        }
                        else{
                            buf[0] = buffer_rx[i];
                            buf[1] = 0x90;
                            buf[2] = 0x03;
                            crc_send = CRC16(buf, 3);
                            buf[3] = (uint8_t)(crc_send & 0x00FF);
                            buf[4] = (uint8_t)(crc_send >> 8);
                            userUart_transmitData(buf, 5);
                        }
                    }
//                else if((buffer_index == 11) && (buffer_rx[i] == 0xAA) && (buffer_rx[i+1] == 0x10)) //master set time(1 register)(set timeon)
//                {
//                    address_offset = buffer_rx[i+3];
//                    num_reg=buffer_rx[i+5];
//                    crc_check = ((uint16_t)(buffer_rx[i+10]<<8) | buffer_rx[i+9]);
//
//                    if((CRC16(&buffer_rx[i],9) == crc_check) && (address_offset == 0x01) && (num_reg == 0x01))
//                    {
//                        dataValue_ok=true;
//                        if((buffer_rx[i+7] != 0) || (buffer_rx[i+8] > 0x63) || (buffer_rx[i+8] == 0))
//                        {
//                            dataValue_ok=false;
//                        }
//                        if(dataValue_ok)
//                        {
//                            buf[0] = buffer_rx[i];
//                            buf[1] = buffer_rx[i+1];
//                            buf[2] = buffer_rx[i+2];
//                            buf[3] = buffer_rx[i+3];
//                            buf[4] = buffer_rx[i+4];
//                            buf[5] = buffer_rx[i+5];
//                            crc_send = CRC16(buf,6);
//                            buf[6] = (uint8_t)(crc_send & 0x00FF);  //crc low
//                            buf[7] = (uint8_t)(crc_send >> 8);      //crc high
//                            userUart_transmitData(buf, 8);
//                            timeOn = ((buffer_rx[i+8]));
//                            timeOff = timeOffSetCurrent;
//                            timeSetTriac=timeTriac;
//                            is_set_brake=is_brake;
//                            receive_Changetime(timeOn,timeOff,timeSetTriac,is_set_brake);
//                        }
//                        else
//                        {
//                            buf[0] = buffer_rx[i];
//                            buf[1] = 0x90;
//                            buf[2] = 0x03;
//                            crc_send = CRC16(buf,3);
//                            buf[3] = (uint8_t)(crc_send & 0x00FF);  //crc low
//                            buf[4] = (uint8_t)(crc_send >> 8);      //crc high
//                            userUart_transmitData(buf, 5);
//                         }
//                    }
//
                    else if((CRC16(&buffer_rx[i],9) == crc_check) && (address_offset == 0x65) && (num_reg == 0x01))//master send go to mode test
                    {
                       buf[0] = buffer_rx[i];
                       buf[1] = buffer_rx[i+1];
                       buf[2] = buffer_rx[i+2];
                       buf[3] = buffer_rx[i+3];
                       buf[4] = buffer_rx[i+4];
                       buf[5] = buffer_rx[i+5];
                       crc_send = CRC16(buf,6);
                       buf[6] = (uint8_t)(crc_send & 0x00FF);  //crc low
                       buf[7] = (uint8_t)(crc_send >> 8);      //crc high
                       userUart_transmitData(buf, 8);
                       if(buffer_rx[i+8]==0x01 && buffer_rx[i+7]==0x00 && isModeTest == false)
                       {
                           isModeTest = true;
                           isOneTimeDisplay = false;
                           userGpio_controlRelay_1(false);
                           userGpio_controlRelay_2(false);
                           buzzer_onSave();
                       }
                    }
                }
                else if((buffer_index >= 8) && (buffer_rx[i] == 0xAA) && (buffer_rx[i+1] == 0x03)) //master get time
                {
                    address_offset = buffer_rx[i+3];
                    crc_check = ((uint16_t)(buffer_rx[i+7]<<8) | buffer_rx[i+6]);
                    if((CRC16(&buffer_rx[i],6) == crc_check) && (address_offset == 0x01))
                    {
                        buf[0] = buffer_rx[i];
                        buf[1] = buffer_rx[i+1];
                        buf[2] = 0x08;
                        buf[3] = 0x00;
                        buf[4] = timeOnSetting;
                        buf[5] = 0x00;
                        buf[6] = timeOffSetting;
                        buf[7]= 0x00;
                        buf[8] = timeTriac;
                        buf[9]= 0x00;
                        buf[10] = is_brake;
                        crc_send = CRC16(buf,11);
                        buf[11] = (uint8_t)(crc_send & 0x00FF); //crc low
                        buf[12] = (uint8_t)(crc_send >> 8);     //crc high
                        userUart_transmitData(buf, 13);
                    }
                }
//            }
            buffer_index=0;
        }
    }
}

#if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
#pragma vector=USCI_A0_VECTOR
__interrupt
#elif defined(__GNUC__)
__attribute__((interrupt(USCI_A0_VECTOR)))
#endif
void EUSCI_A0_ISR(void)
{
    switch(__even_in_range(UCA0IV,USCI_UART_UCTXCPTIFG))
    {
        case USCI_NONE: break;
        case USCI_UART_UCRXIFG:
            rx_char = EUSCI_A_UART_receiveData(EUSCI_A0_BASE);
            if(buffer_index < MAX_NUM_BUF)
            {
                buffer_rx[buffer_index++] = rx_char;
            }
            else{
                buffer_index = 0;
            }
            cntTimeRev = 10;
            break;
       case USCI_UART_UCTXIFG: break;
       case USCI_UART_UCSTTIFG: break;
       case USCI_UART_UCTXCPTIFG: break;
    }
}

