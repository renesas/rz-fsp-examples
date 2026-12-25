/**********************************************************************************************************************
 * DISCLAIMER
 * This software is supplied by Renesas Electronics Corporation and is only intended for use with Renesas products. No
 * other uses are authorized. This software is owned by Renesas Electronics Corporation and is protected under all
 * applicable laws, including copyright laws.
 * THIS SOFTWARE IS PROVIDED "AS IS" AND RENESAS MAKES NO WARRANTIES REGARDING
 * THIS SOFTWARE, WHETHER EXPRESS, IMPLIED OR STATUTORY, INCLUDING BUT NOT LIMITED TO WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT. ALL SUCH WARRANTIES ARE EXPRESSLY DISCLAIMED. TO THE MAXIMUM
 * EXTENT PERMITTED NOT PROHIBITED BY LAW, NEITHER RENESAS ELECTRONICS CORPORATION NOR ANY OF ITS AFFILIATED COMPANIES
 * SHALL BE LIABLE FOR ANY DIRECT, INDIRECT, SPECIAL, INCIDENTAL OR CONSEQUENTIAL DAMAGES FOR ANY REASON RELATED TO
 * THIS SOFTWARE, EVEN IF RENESAS OR ITS AFFILIATES HAVE BEEN ADVISED OF THE POSSIBILITY OF SUCH DAMAGES.
 * Renesas reserves the right, without notice, to make changes to this software and to discontinue the availability of
 * this software. By using this software, you agree to the additional terms and conditions found by accessing the
 * following link:
 * http://www.renesas.com/disclaimer
 *
 * Copyright (C) 2019 Renesas Electronics Corporation. All rights reserved.
 *********************************************************************************************************************/
/**********************************************************************************************************************
 * File Name    : r_shostif.c
 * Version      : 1.0
 * Description  : shostif driver source code
 *********************************************************************************************************************/
/**********************************************************************************************************************
 * History : DD.MM.YYYY Version  Description
 *         : 24.10.2023 1.00     First Release
 *********************************************************************************************************************/

/**********************************************************************************************************************
 Includes   <System Includes> , "Project Includes"
 *********************************************************************************************************************/
#include <stdint.h>
#include "common_data.h"
#include "bsp_api.h"
#include "r_shostif.h"

#include "r_shostif_lib.h"
#include "r_shostif_lib_cfg.h"

/**********************************************************************************************************************
 Macro definitions
 *********************************************************************************************************************/
#define MRCTLI (0x81280260)

/**********************************************************************************************************************
 Local Typedef definitions
 *********************************************************************************************************************/

/**********************************************************************************************************************
 Exported global variables
 *********************************************************************************************************************/

/**********************************************************************************************************************
 Private (static) variables and functions
 *********************************************************************************************************************/
volatile uint32_t dummy;

/**********************************************************************************************************************
 Private (static) variables and functions
 *********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: R_SHOST_Setdrv
 * Description  : This function set SHOSTIF driver.
 * Arguments    : none
 * Return Value : none
 **********************************************************************************************************************/
void R_SHOST_Setdrv (void)
{
    g_shost_api.open   = R_SHOST_Open;
    g_shost_api.close  = R_SHOST_Close;
}
/**********************************************************************************************************************
 * End of function R_SHOST_Setdrv
 *********************************************************************************************************************/
 
/**********************************************************************************************************************
 * Function Name: R_SHOST_Open
 * Description  : This function Enable SHOSTIF
 * Arguments    : void
 * Return Value : void
 *********************************************************************************************************************/
void R_SHOST_Open (void)
{
    /* Unprotecting registers */
    R_BSP_RegisterProtectDisable(BSP_REG_PROTECT_LPC_RESET);
    R_BSP_RegisterProtectDisable(BSP_REG_PROTECT_SYSTEM);

    /* Unsuspend the module */
    R_BSP_MODULE_START(FSP_IP_SHOSTIF, 0);
    R_BSP_MODULE_START(FSP_IP_PHOSTIF, 0);

    /* Reset Clear SHOST preset */
    {
        *(volatile unsigned long *)MRCTLI = 0x0000000E;
        *(volatile unsigned long *)MRCTLI = 0x00000000;
        dummy = *(volatile unsigned long *)MRCTLI;
        dummy = *(volatile unsigned long *)MRCTLI;
        dummy = *(volatile unsigned long *)MRCTLI;
    }

    /* Configure the SHOSTIF register settings */
    R_SHOSTIF->ENR_b.ENABLE = 0;
    R_SHOSTIF_CFG->SHCFG_b.SPIMODE = 0x2;
    R_SHOSTIF_CFG->SHCFG_b.BYTESWAP = 1;
    R_SHOSTIF_CFG->SHCFG_b.ADDRESSING = 1;
    R_SHOSTIF->CTRLR0_b.SCPH = 0;
    R_SHOSTIF->CTRLR0_b.SCPOL = 0;
    R_SHOSTIF->IMR_b.RXOIM = 1;
    R_SHOSTIF->IMR_b.RXFIM = 1;
    R_SHOSTIF->IMR_b.TXUIM = 1;
    R_SHOSTIF->IMR_b.TXEIM = 0;
    R_SHOSTIF->IMR_b.AHBEM = 1;
    R_SHOSTIF->IMR_b.SPIMEM = 1;
    R_SHOSTIF->RXFBTR = 0x3F;
    R_SHOSTIF->ENR_b.ENABLE = 1;

    /* Apply register protection */
    R_BSP_RegisterProtectEnable(BSP_REG_PROTECT_LPC_RESET);
    R_BSP_RegisterProtectEnable(BSP_REG_PROTECT_SYSTEM);
}
/**********************************************************************************************************************
 * End of function R_SHOST_Open
 *********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: R_SHOST_Close
 * Description  : This function Disable SHOSTIF
 * Arguments    : none
 * Return Value : none
 **********************************************************************************************************************/
void R_SHOST_Close (void)
{
    R_BSP_RegisterProtectDisable(BSP_REG_PROTECT_LPC_RESET);
    R_BSP_RegisterProtectDisable(BSP_REG_PROTECT_SYSTEM);

    /* Unsuspend the module */
    R_BSP_MODULE_START(FSP_IP_SHOSTIF, 0);
    R_BSP_MODULE_START(FSP_IP_PHOSTIF, 0);    
}
/**********************************************************************************************************************
 * End of function R_SHOST_Close
 *********************************************************************************************************************/
