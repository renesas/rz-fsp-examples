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
 * File Name    : r_irq.c
 * Version      : 1.0
 * Description  : IRQ driver source code
 *********************************************************************************************************************/
/**********************************************************************************************************************
 * History : DD.MM.YYYY Version  Description
 *         : 25.09.2023 1.00     First Release
 *********************************************************************************************************************/

/**********************************************************************************************************************
 Includes   <System Includes> , "Project Includes"
 *********************************************************************************************************************/
#include <stdint.h>
#include <stdbool.h>
#include "r_irq.h"

#include "common_data.h"
#include "bsp_api.h"
#include "r_irq.h"
#include "hal_data.h"
#include "r_shostif_lib.h"
#include "r_shostif_lib_cfg.h"

/**********************************************************************************************************************
 Macro definitions
 *********************************************************************************************************************/

/**********************************************************************************************************************
 Local Typedef definitions
 *********************************************************************************************************************/

/**********************************************************************************************************************
 Exported global variables
 *********************************************************************************************************************/

/**********************************************************************************************************************
 Private (static) variables and functions
 *********************************************************************************************************************/
static bool s_mbx_irq = false;

/**********************************************************************************************************************
 Private (static) variables and functions
 *********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: R_IRQ_Setdrv
 * Description  : This function set IRQ driver.
 * Arguments    : none
 * Return Value : none
 **********************************************************************************************************************/
void R_IRQ_Setdrv (void)
{
    g_irq_api.open   = R_IRQ_Open;
    g_irq_api.close  = R_IRQ_Close;
}
/**********************************************************************************************************************
 * End of function R_IRQ_Setdrv
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Function Name: R_IRQ_Open
 * Description  : This function Enable IRQ
 * Arguments    : void
 * Return Value : void
 *********************************************************************************************************************/
void R_IRQ_Open (void)
{
    /** Set driver function */
    R_ICU_NS->NS_PORTNF_FLTSEL_b.FLT10 = 1;
    R_ICU_NS->NS_PORTNF_CLKSEL_b.CKSEL10 = 0x2;
    R_ICU_NS->NS_PORTNF_MD_b.MD10 = 0x1;

    R_BSP_IrqCfgEnable(VECTOR_NUMBER_IRQ10, 12, NULL);
}
/**********************************************************************************************************************
 * End of function R_IRQ_Open
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Function Name: R_IRQ_Close
 * Description  : This function Disable IRQ
 * Arguments    : void
 * Return Value : void
 *********************************************************************************************************************/
void R_IRQ_Close (void)
{
    R_BSP_IrqDisable(VECTOR_NUMBER_IRQ10);
}
/**********************************************************************************************************************
 * End of function R_IRQ_Close
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Function Name: R_IRQ_Isr
 * Description  : This function IRQ interrupt handler
 * Arguments    : void
 * Return Value : void
 *********************************************************************************************************************/
void R_IRQ_Isr(void)
{
    dpram_error_t ret = DPRAM_SUCCESS;
    do
    {
        ret = R_DPRAM_ClearTrigger();
    } while (DPRAM_LOCKED == ret);
    s_mbx_irq = true;
}
/**********************************************************************************************************************
 * End of function R_IRQ_Isr
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Function Name: R_IRQ_Check
 * Description  : This function checks for interrupt occurrence.
 * Arguments    : void
 * Return Value : bool
 *                  true Interrupt occurred
 *********************************************************************************************************************/
bool R_IRQ_Check(void)
{
    bool ret = false;

    if (true == s_mbx_irq)
    {
        s_mbx_irq = false;
        ret = true;
    }
    return (ret);
}
/**********************************************************************************************************************
 * End of function R_IRQ_Check
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Function Name: R_IRQ_GetFlag
 * Description  : This function get for interrupt flag.
 * Arguments    : void
 * Return Value : bool
 *                  true Interrupt occurred
 *********************************************************************************************************************/
bool R_IRQ_GetFlag(void)
{
    return (s_mbx_irq);
}
/**********************************************************************************************************************
 * End of function R_IRQ_Check
 *********************************************************************************************************************/
