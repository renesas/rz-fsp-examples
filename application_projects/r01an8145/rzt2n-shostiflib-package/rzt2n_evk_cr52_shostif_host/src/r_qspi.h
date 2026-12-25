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
 * File Name    : r_qspi.h
 * Version      : 1.0
 * Description  : QSPI driver header file
 *********************************************************************************************************************/
/**********************************************************************************************************************
 * History : DD.MM.YYYY Version  Description
 *         : 25.09.2023 1.00     First Release
 *********************************************************************************************************************/

/**********************************************************************************************************************
 Includes   <System Includes> , "Project Includes"
 *********************************************************************************************************************/
#include <stdint.h>

/**********************************************************************************************************************
 Macro definitions
 *********************************************************************************************************************/
#ifndef R_QSPI_H
#define R_QSPI_H

/**********************************************************************************************************************
 External global variables
 *********************************************************************************************************************/
extern void handle_error (fsp_err_t err);
/**********************************************************************************************************************
 Exported global functions
 *********************************************************************************************************************/

/***********************************************************************************************************************
 * Function Name: R_QSPI_Setdrv
 * Description  : This function set QSPI driver.
 * Arguments    : none
 * Return Value : none
 **********************************************************************************************************************/
void R_QSPI_Setdrv (void);

/**********************************************************************************************************************
 * Function Name: R_QSPI_Open
 * Description  : This function Enable QSPI
 * Arguments    : void
 * Return Value : void
 *********************************************************************************************************************/
void R_QSPI_Open (void);

/**********************************************************************************************************************
 * Function Name: R_QSPI_DPRAM_Write
 * Description  : This function Write to DPRAM with QSPI
 * Arguments    : uint32_t * p_src
 *                  Pointer to write source address
 *                uint32_t * p_dst
 *                  Pointer to write destination address
 * Return Value : void
 *********************************************************************************************************************/
void R_QSPI_DPRAM_Write (uint32_t * p_src, uint32_t * p_dst);

/**********************************************************************************************************************
 * Function Name: R_QSPI_DPRAM_Write_Data
 * Description  : This function burst Write to DPRAM with QSPI
 * Arguments    : uint32_t * p_src
 *                  Pointer to write source address
 *                uint32_t * p_dst
 *                  Pointer to write destination address
 *                uint32_t cnt
 *                  Number of writes
 * Return Value : void
 *********************************************************************************************************************/
void R_QSPI_DPRAM_Write_Data (uint32_t * p_src, uint32_t * p_dst, uint32_t cnt);

/**********************************************************************************************************************
 * Function Name: R_QSPI_DPRAM_Read
 * Description  : This function reads from DPRAM with QSPI
 * Arguments    : uint32_t * p_src
 *                  Pointer to read source address
 *                uint32_t * p_dst
 *                  Pointer to read destination address
 * Return Value : void
 *********************************************************************************************************************/
void R_QSPI_DPRAM_Read (uint32_t * p_src, uint32_t * p_dst);

/**********************************************************************************************************************
 * Function Name: R_QSPI_DPRAM_Read_Data
 * Description  : This function burst reads from DPRAM with QSPI
 * Arguments    : uint32_t * p_src
 *                  Pointer to read source address
 *                uint32_t * p_dst
 *                  Pointer to read destination address
 *                uint32_t cnt
 *                  Number of reads
 * Return Value : void
 *********************************************************************************************************************/
void R_QSPI_DPRAM_Read_Data (uint32_t * p_src, uint32_t * p_dst, uint32_t cnt);

/**********************************************************************************************************************
 * Function Name: R_QSPI_Close
 * Description  : This function Disable QSPI
 * Arguments    : void
 * Return Value : void
 *********************************************************************************************************************/
void R_QSPI_Close (void);

/**********************************************************************************************************************
 * Function Name: user_dmac_callback
 * Description  : This function is called at dma transfer complete interrupt.
 * Arguments    : void
 * Return Value : void
 *********************************************************************************************************************/
void user_dmac_callback (transfer_callback_args_t * p_args);

#endif /* R_QSPI_H */
