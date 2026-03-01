/*
* Copyright (c) 2021 - 2025 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
* File Name        : Config_UARTA1_user.c
* Component Version: 1.10.1
* Device(s)        : R7F100GSNxFB
* Description      : This file implements device driver for Config_UARTA1.
***********************************************************************************************************************/
/***********************************************************************************************************************
Includes
***********************************************************************************************************************/
#include "r_cg_macrodriver.h"
#include "r_cg_userdefine.h"
#include "Config_UARTA1.h"
/* Start user code for include. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */

/***********************************************************************************************************************
Pragma directive
***********************************************************************************************************************/
#pragma interrupt r_Config_UARTA1_interrupt_send(vect=INTUT1)
#pragma interrupt r_Config_UARTA1_interrupt_receive(vect=INTUR1)
/* Start user code for pragma. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */

/***********************************************************************************************************************
Global variables and functions
***********************************************************************************************************************/
extern volatile uint16_t g_uarta1_rx_total_num;
extern volatile uint8_t * gp_uarta1_rx_address;
extern volatile uint16_t g_uarta1_rx_num;
extern volatile uint8_t * gp_uarta1_tx_address;
extern volatile uint16_t g_uarta1_tx_count;
/* Start user code for global. Do not edit comment generated here */
volatile uint8_t g_uarta1_tx_end;
/* End user code. Do not edit comment generated here */

/***********************************************************************************************************************
* Function Name: R_Config_UARTA1_Create_UserInit
* Description  : This function adds user code after initializing UARTA1.
* Arguments    : None
* Return Value : None
***********************************************************************************************************************/
void R_Config_UARTA1_Create_UserInit(void)
{
    /* Start user code for user init. Do not edit comment generated here */
    g_uarta1_tx_end = 0U;
    /* End user code. Do not edit comment generated here */
}

/***********************************************************************************************************************
* Function Name: r_Config_UARTA1_callback_sendend
* Description  : This function is a callback function when UARTA1 finishes transmission.
* Arguments    : None
* Return Value : None
***********************************************************************************************************************/
static void r_Config_UARTA1_callback_sendend(void)
{
    /* Start user code for r_Config_UARTA1_callback_sendend. Do not edit comment generated here */
    g_uarta1_tx_end = 1U;
    /* End user code. Do not edit comment generated here */
}

/***********************************************************************************************************************
* Function Name: r_Config_UARTA1_callback_receiveend
* Description  : This function is a callback function when UARTA1 finishes reception.
* Arguments    : None
* Return Value : None
***********************************************************************************************************************/
static void r_Config_UARTA1_callback_receiveend(void)
{
    /* Start user code for r_Config_UARTA1_callback_receiveend. Do not edit comment generated here */
    /* End user code. Do not edit comment generated here */
}

/***********************************************************************************************************************
* Function Name: r_Config_UARTA1_callback_error
* Description  : This function is a callback function when UARTA1 reception error occurs.
* Arguments    : err_type -
*                     error type value
* Return Value : None
***********************************************************************************************************************/
static void r_Config_UARTA1_callback_error(uint8_t err_type)
{
    /* Start user code for r_Config_UARTA1_callback_error. Do not edit comment generated here */
    /* End user code. Do not edit comment generated here */
}

/***********************************************************************************************************************
* Function Name: r_Config_UARTA1_interrupt_send
* Description  : This function is UARTA1 send interrupt service routine.
* Arguments    : None
* Return Value : None
***********************************************************************************************************************/
static void __near r_Config_UARTA1_interrupt_send(void)
{
    if (g_uarta1_tx_count > 0U)
    {
        TXBA1 = *gp_uarta1_tx_address;
        gp_uarta1_tx_address++;
        g_uarta1_tx_count--;
    }
    else if (0U != ISSMA1)
    {
        ISSMA1 = 0U;
    }
    else
    {
        r_Config_UARTA1_callback_sendend();
    }
}

/***********************************************************************************************************************
* Function Name: r_Config_UARTA1_interrupt_receive
* Description  : This function is UARTA1 receive interrupt service routine.
* Arguments    : None
* Return Value : None
***********************************************************************************************************************/
static void __near r_Config_UARTA1_interrupt_receive(void)
{
    uint16_t temp;
    uint8_t err_type;

    err_type = (ASISA1 & (_04_UARTA_PARITY_ERROR_DETECTED | _02_UARTA_FRAME_ERROR_DETECTED | 
               _01_UARTA_OVERRUN_ERROR_DETECTED));
    if (err_type != 0U)
    {
        *gp_uarta1_rx_address = RXBA1;
        ASCTA1 |= (_04_UARTA_PARITY_FLAG_CLEAR | _02_UARTA_FRAME_FLAG_CLEAR | _01_UARTA_OVERRUN_FLAG_CLEAR);
        r_Config_UARTA1_callback_error(err_type);
    }
    else
    {
        temp = g_uarta1_rx_total_num;

        if (temp > g_uarta1_rx_num)
        {
            *gp_uarta1_rx_address = RXBA1;
            gp_uarta1_rx_address++;
            g_uarta1_rx_num++;
        }

        temp = g_uarta1_rx_total_num;

        if (temp == g_uarta1_rx_num)
        {
            r_Config_UARTA1_callback_receiveend();
        }
    }
}

/* Start user code for adding. Do not edit comment generated here */
/* End user code. Do not edit comment generated here */
