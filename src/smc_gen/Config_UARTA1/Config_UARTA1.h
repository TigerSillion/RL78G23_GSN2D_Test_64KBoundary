/*
* Copyright (c) 2021 - 2025 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
* File Name        : Config_UARTA1.h
* Component Version: 1.10.1
* Device(s)        : R7F100GSNxFB
* Description      : This file implements device driver for Config_UARTA1.
***********************************************************************************************************************/

/***********************************************************************************************************************
Includes
***********************************************************************************************************************/
#include "r_cg_uarta.h"

#ifndef CFG_Config_UARTA1_H
#define CFG_Config_UARTA1_H

/***********************************************************************************************************************
Macro definitions (Register bit)
***********************************************************************************************************************/

/***********************************************************************************************************************
Macro definitions
***********************************************************************************************************************/
#define _68_UARTA_OUTPUT_BAUDRATE             (0x68U)
#define UARTA1_WAIT_1_CLOCK_CYCLE             (1U)    /* wait for 1 cycle as default,
                                                         please change the waiting time value according to the system */

/***********************************************************************************************************************
Typedef definitions
***********************************************************************************************************************/

/***********************************************************************************************************************
Global functions
***********************************************************************************************************************/
void R_Config_UARTA1_Create(void);
void R_Config_UARTA1_Start(void);
void R_Config_UARTA1_Stop(void);
MD_STATUS R_Config_UARTA1_Send(uint8_t * const tx_buf, uint16_t tx_num);
MD_STATUS R_Config_UARTA1_Receive(uint8_t * const rx_buf, uint16_t rx_num);
void R_Config_UARTA1_Loopback_Enable(void);
void R_Config_UARTA1_Loopback_Disable(void);
void R_Config_UARTA1_Create_UserInit(void);
/* Start user code for function. Do not edit comment generated here */
extern volatile uint8_t g_uarta1_tx_end;
/* End user code. Do not edit comment generated here */
#endif
