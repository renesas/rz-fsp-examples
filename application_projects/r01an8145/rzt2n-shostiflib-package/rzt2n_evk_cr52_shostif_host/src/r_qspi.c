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
 * File Name    : r_qspi.c
 * Version      : 1.0
 * Description  : QSPI driver source code
 *********************************************************************************************************************/
/**********************************************************************************************************************
 * History : DD.MM.YYYY Version  Description
 *         : 25.09.2023 1.00     First Release
 *********************************************************************************************************************/

/**********************************************************************************************************************
 Includes   <System Includes> , "Project Includes"
 *********************************************************************************************************************/
#include <stdint.h>
#include <string.h>
#include "bsp_api.h"

#include "r_qspi.h"
#include "r_shostif_lib.h"
#include "r_shostif_lib_cfg.h"

#include "hal_data.h"

/**********************************************************************************************************************
 Macro definitions
 *********************************************************************************************************************/
#define MEMORY_MAPPING_CS1_START_ADDRES (0x58000000)

/**********************************************************************************************************************
 Local Typedef definitions
 *********************************************************************************************************************/
typedef enum
{
    E_READ = 0,
	E_READ_DATA,
    E_WRITE,
    E_WRITE_DATA,
    E_READ_STATUS,
    E_WRITE_STATUS,
} local_qspi_rw_t;
typedef enum
{
    E_OK = 0,
    E_NG,
} local_qspi_t;

/**********************************************************************************************************************
 Exported global variables
 *********************************************************************************************************************/
extern transfer_info_t g_transfer0_info;
/**********************************************************************************************************************
 Private (static) variables and functions
 *********************************************************************************************************************/
static local_qspi_t r_qspi_rw (local_qspi_rw_t rw, uint32_t * p_src, uint32_t * p_dst);

/**********************************************************************************************************************
 Private (static) variables and functions
 *********************************************************************************************************************/
volatile uint32_t dummy;
volatile bool g_dma_transfer_complete = false;

/***********************************************************************************************************************
 * Function Name: R_QSPI_Setdrv
 * Description  : This function set QSPI driver.
 * Arguments    : none
 * Return Value : none
 **********************************************************************************************************************/
void R_QSPI_Setdrv (void)
{
    g_xspi_api.open        = R_QSPI_Open;
    g_xspi_api.close       = R_QSPI_Close;
    g_xspi_api.write       = R_QSPI_DPRAM_Write;
    g_xspi_api.write_data  = R_QSPI_DPRAM_Write_Data;
    g_xspi_api.read        = R_QSPI_DPRAM_Read;
    g_xspi_api.read_data   = R_QSPI_DPRAM_Read_Data;

}
/**********************************************************************************************************************
 * End of function R_QSPI_Setdrv
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Function Name: R_QSPI_Open
 * Description  : This function Enable QSPI
 * Arguments    : void
 * Return Value : void
 *********************************************************************************************************************/
void R_QSPI_Open (void)
{
    fsp_err_t err = FSP_SUCCESS;

    /* Open the QSPI instance */
    err = R_XSPI_QSPI_Open(&g_qspi0_ctrl, &g_qspi0_cfg);
    handle_error(err);
}
/**********************************************************************************************************************
 * End of function R_QSPI_Open
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Function Name: R_QSPI_DPRAM_Write
 * Description  : This function Write to DPRAM with QSPI
 * Arguments    : uint32_t * p_src
 *                  Pointer to write source address
 *                uint32_t * p_dst
 *                  Pointer to write destination address
 * Return Value : void
 *********************************************************************************************************************/
void R_QSPI_DPRAM_Write (uint32_t * p_src, uint32_t * p_dst)
{
    uint32_t addr = *p_dst;  // Increment numerically for 32bit addr
    uint32_t shost_status = 0;

    while(E_NG == r_qspi_rw(E_WRITE, p_src, (uint32_t *)addr));
    do
    {
        while(E_NG == r_qspi_rw(E_WRITE_STATUS,NULL,&shost_status));
    } while (0x80 != (uint8_t)shost_status);
}
/**********************************************************************************************************************
 * End of function R_QSPI_DPRAM_Write
 *********************************************************************************************************************/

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
void R_QSPI_DPRAM_Write_Data (uint32_t * p_src, uint32_t * p_dst, uint32_t cnt)
{
    uint32_t addr = *p_dst;  // Increment numerically for 32bit addr

    for (uint32_t i = 0; i < cnt; i++)
    {
        uint32_t shost_status = 0;

        while(E_NG == r_qspi_rw(E_WRITE_DATA, p_src, (uint32_t *)addr));
        do
        {
            while(E_NG == r_qspi_rw(E_WRITE_STATUS,NULL,&shost_status));
        } while (0x80 != (uint8_t)shost_status);

        p_src += 8;
        addr += 0x20;
    }
}
/**********************************************************************************************************************
 * End of function R_QSPI_DPRAM_Write_Data
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Function Name: R_QSPI_DPRAM_Read
 * Description  : This function reads from DPRAM with QSPI
 * Arguments    : uint32_t * p_src
 *                  Pointer to read source address
 *                uint32_t * p_dst
 *                  Pointer to read destination address
 * Return Value : void
 *********************************************************************************************************************/
void R_QSPI_DPRAM_Read (uint32_t * p_src, uint32_t * p_dst)
{
    uint32_t addr = *p_src;  // Increment numerically for 32bit addr
    uint32_t shost_status = 0;

    while(E_NG == r_qspi_rw(E_READ, (uint32_t *)addr, p_dst));
    do
    {
        while(E_NG == r_qspi_rw(E_WRITE_STATUS,NULL,&shost_status));
    } while (0x80 != (uint8_t)shost_status);
}
/**********************************************************************************************************************
 * End of function R_QSPI_DPRAM_Read
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Function Name: R_QSPI_DPRAM_Read_Dara
 * Description  : This function burst reads from DPRAM with QSPI
 * Arguments    : uint32_t * p_src
 *                  Pointer to read source address
 *                uint32_t * p_dst
 *                  Pointer to read destination address
 *                uint32_t cnt
 *                  Number of reads
 * Return Value : void
 *********************************************************************************************************************/
void R_QSPI_DPRAM_Read_Data (uint32_t * p_src, uint32_t * p_dst, uint32_t cnt)
{
    uint32_t addr = *p_src;  // Increment numerically for 32bit addr

    for (uint32_t i = 0; i < cnt; i++)
    {
        uint32_t shost_status = 0;

        while(E_NG == r_qspi_rw(E_READ_DATA, (uint32_t *)addr, p_dst));
        do
        {
            while(E_NG == r_qspi_rw(E_WRITE_STATUS,NULL,&shost_status));
        } while (0x80 != (uint8_t)shost_status);

        p_dst += 8;
        addr += 0x20;
    }
}
/**********************************************************************************************************************
 * End of function R_QSPI_DPRAM_Read_Data
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Function Name: R_QSPI_Close
 * Description  : This function Disable QSPI
 * Arguments    : void
 * Return Value : void
 *********************************************************************************************************************/
void R_QSPI_Close (void)
{
    fsp_err_t err = FSP_SUCCESS;

    /* Disable the QSPI instance */
    err = R_XSPI_QSPI_Close(&g_qspi0_ctrl);
    handle_error(err);
}
/**********************************************************************************************************************
 * End of function R_QSPI_Close
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Function Name: r_qspi_rw
 * Description  : This function uses QSPI to read from or write to DPRAM.
 * Arguments    : void
 * Return Value : void
 *********************************************************************************************************************/
static local_qspi_t r_qspi_rw (local_qspi_rw_t rw, uint32_t * p_src, uint32_t * p_dst)
{
    fsp_err_t err = FSP_SUCCESS;

    /** Check if no manual command is requested */
    if (R_XSPI1->CDCTL0_b.TRREQ == 1)
    {
        /** Cannot be executed because it is being sent. */
        return (E_NG);
    }

    if (E_READ == rw)
    {
        spi_flash_direct_transfer_t qspi_direct_transfer_read =
        {
            .command        = 0x60U,    // Read Data instruction with 8 wait cycles
            .address        = (uint32_t) p_src,
            .data           = 0x0U,
            .command_length = 0x1U,
            .address_length = 0x3U,
            .data_length    = 0x4U,
            .dummy_cycles   = 0x8U      // latency cycle = 8
        };
        err = R_XSPI_QSPI_DirectTransfer(&g_qspi0_ctrl, &qspi_direct_transfer_read, SPI_FLASH_DIRECT_TRANSFER_DIR_READ);
        handle_error(err);
    }
    else if (E_READ_DATA == rw)
    {

        R_XSPI1->CSa[1].CMCFG0_b.ADDSIZE     = 0x2U;
        R_XSPI1->CSa[1].CMCFG1_b.RDCMD       = 0x6200U;    // 32byte Read Data instruction with 8 wait cycles
        R_XSPI1->CSa[1].CMCFG1_b.RDLATE      = 0x08U;    // latency cycle = 8
        R_XSPI1->BMCTL0_b.CS1ACC             = 0x3U;

        /* Set Transfer settings by using reconfigure API. */
        transfer_info_t transfer_info_0 = g_transfer0_info;
        transfer_info_0.p_src  = (void *)(MEMORY_MAPPING_CS1_START_ADDRES + (uint32_t) p_src);
        transfer_info_0.p_dest = (void *)(&p_dst[0]);
        transfer_info_0.mode = TRANSFER_MODE_BLOCK;
        transfer_info_0.length = 32;
        err = R_DMAC_Reconfigure(&g_transfer0_ctrl, &transfer_info_0);
        handle_error(err);

        R_DMAC0->GRP[0].CH[0].CHCFG_b.SDS = 0x05;
        R_DMAC0->GRP[0].CH[0].CHCFG_b.DDS = 0x02;

        /* SoftwareStart for DMAC trigger. */
        err = R_DMAC_SoftwareStart(&g_transfer0_ctrl, TRANSFER_START_MODE_REPEAT);
        handle_error(err);

        while (!g_dma_transfer_complete)
        {
           /* Wait for transfer complete interrupt */
        }

        g_dma_transfer_complete = false;

    }
    else if (E_WRITE == rw)
    {
        spi_flash_direct_transfer_t qspi_direct_transfer_write =
        {
            .command        = 0x80U,    // Write operation
            .address        = (uint32_t) p_dst,
            .data           = *p_src,
            .command_length = 0x1U,
            .address_length = 0x3U,
            .data_length    = 0x4U,
            .dummy_cycles   = 0x00U
        };
        err = R_XSPI_QSPI_DirectTransfer(&g_qspi0_ctrl, &qspi_direct_transfer_write, SPI_FLASH_DIRECT_TRANSFER_DIR_WRITE);
        handle_error(err);
    }
    else if (E_WRITE_DATA == rw)
    {
       R_XSPI1->CSa[1].CMCFG0_b.ADDSIZE     = 0x2U;
       R_XSPI1->CSa[1].CMCFG2_b.WRCMD       = 0x8200U;    // 32byte Write operation
       R_XSPI1->CSa[1].CMCFG2_b.WRLATE      = 0x0U;     // latency cycle = 0
       R_XSPI1->BMCFG_b.MWRSIZE             = 0x07U;
       R_XSPI1->BMCTL0_b.CS1ACC             = 0x3U;

       /* Set Transfer settings by using reconfigure API. */
       transfer_info_t transfer_info_1 = g_transfer0_info;
       transfer_info_1.p_src  = (void *)(&p_src[0]);
       transfer_info_1.p_dest = (void *)(MEMORY_MAPPING_CS1_START_ADDRES + (uint32_t) p_dst);
       transfer_info_1.mode = TRANSFER_MODE_BLOCK;
       transfer_info_1.length = 32;
       err = R_DMAC_Reconfigure(&g_transfer0_ctrl, &transfer_info_1);
       handle_error(err);

       R_DMAC0->GRP[0].CH[0].CHCFG_b.SDS = 0x02U;
       R_DMAC0->GRP[0].CH[0].CHCFG_b.DDS = 0x02U;

       /* SoftwareStart for DMAC trigger. */
       err = R_DMAC_SoftwareStart(&g_transfer0_ctrl, TRANSFER_START_MODE_REPEAT);
       handle_error(err);

       while (!g_dma_transfer_complete)
       {
          /* Wait for transfer complete interrupt */
       }

       g_dma_transfer_complete = false;

    }
    else if (E_READ_STATUS == rw)
    {
        spi_flash_direct_transfer_t qspi_direct_transfer_read_status;
        qspi_direct_transfer_read_status.command        = 0x40U;
        qspi_direct_transfer_read_status.command_length = 0x1U;
        qspi_direct_transfer_read_status.address_length = 0x0U;
        qspi_direct_transfer_read_status.data_length = 0x1U;
        qspi_direct_transfer_read_status.dummy_cycles = 0x00U;

        err = R_XSPI_QSPI_DirectTransfer(&g_qspi0_ctrl, &qspi_direct_transfer_read_status, SPI_FLASH_DIRECT_TRANSFER_DIR_READ);
        handle_error(err);
    }
    else if (E_WRITE_STATUS == rw)
    {
        spi_flash_direct_transfer_t qspi_direct_transfer_write_status;
        qspi_direct_transfer_write_status.command        = 0xC0U,
        qspi_direct_transfer_write_status.command_length = 0x1U,
        qspi_direct_transfer_write_status.address_length = 0x0U,
        qspi_direct_transfer_write_status.data_length = 0x1U,
        qspi_direct_transfer_write_status.dummy_cycles = 0x00U,

        err = R_XSPI_QSPI_DirectTransfer(&g_qspi0_ctrl, &qspi_direct_transfer_write_status, SPI_FLASH_DIRECT_TRANSFER_DIR_READ);
        handle_error(err);
    }

    /** Check read data when requesting read command */
    if ((E_READ == rw) || (E_WRITE_STATUS == rw) || (E_READ_STATUS == rw))
    {
        *p_dst = R_XSPI1->BUF[0].CDD0;
    }
    return (E_OK);
}
/**********************************************************************************************************************
 * End of function r_qspi_rw
**********************************************************************************************************************/

/**********************************************************************************************************************
 * Function Name: user_dmac_callback
 * Description  : This function is called at dma transfer complete interrupt.
 * Arguments    : void
 * Return Value : void
 *********************************************************************************************************************/
void user_dmac_callback (transfer_callback_args_t * p_args)
{
    if(p_args->event == TRANSFER_EVENT_TRANSFER_END)
    {
        g_dma_transfer_complete = true;
    }
}
/**********************************************************************************************************************
 * End of function user_dmac_callback
**********************************************************************************************************************/
