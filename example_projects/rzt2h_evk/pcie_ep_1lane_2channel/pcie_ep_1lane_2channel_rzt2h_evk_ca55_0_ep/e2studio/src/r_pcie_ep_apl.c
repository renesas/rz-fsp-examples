/***********************************************************************************************************************
 * File Name    : r_pcie_ep_apl.c
 * Description  : PCIe Gen2 End Point example application functions.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

/******************************************************************************
 * Includes
 ******************************************************************************/
#include "hal_data.h"
#include "sio_char.h"
#include <stdio.h>
#include "common_utils.h"

/******************************************************************************
 * Exported global functions
 ******************************************************************************/
FSP_CPP_HEADER
void R_BSP_WarmStart(bsp_warm_start_event_t event)
BSP_PLACE_IN_SECTION(".warm_start");
FSP_CPP_FOOTER
void handle_error (fsp_err_t err);
void user_uart_callback (uart_callback_args_t * p_args);
void PCIe_ep_function_test (void);
void pcie_memory_display_menu (void);
void pcie_memory_display (uint64_t aw_dest, uint64_t aw_mask);

/******************************************************************************
 * Global variables
 ******************************************************************************/
/* Main Status. */
typedef enum
{
    PCIE_MAIN_INIT = 0,
    PCIE_MAIN_MEMORY_DISPLAY_MODE,
    PCIE_MAIN_MEMORY_DISPLAY_FIN,
    PCIE_MAIN_CLOSE
} pcie_main_status_t;

uint8_t  g_out_of_band_received[TRANSFER_LENGTH];
uint32_t g_out_of_band_index = 0;
volatile uint32_t g_transfer_complete = 0;
volatile uint32_t g_receive_complete  = 0;
char g_buff[16];
static pcie_main_status_t s_main_status   = PCIE_MAIN_INIT;
#ifdef PCIE_EP_CH0_F0_CONFIG_REG_INIT_LIST_NUM
pci_configuration_register_init_t const
g_pci_ep0_configuration_register_init_list[PCIE_EP_CH0_F0_CONFIG_REG_INIT_LIST_NUM];
#else
pci_configuration_register_init_t const
g_pci_ep0_configuration_register_init_list[PCIE_EP_CH1_F0_CONFIG_REG_INIT_LIST_NUM];
#endif

/******************************************************************************
 * Program                                                                    
 ******************************************************************************/
/***************************************************************************//**
* @brief  PCIe example application (EP device)
*
* Initialize it as an EP device and configure AXI Windows.
*
*******************************************************************************/
void PCIe_ep_function_test(void)
{
    int pcie_main_close_flag = 0;

    /**** Open the transfer instance with initial configuration. */
    fsp_err_t err = R_SCI_UART_Open(&g_uart0_ctrl, &g_uart0_cfg);
    handle_error(err);

    __enable_irq();

    fsp_pack_version_t version = {RESET_VALUE};

    /* Get the FSP version */
    R_FSP_VersionGet(&version);

    /* Example project information printed on the console */
    APP_PRINT(BANNER_INFO, EP_VERSION,
            version.version_id_b.major, version.version_id_b.minor, version.version_id_b.patch);

    /* Print the EP information on the Tera Term */
    APP_PRINT("\r\nExample Project Overview\r\n");
    APP_PRINT("This example demonstrates PCIe Gen2 End Point communication.\r\n");

    /**** pcie test start */
    printf ("---- PCIe OPERATION TEST START ~ EP Devise Side ~ ----\n");

    /**** pcie ep init ch */
    printf("   PCIe %dch Initialization End Point Mode\n", g_pci_ep0_cfg.channel);
    R_PCIE_EP_Open(&g_pci_ep0_ctrl, &g_pci_ep0_cfg);

    /**** display axi window */
    s_main_status = PCIE_MAIN_MEMORY_DISPLAY_MODE;
    pcie_memory_display_menu();

    while (1)
    {
        switch (s_main_status)
        {
            case PCIE_MAIN_MEMORY_DISPLAY_MODE :
                gets (g_buff);
                printf ("\n input = %s \n", g_buff);
                if ('1' == g_buff[0])
                {
                    s_main_status = PCIE_MAIN_MEMORY_DISPLAY_FIN;
                    pcie_memory_display(
                            ((pcie_ep_extended_cfg_t*)g_pci_ep0_cfg.p_extend)->
                            axi_window_settings[0].destination_address,
                            ((pcie_ep_extended_cfg_t*)g_pci_ep0_cfg.p_extend)->
                            axi_window_settings[0].mask_address);
                }
                else
                {
                    s_main_status = PCIE_MAIN_CLOSE;
                }
                break;
            case PCIE_MAIN_MEMORY_DISPLAY_FIN :
                s_main_status = PCIE_MAIN_CLOSE;
                break;
            case PCIE_MAIN_CLOSE :
            default:
                pcie_main_close_flag = 1;
                break;
        }
        if (1 == pcie_main_close_flag)
        {
            pcie_main_close_flag = 0;
            printf("-------------- PCIe OPERATION TEST END ---------------\n");
            break;
        }
    }
    while (1)
    {
        ;
    }
}
/**********************************************************************************************************************
 End of function PCIe_ep_function_test
 *********************************************************************************************************************/


/******************************************************************************************
 * Function Name: pcie_memory_display_menu
 * Description  : Display menu.
 * Arguments    : none
 * Return Value : none
 *****************************************************************************************/
void pcie_memory_display_menu(void)
{
    printf("   * Display AXI Window of EP Device\n");
    printf("   [1] = Scan start.\n");
    printf("   [2] = The end of the program.\n");
    printf("   Select No.> \n");
}
/**********************************************************************************************************************
 End of function pcie_memory_display_menu
 *********************************************************************************************************************/


/******************************************************************************************
 * Function Name: pcie_memory_display
 * Description  : Display AXI Window of EP Device.
 * Arguments    : none
 * Return Value : none
 *****************************************************************************************/
void pcie_memory_display(uint64_t aw_dest, uint64_t aw_mask)
{
    volatile uint32_t data;

    /* Convert the AXI window destination address to an integer address. */
    uintptr_t address = (uintptr_t) aw_dest;

    /* Calculate the end address of the AXI window using the address mask. */
    uintptr_t end_address = (uintptr_t) (aw_dest + aw_mask);

    printf("   AXI window memory\n");
    printf("   ---------------------------------------------------\n");
    printf("   | Address     0        4        8        C        |\n");

    while (address < end_address)
    {
        /* Print the current memory address. */
        printf("   | %p ", (void*)address);

        for (int i = 0; i < 4; ++i)
        {
            /* Read a 32-bit value from the current memory address. */
            data = *(volatile uint32_t*)address;

            /* Print the read data in hexadecimal format. */
            printf(" %08x", (unsigned int)data);
            address += 4U;
        }

        printf(" |\n");
    }

    printf("   ---------------------------------------------------\n");
}
/**********************************************************************************************************************
 End of function pcie_memory_display
 *********************************************************************************************************************/


/***********************************************************************************************************************
 * Function Name: sci_uart_callback
 * Description  : It receives a callback for the sci_uart instruction and processes it according to the events in the
 *              : received callback.
 * Arguments    : uart_callback_args_t *p_args ; I : Pointer to argument information.
 * Return Value : none
 **********************************************************************************************************************/
void user_uart_callback(uart_callback_args_t * p_args)
{
    /* Handle the UART event */
    switch (p_args->event)
    {
        /* Received a character */
        case UART_EVENT_RX_CHAR:
        {
            /* Only put the next character in the receive buffer if there is space for it */
            if ((sizeof(g_out_of_band_received)) > g_out_of_band_index)
            {
                /* Write either the next one or two bytes depending on the receive data size */
                if ((UART_DATA_BITS_7 == g_uart0_cfg.data_bits) || (UART_DATA_BITS_8 == g_uart0_cfg.data_bits))
                {
                    /* This example is configured for 7-bit or 8-bit data, so the received data fits in one byte. */
                    g_out_of_band_received[g_out_of_band_index++] = (uint8_t) p_args->data;
                }
                else
                {
                    if (((sizeof(g_out_of_band_received)) - g_out_of_band_index) >= sizeof(uint16_t))
                    {
                        /* Store 9-bit receive data only when two bytes remain in the receive buffer. */
                        uint16_t received_data = (uint16_t) p_args->data;
                        memcpy(&g_out_of_band_received[g_out_of_band_index], &received_data, sizeof(received_data));
                        g_out_of_band_index += (sizeof(received_data));
                    }
                }
            }
            break;
        }

        /* Receive complete */
        case UART_EVENT_RX_COMPLETE:
        {
            g_receive_complete = 1;
            break;
        }

        /* Transmit complete */
        case UART_EVENT_TX_COMPLETE:
        {
            g_transfer_complete = 1;
            break;
        }
        default:
        {
            break;
        }
    }
}
/**********************************************************************************************************************
 End of function user_uart_callback
 *********************************************************************************************************************/


/**********************************************************************************************************************
 * Function Name: handle_error
 * Description  : Handle an FSP driver error.
 * Argument     : err - FSP error code.
 * Return Value : None.
 *********************************************************************************************************************/
void handle_error(fsp_err_t err)
{
    FSP_PARAMETER_NOT_USED(err);
}
/**********************************************************************************************************************
 End of function handle_error
 *********************************************************************************************************************/
