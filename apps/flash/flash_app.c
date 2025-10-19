/******************************************************************************
*
* Embedded software team.
* (c) Copyright 2018.
* ALL RIGHTS RESERVED.
*
***************************************************************************//*!
*
* @file        flash_app.c
*
* @author    quanvu
*
* @version   1.0
*
* @date
*
* @brief
*
*******************************************************************************
*
* Detailed Description of the file. If not used, remove the separator above.
*
******************************************************************************/

#include "driverlib.h"                   // MSPWare Driver Library

#include "flash_app.h"
#include "productId.h"
#include "stdbool.h"
/******************************************************************************
* External objects
******************************************************************************/


/******************************************************************************
* Global variables
******************************************************************************/

/******************************************************************************
* Constants and macros
******************************************************************************/


/******************************************************************************
* Local types
******************************************************************************/

/******************************************************************************
* Local function prototypes
******************************************************************************/

/******************************************************************************
* Local variables
******************************************************************************/



/******************************************************************************
* Local functions
******************************************************************************/
/**
 * @brief One line documentation
 *
 * A more detailed documentation
 *
 * @param arg1 the first function argument
 * @param arg2 the second function argument
 *
 * @return descrition for the function return value
 */


/******************************************************************************
* Global functions
******************************************************************************/

void flash_app_eraseAll()
{

}
/**
 * @brief One line documentation
 *
 * A more detailed documentation
 *
 * @param arg1 the first function argument
 * @param arg2 the second function argument
 *
 * @return descrition for the function return value
 */
void flash_app_init()
{
    productId_init();
    //    filter_time_eraseBlock(DEFAULD_BLOCK);

}

void flash_app_factoryReset()
{


}
void flash_app_eraseBlock(uint32_t blockAdress)
{

}

bool flash_app_writeBlock(uint8_t * data, uint32_t blockAdress,uint16_t dataSize)
{
    FRAMCtl_write8(data,(uint8_t*)blockAdress,dataSize);
    return true;
}

bool flash_app_readData(uint8_t* dataRead, uint32_t blockAdress,uint16_t dataSize)
{
    uint16_t i;
    memcpy(dataRead,(uint8_t*)blockAdress,dataSize);
    for(i=0;i<dataSize;i++)
    {
        if(dataRead[i] != 0xff)
            return true;
    }
    return false;
}
/**
 * @brief One line documentation
 *
 * A more detailed documentation
 *
 * @param arg1 the first function argument
 * @param arg2 the second function argument
 *
 * @return descrition for the function return value
 */

