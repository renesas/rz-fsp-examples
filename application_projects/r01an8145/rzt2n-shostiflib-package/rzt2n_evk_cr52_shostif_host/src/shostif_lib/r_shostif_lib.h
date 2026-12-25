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
 * File Name    : r_shost_interface.h
 * Version      : 1.0
 * Description  : shostif library header file
 *********************************************************************************************************************/
/**********************************************************************************************************************
 * History : DD.MM.YYYY Version  Description
 *         : 24.10.2023 1.00     First Release
 *********************************************************************************************************************/

/**********************************************************************************************************************
 Includes   <System Includes> , "Project Includes"
 *********************************************************************************************************************/
#include <stdint.h>             // for structure
#include "r_shostif_lib_cfg.h"  // for DPRAM status

/**********************************************************************************************************************
 Macro definitions
 *********************************************************************************************************************/
#ifndef R_SHOST_INTERFACE_H
#define R_SHOST_INTERFACE_H

/**********************************************************************************************************************
 Global Typedef definitions
 *********************************************************************************************************************/
typedef enum
{
    DPRAM_SUCCESS   = 0x00,
    DPRAM_WAIT_INIT,
    DPRAM_ADDR_ERR,
    DPRAM_LOCKED,
} dpram_error_t;

typedef enum
{
    DPRAM_STATUS_RESET  = (0x00),     // Set a value that can be read when there is no response with SPI
    DPRAM_STATUS_INIT   = (0x01),     // Peripheral initialization complete state
    DPRAM_STATUS_READY  = (0x02),     // DPRM initialization complete state
    DPRAM_STATUS_RUN    = (0x03)     // Application running
} dpram_status_t;

#ifdef DPRAM_HOST
typedef struct
{
    void (*open)(void);
    void (*write)(uint32_t * p_src, uint32_t * p_dst);
    void (*write_data)(uint32_t * p_src, uint32_t * p_dst, uint32_t cnt);
    void (*read)(uint32_t * p_src, uint32_t * p_dst);
    void (*read_data)(uint32_t * p_src, uint32_t * p_dst, uint32_t cnt);
    void (*close)(void);
} st_xspi_api_t;
typedef struct
{
    void (*open)(void);
    void (*close)(void);
} st_irq_api_t;
#else
typedef struct
{
    void (*open)(void);
    void (*close)(void);
} st_shostif_api_t;

typedef struct
{
    void (*open)(void);
    void (*close)(void);
} st_mbxsem_api_t;
#endif

typedef struct
{
    void (*dpram_open)(void);
    void (*dpram_read)(void);
    void (*dpram_write)(void);
    void (*dpram_trigger)(void);
} st_call_back_func_t;

/**********************************************************************************************************************
 External global variables
 *********************************************************************************************************************/
#ifdef DPRAM_HOST
extern volatile st_xspi_api_t       g_xspi_api;
extern volatile st_irq_api_t        g_irq_api;
#else
extern volatile st_shostif_api_t    g_shost_api;
extern volatile st_mbxsem_api_t     g_mbxsem_api;
#endif
extern volatile st_call_back_func_t g_call_back_func;

/**********************************************************************************************************************
 Exported global functions
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Function Name: R_DPRAM_Open
 * Description  : This function initializes DPRAM
 * Arguments    : void
 * Return Value : dpram_error_t
 *********************************************************************************************************************/
dpram_error_t R_DPRAM_Open (void);

/**********************************************************************************************************************
 * Function Name: R_DPRAM_Write
 * Description  : This function writes to DPRAM
 * Arguments    : uint32_t * p_src
 *                  Pointer to write source address
 *                uint32_t * p_dst
 *                  Pointer to write destination address
 *                uint32_t cnt
 *                  Number of writes
 * Return Value : dpram_error_t
 *********************************************************************************************************************/
dpram_error_t R_DPRAM_Write (uint32_t * p_src, uint32_t * p_dst, uint32_t cnt);

/**********************************************************************************************************************
 * Function Name: R_DPRAM_Read
 * Description  : This function reads from DPRAM
 * Arguments    : uint32_t * p_src
 *                  Pointer to read source address
 *                uint32_t * p_dst
 *                  Pointer to read destination address
 *                uint32_t cnt
 *                  Number of reads
 * Return Value : dpram_error_t
 *********************************************************************************************************************/
dpram_error_t R_DPRAM_Read (uint32_t * p_src, uint32_t * p_dst, uint32_t cnt);

/**********************************************************************************************************************
 * Function Name: R_DPRAM_SetTrigger
 * Description  : This function notifies DPRAM update.
 * Arguments    : void
 * Return Value : dpram_error_t
 *********************************************************************************************************************/
dpram_error_t R_DPRAM_SetTrigger (void);

/**********************************************************************************************************************
 * Function Name: R_DPRAM_ClearTrigger
 * Description  : This function clears DPRAM update notifications
 * Arguments    : void
 * Return Value : dpram_error_t
 *********************************************************************************************************************/
dpram_error_t R_DPRAM_ClearTrigger (void);

/**********************************************************************************************************************
 * Function Name: R_DPRAM_Close
 * Description  : This function Close DPRAM
 * Arguments    : void
 * Return Value : dpram_error_t
 *********************************************************************************************************************/
dpram_error_t R_DPRAM_Close (void);

/**********************************************************************************************************************
 * Function Name: R_DPRAM_GetStatus
 * Description  : This function gets the status of DPRAM
 * Arguments    : dpram_status_t * p_status
 *                  Status storage pointer
 * Return Value : dpram_error_t
 *********************************************************************************************************************/
dpram_error_t R_DPRAM_GetStatus (dpram_status_t * p_status);

/**********************************************************************************************************************
 * Function Name: R_DPRAM_SetStatus
 * Description  : This function sets the status of DPRAM
 * Arguments    : dpram_status_t status
 *                  Set value for status
 * Return Value : dpram_error_t
 *********************************************************************************************************************/
dpram_error_t R_DPRAM_SetStatus (dpram_status_t status);

#endif /* R_SHOST_INTERFACE_H */
