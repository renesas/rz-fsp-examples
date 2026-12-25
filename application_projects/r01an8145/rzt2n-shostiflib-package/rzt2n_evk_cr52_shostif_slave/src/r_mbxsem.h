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
 * File Name    : r_mbxsem.h
 * Version      : 1.0
 * Description  : MBXSEM driver header file
 *********************************************************************************************************************/
/**********************************************************************************************************************
 * History : DD.MM.YYYY Version  Description
 *         : 24.10.2023 1.00     First Release
 *********************************************************************************************************************/

/**********************************************************************************************************************
 Includes   <System Includes> , "Project Includes"
 *********************************************************************************************************************/

/**********************************************************************************************************************
 Macro definitions
 *********************************************************************************************************************/
#ifndef R_MBXSEM_H
#define R_MBXSEM_H

/**********************************************************************************************************************
 External global variables
 *********************************************************************************************************************/

/**********************************************************************************************************************
 Exported global functions
 *********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: R_MBXSEM_Setdrv
 * Description  : This function set MBXSEM driver.
 * Arguments    : none
 * Return Value : none
 **********************************************************************************************************************/
void R_MBXSEM_Setdrv (void);

/***********************************************************************************************************************
 * Function Name: R_MBXSEM_Open
 * Description  : This function Enable MBXSEM
 * Arguments    : none
 * Return Value : none
 **********************************************************************************************************************/
void R_MBXSEM_Open (void);

/***********************************************************************************************************************
 * Function Name: R_MBXSEM_Close
 * Description  : This function Disable MBXSEM
 * Arguments    : none
 * Return Value : none
 **********************************************************************************************************************/
void R_MBXSEM_Close (void);

/***********************************************************************************************************************
 * Function Name: R_MBXSEM_Isr
 * Description  : This function MBXSEM interrupt handler
 * Arguments    : none
 * Return Value : none
 **********************************************************************************************************************/
void R_MBXSEM_Isr(void);

/**********************************************************************************************************************
 * Function Name: R_MBXSEM_Check
 * Description  : This function checks for interrupt occurrence.
 * Arguments    : void
 * Return Value : bool
 *                  true Interrupt occurred
 *********************************************************************************************************************/
bool R_MBXSEM_Check(void);

/**********************************************************************************************************************
 * Function Name: R_MBXSEM_GetFlag
 * Description  : This function get for interrupt flag.
 * Arguments    : void
 * Return Value : bool
 *                  true Interrupt occurred
 *********************************************************************************************************************/
bool R_MBXSEM_GetFlag(void);

#endif /* R_MBXSEM_H */
