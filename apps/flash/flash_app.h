/*
 * flash_app.h
 *
 *  Created on: Jul 27, 2018
 *      Author: Admin
 */

#ifndef APPS_FLASH_FLASH_APP_H_
#define APPS_FLASH_FLASH_APP_H_

/******************************************************************************
*
* Embedded software team.
* (c) Copyright 2018.
* ALL RIGHTS RESERVED.
*
***************************************************************************/
/**
 *
 * @file         flash_app.h
 *
 * @author    	quanvu
 *
 * @version   1.0
 *
 * @date
 *
 * @brief     Brief description of the file
 *
 * Detailed Description of the file. If not used, remove the separator above.
 *
 */


/******************************************************************************
* Includes
******************************************************************************/

#include "stdbool.h"
#include "stdint.h"
/******************************************************************************
* Constants
******************************************************************************/



/******************************************************************************
* Macros
******************************************************************************/
#define PRODUCT_ID_DATA_BLOCK 		0x1800//0xfb80  // leng 40
#define USER_CONFIG_BLOCK 		0x1828//0xfba8


#define MAX_LEN_FLASH       (1024) //1Kb
#define BYTE_SAVE_LEN      (2)
#define NUMBER_BYTE_VALID_MAX  (MAX_LEN_FLASH - BYTE_SAVE_LEN)
/******************************************************************************
* Types
******************************************************************************/
union data_len
{
	uint16_t len;
	uint8_t  len_byte[BYTE_SAVE_LEN];
};

/******************************************************************************
* Global variables
******************************************************************************/


/******************************************************************************
* Global functions
******************************************************************************/
void flash_app_init();
void flash_app_eraseBlock(uint32_t blockAdress);
bool flash_app_writeBlock(uint8_t * data, uint32_t blockAdress,uint16_t dataSize);
bool flash_app_readData(uint8_t* dataRead, uint32_t blockAdress,uint16_t dataSize);
void flash_app_factoryReset();

/******************************************************************************
* Inline functions
******************************************************************************/






#endif /* APPS_FLASH_FLASH_APP_H_ */
