#include <msp430.h> 
#include <userGpio.h>
#include "driverlib.h"
#include "timeCheck.h"
#include "timer.h"
#include "button.h"
#include "control.h"
#include "productId.h"
#include "timerData.h"
#include "buzzer.h"
#include "userUart.h"
#include <led7seg.h>
/**
 * main.c
 */

#define MCLK_FREQ                                                    (16000000)
#define FLLREF_FREQ                                                     (32768)
#define FLL_RATIO                                     (MCLK_FREQ / FLLREF_FREQ)
uint32_t cntMain = 0;
extern volatile uint32_t g_sysTime;
extern volatile uint8_t g_run1msFlag;
extern volatile uint8_t g_run200usFlag;
volatile bool g_beforemain = true;
extern bool isSettingMode;

void BSP_configureMCU(void)
{
    PM5CTL0 &= ~LOCKLPM5;
    CSCTL1 &= ~(DCORSEL_7);
    CSCTL1 |= DCORSEL_5;
    CSCTL2 = FLLD_0 + 487;
    CSCTL3 |= SELREF__REFOCLK;
    CSCTL4 = SELMS__DCOCLKDIV | SELA__REFOCLK;

//    uint8_t ui8LFOsc = CS_XT1CLK_SELECT;
//
//    //
//    // Clear port lock
//    //
//    PM5CTL0 &= ~LOCKLPM5;
//
//    // Configure FRAM wait state (set to 1 to support 16MHz MCLK)
//    MAP_FRAMCtl_configureWaitStateControl(FRAMCTL_ACCESS_TIME_CYCLES_1);
//    //
//    // Initialize Clock Signals
//    //
//    MAP_CS_initClockSignal(CS_FLLREF, ui8LFOsc, CS_CLOCK_DIVIDER_1);
//    MAP_CS_initClockSignal(CS_ACLK, ui8LFOsc, CS_CLOCK_DIVIDER_1);
//    MAP_CS_initClockSignal(CS_MCLK, CS_DCOCLKDIV_SELECT, CS_CLOCK_DIVIDER_1);
//    MAP_CS_initClockSignal(CS_SMCLK, CS_DCOCLKDIV_SELECT, CS_CLOCK_DIVIDER_1);
//
//    //
//    // Tune the DCO parameters
//    //
//    MAP_CS_initFLL((MCLK_FREQ/1000), FLL_RATIO);
//    MAP_CS_clearAllOscFlagsWithTimeout(1000);
//    mclk_source = CS_getMCLK();
//    smclk_source = CS_getSMCLK();
}
void run200usTask()
{

}

void run10msTask()
{
    userGpio_wtdFeed();
}

void run1msTask()
{
    static uint32_t  time10ms = 0;
    static uint32_t  time100ms = 0;
    static uint32_t  time1s = 0;
    btn_eventTask();
    control_controlMotor();
//    buzzer_taskOnTouch();
    if(elapsedTime(g_sysTime, time10ms) > 10)
    {
        time10ms = g_sysTime;
        run10msTask();
    }
    if(elapsedTime(g_sysTime, time100ms) > 100)
    {
        time100ms = g_sysTime;
        //btn_checkFast();
//        if(isSettingMode)
//        {
//            check_save_setting();
//        }
    }
}
int main(void)
{
	WDTCTL = WDTPW | WDTHOLD;	// stop watchdog timer
    BSP_configureMCU();
    userGpio_init();
    timerInit();
    __bis_SR_register(GIE);
    userGpio_wtdFeed();
    led7seg_serial595();
    timerData_init();
    productId_init();
    control_init();
    buzzer_init();
    userUart_init();
//    GPIO_setAsOutputPin(GPIO_PORT_P2, GPIO_PIN0);
    g_beforemain = false;
    while(1)
    {
        cntMain++;
        if(g_run200usFlag == 1)
        {
            run200usTask();
            g_run200usFlag= 0;
        }
        if(g_run1msFlag == 1)
        {
            userUart_process();
            run1msTask();
            g_run1msFlag= 0;
        }
    } // End background loop
}
