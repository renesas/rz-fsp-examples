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
 * Description  : shostif library source code
 *********************************************************************************************************************/
/**********************************************************************************************************************
 * History : DD.MM.YYYY Version  Description
 *         : 24.10.2023 1.00     First Release
 *********************************************************************************************************************/

/**********************************************************************************************************************
 Includes   <System Includes> , "Project Includes"
 *********************************************************************************************************************/
#include <stdint.h>

#include "r_shostif_lib.h"
#include "r_shostif_lib_cfg.h"

/**********************************************************************************************************************
 Macro definitions
 *********************************************************************************************************************/

/* select semaphore register */
#define DPRAM_CFG_BIT_SEMAPHORE             (0x0)

/* Select mailbox interrupt register */
#define DPRAM_CFG_BIT_MBX_H2C_INT           (0x0)
#define DPRAM_CFG_BIT_MBX_C2H_INT           (0x0)

#ifdef DPRAM_HOST
#define SRAM_BASE                           (0x000000)
#define REGISTER_BASE                       (0x200000)
#define DIVIDE_VALUE                        (0x1)
#else
#if 1   // SystermRAM
#define SRAM_BASE                           (0x10000000)
#define SRAM_BOTTOM                         (0x101FFFFC)
#else   // SystermRAM mirror
#define SRAM_BASE                           (0x10000000)
#define SRAM_BOTTOM                         (0x101FFFFC)
#endif
#define REGISTER_BASE                       (0x80240000)
#define REGISTER_BOTTOM                     (0x80241FFC)
#define DIVIDE_VALUE                        (0x1)
#endif

#define DPRAM_ADDR_SEMAPHORE                (REGISTER_BASE +  0x00 + ((0x04 / DIVIDE_VALUE) * DPRAM_CFG_BIT_SEMAPHORE))
#define DPRAM_ADDR_MBXISETH2C               (REGISTER_BASE + (0x090 / DIVIDE_VALUE))
#define DPRAM_ADDR_MBXICLRH2C               (REGISTER_BASE + (0x094 / DIVIDE_VALUE))
#define DPRAM_ADDR_MBXISETC2H               (REGISTER_BASE + (0x110 / DIVIDE_VALUE))
#define DPRAM_ADDR_MBXICLRC2H               (REGISTER_BASE + (0x114 / DIVIDE_VALUE))

#define DPRAM_HOST_ADDR_TOP                 (0x000000)
#define DPRAM_HOST_ADDR_BOTTOM              (0x201FFC)
#define DPRAM_HOST_ADDR_SRAM_TOP            (0x000000)
#define DPRAM_HOST_ADDR_SRAM_BOTTOM         (0x1FFFFC)
#define DPRAM_HOST_ADDR_REGISTER_TOP        (0x200000)
#define DPRAM_HOST_ADDR_REGISTER_BOTTOM     (0x201FFC)

#ifdef DPRAM_HOST
#else
#define DPRAM_T2N_ADDR_STATUS_HOST          (SRAM_BASE + DPRAM_CFG_ADDR_STATUS_HOST)
#define DPRAM_T2N_ADDR_STATUS_SLAVE         (SRAM_BASE + DPRAM_CFG_ADDR_STATUS_SLAVE)
#define DPRAM_T2N_ADDR_DATA_CYCLIC_IO       (SRAM_BASE + DPRAM_CFG_ADDR_DATA_CYCLIC_IO)
#define DPRAM_T2N_ADDR_DATA_NON_CYCLIC_IO   (SRAM_BASE + DPRAM_CFG_ADDR_DATA_NON_CYCLIC_IO)
#endif

/**********************************************************************************************************************
 Local Typedef definitions
 *********************************************************************************************************************/
typedef enum
{
    E_LOCK = 0,
    E_UNLOCK
}sem_ctl_t;

typedef enum
{
    E_SEM_SUCCESS = 0,
    E_SEM_FAILURE,
}sem_ret_t;

/**********************************************************************************************************************
 Exported global variables
 *********************************************************************************************************************/
#ifdef DPRAM_HOST
volatile st_xspi_api_t          g_xspi_api;
volatile st_irq_api_t           g_irq_api;
#else
volatile st_shostif_api_t       g_shost_api;
volatile st_mbxsem_api_t        g_mbxsem_api;
#endif
volatile st_call_back_func_t    g_call_back_func;

/**********************************************************************************************************************
 Private (static) variables and functions
 *********************************************************************************************************************/
/** variables */
static  dpram_status_t s_dpram_status = DPRAM_STATUS_RESET;

/** functions */
static  sem_ret_t ctl_semaphore(sem_ctl_t ctl);
static  dpram_error_t addr_check(uint32_t addr, uint32_t cnt);

/**********************************************************************************************************************
 * Function Name: R_DPRAM_Open
 * Description  : This function initializes DPRAM
 * Arguments    : void
 * Return Value : dpram_error_t
 *********************************************************************************************************************/
dpram_error_t R_DPRAM_Open (void)
{
    dpram_error_t ret = DPRAM_WAIT_INIT;
    switch (s_dpram_status)
    {
        case DPRAM_STATUS_RESET:
        {
#ifdef DPRAM_HOST
            g_xspi_api.open();
            g_irq_api.open();
#else
            g_shost_api.open();
            g_mbxsem_api.open();
#endif
            s_dpram_status = DPRAM_STATUS_INIT;
            break;
        }
        case DPRAM_STATUS_INIT:
        {
            if (E_SEM_FAILURE == ctl_semaphore(E_LOCK))
            {
                ret = DPRAM_LOCKED;
            }
            else
            {
#ifdef DPRAM_HOST
                /** if the slave is Ready, set it as Ready */
                uint32_t status =  DPRAM_STATUS_RESET;
                uint32_t addr =  DPRAM_CFG_ADDR_STATUS_SLAVE;

                g_xspi_api.read(&addr, &status);
                if (DPRAM_STATUS_READY == status)
                {
                    uint32_t src =  DPRAM_STATUS_READY;
                    uint32_t dst =  DPRAM_CFG_ADDR_STATUS_HOST;

                    /** Update host status to READY */
                    g_xspi_api.write(&src, &dst);
                    s_dpram_status = DPRAM_STATUS_READY;
                }
#else
                /** set it to Ready when initialization is complete */
                *(uint32_t *)DPRAM_T2N_ADDR_STATUS_SLAVE = DPRAM_STATUS_READY;
                s_dpram_status = DPRAM_STATUS_READY;
#endif
            }
            ctl_semaphore(E_UNLOCK);
            break;
        }
        case DPRAM_STATUS_READY:
        {
            if (E_SEM_FAILURE == ctl_semaphore(E_LOCK))
            {
                ret = DPRAM_LOCKED;
            }
            else
            {
#ifdef DPRAM_HOST
                uint32_t status = DPRAM_STATUS_RUN;
                uint32_t dst    = DPRAM_CFG_ADDR_STATUS_HOST;
                /** In the case of HOST, RUN when it becomes REDY */
                g_xspi_api.write(&status, &dst);
                s_dpram_status = DPRAM_STATUS_RUN;
                ret = DPRAM_SUCCESS;
#else
                /** For slave, HOST is READY and RUN */
                uint32_t status =  DPRAM_STATUS_RESET;
                status = *(uint32_t *)DPRAM_T2N_ADDR_STATUS_HOST;
                if ((DPRAM_STATUS_READY == status) || (DPRAM_STATUS_RUN == status))
                {
                    *(uint32_t *)DPRAM_T2N_ADDR_STATUS_SLAVE = DPRAM_STATUS_RUN;
                    s_dpram_status = DPRAM_STATUS_RUN;
                    ret = DPRAM_SUCCESS;
                }
#endif
            }
            ctl_semaphore(E_UNLOCK);
            break;
        }
        default:
            break;
    }
    if (DPRAM_SUCCESS == ret)
    {
        /** user callback */
        g_call_back_func.dpram_open();
    }
    return ret;
}
/**********************************************************************************************************************
 * End of function R_DPRAM_Open
 *********************************************************************************************************************/
 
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
dpram_error_t R_DPRAM_Write (uint32_t * p_src, uint32_t * p_dst, uint32_t cnt)
{
    dpram_error_t ret = DPRAM_SUCCESS;
#ifdef DPRAM_HOST
#else
    uint32_t * p_addr = (uint32_t *) *p_dst;
#endif
    if (DPRAM_STATUS_RUN != s_dpram_status)
    {
        return (DPRAM_WAIT_INIT);
    }
    if (DPRAM_ADDR_ERR == addr_check(*p_dst, cnt))
    {
        return (DPRAM_ADDR_ERR);
    }
    if (E_SEM_FAILURE == ctl_semaphore(E_LOCK))
    {
        ret = DPRAM_LOCKED;
    }
    else
    {
#ifdef DPRAM_HOST
        g_xspi_api.write_data(p_src, p_dst, cnt);
#else
        for (uint32_t i=0; i< cnt; i++)
            *p_addr++ = *p_src++;
#endif
        ctl_semaphore(E_UNLOCK);
    }
    if (DPRAM_SUCCESS == ret)
    {
        /** user callback */
        g_call_back_func.dpram_write();
    }
    return ret;
}
/**********************************************************************************************************************
 * End of function R_DPRAM_Write
 *********************************************************************************************************************/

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
dpram_error_t R_DPRAM_Read (uint32_t * p_src, uint32_t * p_dst, uint32_t cnt)
{
    dpram_error_t ret = DPRAM_SUCCESS;

#ifdef DPRAM_HOST
#else
    uint32_t * p_addr = (uint32_t *) *p_src;
#endif
    if (DPRAM_STATUS_RUN != s_dpram_status)
    {
        return (DPRAM_WAIT_INIT);
    }
    if (DPRAM_ADDR_ERR == addr_check(*p_src, cnt))
    {
        return (DPRAM_ADDR_ERR);
    }
    if (E_SEM_FAILURE == ctl_semaphore(E_LOCK))
    {
        ret = DPRAM_LOCKED;
    }
    else
    {
#ifdef DPRAM_HOST
        g_xspi_api.read_data(p_src, p_dst, cnt);
#else
        for (uint32_t i=0; i< cnt; i++)
            *p_dst++ = *p_addr++;
#endif
        ctl_semaphore(E_UNLOCK);
    }
    if (DPRAM_SUCCESS == ret)
    {
        /** user callback */
        g_call_back_func.dpram_read();
    }
    return ret;
}
/**********************************************************************************************************************
 * End of function R_DPRAM_Read
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Function Name: R_DPRAM_SetTrigger
 * Description  : This function notifies DPRAM update.
 * Arguments    : void
 * Return Value : dpram_error_t
 *********************************************************************************************************************/
 dpram_error_t R_DPRAM_SetTrigger (void)
{
    dpram_error_t ret = DPRAM_SUCCESS;

    if (DPRAM_STATUS_RUN != s_dpram_status)
    {
        return (DPRAM_WAIT_INIT);
    }
    if (E_SEM_FAILURE == ctl_semaphore(E_LOCK))
    {
        ret = DPRAM_LOCKED;
    }
    else
    {
#ifdef DPRAM_HOST
        uint32_t src        = 1 << DPRAM_CFG_BIT_MBX_H2C_INT;
        uint32_t dst        = DPRAM_ADDR_MBXISETH2C;
        g_xspi_api.write(&src , &dst);
#else
        uint32_t src        = 1 << DPRAM_CFG_BIT_MBX_C2H_INT;
        uint32_t dst        = DPRAM_ADDR_MBXISETC2H;
        *(uint32_t *)dst    = src;
#endif
        ctl_semaphore(E_UNLOCK);
    }
    return ret;
}

/**********************************************************************************************************************
 * End of function R_DPRAM_SetTrigger
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Function Name: R_DPRAM_ClearTrigger
 * Description  : This function clears DPRAM update notifications
 * Arguments    : void
 * Return Value : dpram_error_t
 *********************************************************************************************************************/
dpram_error_t R_DPRAM_ClearTrigger (void)
{
    dpram_error_t ret = DPRAM_SUCCESS;
#if 0  // Execute regardless of status
    if (DPRAM_STATUS_RUN != s_dpram_status)
    {
        return (DPRAM_WAIT_INIT);
    }
#endif
    if (E_SEM_FAILURE == ctl_semaphore(E_LOCK))
    {
        ret = DPRAM_LOCKED;
    }
    else
    {
#ifdef DPRAM_HOST
        uint32_t src    = 1 << DPRAM_CFG_BIT_MBX_C2H_INT;
        uint32_t dst    = DPRAM_ADDR_MBXICLRC2H;
        g_xspi_api.write(&src , &dst);
#else
        uint32_t src    = 1 << DPRAM_CFG_BIT_MBX_H2C_INT;
        uint32_t dst    = DPRAM_ADDR_MBXICLRH2C;
        *(uint32_t *)dst = src;
#endif
        ctl_semaphore(E_UNLOCK);
    }
    if (DPRAM_SUCCESS == ret)
    {
        /** user callback */
        g_call_back_func.dpram_trigger();
    }
    return ret;
}
/**********************************************************************************************************************
 * End of function R_DPRAM_ClearTrigger
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Function Name: R_DPRAM_Close
 * Description  : This function Close DPRAM
 * Arguments    : void
 * Return Value : dpram_error_t
 *********************************************************************************************************************/
dpram_error_t R_DPRAM_Close (void)
{
    dpram_error_t ret = DPRAM_SUCCESS;

    /* Initialization of peripheral functions */
#ifdef DPRAM_HOST
    g_xspi_api.close();
    g_irq_api.close();
#else
    g_shost_api.close();
    g_mbxsem_api.close();
#endif

    s_dpram_status = DPRAM_STATUS_RESET;

    return ret;
}
/**********************************************************************************************************************
 * End of function R_DPRAM_Close
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Function Name: R_DPRAM_GetStatus
 * Description  : This function gets the status of DPRAM
 * Arguments    : dpram_status_t * p_status
 *                  Status storage pointer
 * Return Value : dpram_error_t
 *********************************************************************************************************************/
dpram_error_t R_DPRAM_GetStatus (dpram_status_t * p_status)
{
    *p_status = s_dpram_status;
    return (DPRAM_SUCCESS);
}
/**********************************************************************************************************************
 * End of function R_DPRAM_GetStatus
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Function Name: R_DPRAM_SetStatus
 * Description  : This function sets the status of DPRAM
 * Arguments    : dpram_status_t status
 *                  Set value for status
 * Return Value : dpram_error_t
 *********************************************************************************************************************/
dpram_error_t R_DPRAM_SetStatus (dpram_status_t status)
{
    s_dpram_status = status;
    return (DPRAM_SUCCESS);
}
/**********************************************************************************************************************
 * End of function R_DPRAM_SetStatus
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Function Name: ctl_semaphore
 * Description  : This function semaphore control
 * Arguments    : sem_ctl_t ctl
 *                  E_LOCK
 *                  E_UNLOCK
 * Return Value : sem_ret_t
 *                  E_SEM_FAILURE
 *                  E_SEM_SUCCESS
 *********************************************************************************************************************/
static sem_ret_t ctl_semaphore(sem_ctl_t ctl)
{
    sem_ret_t ret = E_SEM_SUCCESS;
#ifdef DPRAM_HOST
    uint32_t addr = DPRAM_ADDR_SEMAPHORE;
#else
#endif
    if (E_LOCK == ctl)
    {
        uint32_t semaphore = 0;
#ifdef DPRAM_HOST
        g_xspi_api.read(&addr, &semaphore);
#else
        semaphore = *(uint32_t *) DPRAM_ADDR_SEMAPHORE;
#endif
        (semaphore == 1) ? (ret = E_SEM_SUCCESS) : (ret = E_SEM_FAILURE);
    }
    else if (E_UNLOCK == ctl)
    {
        uint32_t semaphore = 1;
#ifdef DPRAM_HOST
        g_xspi_api.write(&semaphore,&addr);
#else
        *(uint32_t *) DPRAM_ADDR_SEMAPHORE = semaphore;
#endif
        ret = E_SEM_SUCCESS;
    }
    else
    {
        ret = E_SEM_FAILURE;
    }
    return (ret);
}
/**********************************************************************************************************************
 * End of function ctl_semaphore
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Function Name: addr_check
 * Description  : This function address check
 * Arguments    : uint32_t addr
 *                uint32_t cnt
 * Return Value : dpram_error_t
 *********************************************************************************************************************/
static dpram_error_t addr_check(uint32_t addr, uint32_t cnt)
{
    dpram_error_t ret = DPRAM_SUCCESS;
#ifdef DPRAM_HOST
    if (DPRAM_HOST_ADDR_BOTTOM < (addr + ((cnt * 8 - 1) * 4)))
#else
    uint32_t addr_top = addr;
    uint32_t addr_bottom = addr + ((cnt - 1) * 4);
    if(
        (SRAM_BASE > addr_top) ||
        ((SRAM_BOTTOM < addr_top) && (REGISTER_BASE > addr_top)) ||
        ((SRAM_BOTTOM < addr_bottom) && (REGISTER_BASE > addr_bottom)) ||
        (REGISTER_BOTTOM < addr_bottom) ||
        ((addr_top % 4) != 0)
        )
#endif
    {
        ret = DPRAM_ADDR_ERR;
    }
    return ret;
}
/**********************************************************************************************************************
 * End of function addr_check
 *********************************************************************************************************************/
