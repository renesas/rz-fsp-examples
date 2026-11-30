/***********************************************************************************************************************
 * File Name    : r_pcie_rc_apl.c
 * Description  : PCIe Gen2 Root Complex example application functions.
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
#include "r_pcie_rc_dmac.h"
#include <stdio.h>
#include "common_utils.h"

/******************************************************************************
 * Macro definitions
 ******************************************************************************/
#define PCIE_DMAC_CH                     (0)  /* 0 ~ 7 channels */

#define PCI_CONFIG_READ_WRITE_TEST       (1)  /* Test PCIe Functions 1 and 2 */
#define PCI_MEMORY_READ_WRITE_TEST       (1)  /* Test PCIe Functions 3 */
#define PCI_DMAC_READ_WRITE_TEST         (1)  /* Test PCIe Functions 4 */
#define PCI_MEMORY_READ_WRITE_SPEED_TEST (1)  /* Test PCIe Functions 5 */
#define PCI_DMAC_READ_WRITE_SPEED_TEST   (1)  /* Test PCIe Functions 6 */

#define PCI_DMAC_WRITE_ADDR              (0x10110000)
#define PCI_WRITE_BUF                    (0x1000)
#define PCIE_MIRROR_BASE_ADDR(x)         ((x) == 0 ? BSP_CFG_EL3_MMU_REGION35_VADDR : BSP_CFG_EL3_MMU_REGION36_VADDR)

/******************************************************************************
 * Exported global functions
 ******************************************************************************/
void handle_error (fsp_err_t err);
void user_uart_callback (uart_callback_args_t * p_args);
void PCIe_rc_function_test (void);
void pcie_config_read_test (void);
void pcie_config_write_test (void);
void pcie_memory_read_write_test (void);
void pcie_dmac_read_write_test (void);
void pcie_memory_read_write_speed_test (void);
void pcie_memory_write_speed_test (uint32_t write_buf);
void pcie_memory_read_speed_test (uint32_t read_buf);
void pcie_dmac_read_write_speed_test (void);
void pcie_dmac_write_speed_test ();
void pcie_dmac_read_speed_test ();

/******************************************************************************
 * Global variables
 ******************************************************************************/
#ifdef PCIE_RC_CH0_CONFIG_REG_INIT_LIST_NUM
    pci_configuration_register_init_t const
    g_pci_rc0_configuration_register_init_list[PCIE_RC_CH0_CONFIG_REG_INIT_LIST_NUM];
#else
    pci_configuration_register_init_t const
    g_pci_rc0_configuration_register_init_list[PCIE_RC_CH1_CONFIG_REG_INIT_LIST_NUM];
#endif
uint8_t  g_out_of_band_received[TRANSFER_LENGTH];
uint32_t g_out_of_band_index = 0;
volatile uint32_t g_transfer_complete = 0;
volatile uint32_t g_receive_complete  = 0;
char g_buff[16];
volatile double g_us_counter_time = 0;
volatile double g_momory_RW_time = 0;
timer_status_t g_timer_status;

pci_configuration_register_transfer_t g_pcie_rc0_cfg_reg_read =
{
    .header_word_b.ext_register_number  = 0U,
    .header_word_b.function_number      = 0U,
    .header_word_b.bus_number           = 0U,
};

pci_configuration_register_transfer_t g_pcie_rc0_cfg_reg_write =
{
    .header_word_b.ext_register_number  = 0U,
    .header_word_b.function_number      = 0U,
    .header_word_b.bus_number           = 0U,
};

timer_status_t g_timer0_status;

/**************************************************************************************//**
* @brief  PCIe example application (RC device)
*
* Initialize it as an RC device and configure PCIe Windows.
* Test the following 6 PCIe functions after linking up the RC device and EP device.
*   Function 1. Read EP device configuration register from RC device
*   Function 2. Write EP device configuration register from RC device
*   Function 3. Read/write EP device memory from RC device
*   Function 4. Read and write EP device memory from RC device using DMAC
*   Function 5. Measure memory read and write speed from RC device to EP device
*   Function 6. Measure memory read and write speed from RC device to EP device using DMAC
*
******************************************************************************************/
void PCIe_rc_function_test(void)
{
    pci_status_t g_pci_rc0_status;
    volatile uintptr_t test_data_addr = 0;
    volatile uint32_t * regsave_ptr;
    timer_info_t p_timer_info;

    /**** Open the transfer instance with initial configuration. */
    fsp_err_t err = R_SCI_UART_Open(&g_uart0_ctrl, &g_uart0_cfg);
    handle_error(err);

    /* CMTW init */
    err = R_CMTW_Open(&g_timer0_ctrl, &g_timer0_cfg);
    handle_error(err);

    /* CMTW 1 count time[us] */
    R_CMTW_InfoGet(&g_timer0_ctrl, &p_timer_info);
    g_us_counter_time = 1000000 / (double)p_timer_info.clock_frequency;

    __enable_irq();

    fsp_pack_version_t version = {RESET_VALUE};

    /* Get the FSP version */
    R_FSP_VersionGet(&version);

    /* Example project information printed on the console */
    APP_PRINT(BANNER_INFO, EP_VERSION,
            version.version_id_b.major, version.version_id_b.minor, version.version_id_b.patch);

    /* Print the EP information on the Tera Term */
    APP_PRINT("\r\nExample Project Overview\r\n");
    APP_PRINT("This example demonstrates PCIe Gen2 Root Complex operation.\r\n");

    /**** pcie test start */
    printf ("---- PCIe OPERATION TEST START ~ RC Devise Side ~ ----\n");

    /**** pcie rc init ch */
    printf("   PCIe %dch Initialization Root Complex Mode\n", g_pci_rc0_cfg.channel);
    R_PCIE_RC_Open(&g_pci_rc0_ctrl, &g_pci_rc0_cfg);

    /**** Wait for 5 ms or more */
    R_BSP_SoftwareDelay(5, BSP_DELAY_UNITS_MILLISECONDS);

    /**** Link up check */
    printf("   Check Link-up with EP Device ...\n");
    do
    {
        R_PCIE_RC_LinkStatusGet(&g_pci_rc0_ctrl, &g_pci_rc0_status);
    } while (true != g_pci_rc0_status.is_link_up);
    printf("   Link up with EP Device!\n");

#if PCI_CONFIG_READ_WRITE_TEST
    /**** Function 1. config read test */
    pcie_config_read_test();

    /**** Function 2. config write test */
    pcie_config_write_test();
#endif

#if PCI_MEMORY_READ_WRITE_TEST
    /**** Function 3. memory read write test */
    pcie_memory_read_write_test();
#endif

#if PCI_DMAC_READ_WRITE_TEST || PCI_DMAC_READ_WRITE_SPEED_TEST
    /* set test data */
    for (test_data_addr = PCI_DMAC_WRITE_ADDR;
            test_data_addr < (PCI_DMAC_WRITE_ADDR + PCI_WRITE_BUF);
            test_data_addr += 4)
    {
        regsave_ptr = (uint32_t *)test_data_addr;
        *regsave_ptr = 0x12345678;
    }
#endif

#if PCI_DMAC_READ_WRITE_TEST
    /**** Function 4. memory read write test using DMAC */
    pcie_dmac_read_write_test();
#endif

#if PCI_MEMORY_READ_WRITE_SPEED_TEST
    /**** Function 5. memory read write speed test */
    pcie_memory_read_write_speed_test();
#endif

#if PCI_DMAC_READ_WRITE_SPEED_TEST
    /**** Function 6. memory read write speed test using DMAC */
    pcie_dmac_read_write_speed_test();
#endif

    printf ("-------------- PCIe OPERATION TEST END ---------------\n");
    while (1)
    {
        ;
    }
}
/**********************************************************************************************************************
 End of function PCIe_rc_function_test
 *********************************************************************************************************************/


/******************************************************************************************
 * Function Name: pcie_config_read_test
 * Description  : Read EP device configuration register from RC device.
 * Arguments    : none
 * Return Value : none
 *****************************************************************************************/
void pcie_config_read_test()
{
    printf("\n");
    printf("   * Read EP Device Configuration Registers From RC Device\n");

    g_pcie_rc0_cfg_reg_read.header_word_b.register_number = 2U,  /* PCI_EP_RID_CC_F0_ADDR(0x92106008) */
    R_PCIE_RC_ConfigurationRegisterRead(&g_pci_rc0_ctrl, PCI_CONFIGURATION_READ_TYPE_0, &g_pcie_rc0_cfg_reg_read);
    printf("      PCI_EP_RID_CC_F0(0x%08x)  = 0x%08x\n",
            (unsigned int)g_pci_rc0_ctrl.p_reg->PCI_EP_RID_CC_F0,
            (unsigned int)g_pcie_rc0_cfg_reg_read.data);

    g_pcie_rc0_cfg_reg_read.header_word_b.register_number = 11U,  /* PCI_EP_SUBSID_F0_ADDR(0x9210602C) */
    R_PCIE_RC_ConfigurationRegisterRead(&g_pci_rc0_ctrl, PCI_CONFIGURATION_READ_TYPE_0, &g_pcie_rc0_cfg_reg_read);
    printf("      PCI_EP_SUBSID_F0(0x%08x)  = 0x%08x\n",
            (unsigned int)g_pci_rc0_ctrl.p_reg->PCI_EP_SUBSID_F0,
            (unsigned int)g_pcie_rc0_cfg_reg_read.data);
}
/**********************************************************************************************************************
 End of function pcie_config_read_test
 *********************************************************************************************************************/


/******************************************************************************************
 * Function Name: pcie_config_write_test
 * Description  : Write EP device configuration register from RC device.
 * Arguments    : none
 * Return Value : none
 *****************************************************************************************/
void pcie_config_write_test()
{
    printf("\n");
    printf("   * Write EP Device Configuration Registers From RC Device\n");
    printf("      Write 1 in PCI_EP_COM_STA_F0 bit10\n");

    /* Read the PCI_EP_COM_STA_F0 configuration register before writing. */
    g_pcie_rc0_cfg_reg_read.header_word_b.register_number = 1U; /* PCI_EP_COM_STA_F0(0x92106004) */
    R_PCIE_RC_ConfigurationRegisterRead(&g_pci_rc0_ctrl, PCI_CONFIGURATION_READ_TYPE_0, &g_pcie_rc0_cfg_reg_read);

    /* Display the Command/Status register value before updating the configuration register. */
    printf("      PCI_EP_COM_STA_F0(0x%08x) = 0x%08x(Before writing)\n",
            (unsigned int)g_pci_rc0_ctrl.p_reg->PCI_EP_COM_STA_F0,
            (unsigned int)g_pcie_rc0_cfg_reg_read.data);

    /* Set bit 10 and write the register back. */
    g_pcie_rc0_cfg_reg_write.header_word_b.register_number = 1U; /* PCI_EP_COM_STA_F0(0x92106004) */
    g_pcie_rc0_cfg_reg_write.data = g_pcie_rc0_cfg_reg_read.data | 0x00000400;
    R_PCIE_RC_ConfigurationRegisterWrite(&g_pci_rc0_ctrl, PCI_CONFIGURATION_WRITE_TYPE_0, &g_pcie_rc0_cfg_reg_write);
    R_PCIE_RC_ConfigurationRegisterRead(&g_pci_rc0_ctrl, PCI_CONFIGURATION_READ_TYPE_0, &g_pcie_rc0_cfg_reg_read);

    /* Display the Command/Status register value after updating the configuration register. */
    printf("      PCI_EP_COM_STA_F0(0x%08x) = 0x%08x(After writing)\n",
            (unsigned int)g_pci_rc0_ctrl.p_reg->PCI_EP_COM_STA_F0,
            (unsigned int)g_pcie_rc0_cfg_reg_read.data);
}
/**********************************************************************************************************************
 End of function pcie_config_write_test
 *********************************************************************************************************************/


/******************************************************************************************
 * Function Name: pcie_memory_read_write_test
 * Description  : Read/write EP device memory from RC device.
 * Arguments    : none
 * Return Value : none
 *****************************************************************************************/
void pcie_memory_read_write_test()
{
    uint32_t i = 0;
    uint32_t rdata = 0;
    uint32_t pcie_mirror_addr = PCIE_MIRROR_BASE_ADDR(g_pci_rc0_cfg.channel);

    printf("\n");
    printf("   * Read/Write EP Device Memory From RC Device\n");
    printf("      Write Value to AXI Window of EP Device\n");

    /* memory bus enable (EP) */
    g_pcie_rc0_cfg_reg_read.header_word_b.register_number = 1U,  /* PCI_EP_COM_STA_F0 */
    R_PCIE_RC_ConfigurationRegisterRead(&g_pci_rc0_ctrl, PCI_CONFIGURATION_READ_TYPE_0, &g_pcie_rc0_cfg_reg_read);
    g_pcie_rc0_cfg_reg_write.header_word_b.register_number = 1U,  /* PCI_EP_COM_STA_F0 */
    g_pcie_rc0_cfg_reg_write.data = g_pcie_rc0_cfg_reg_read.data | 0x00000006;
    R_PCIE_RC_ConfigurationRegisterWrite(&g_pci_rc0_ctrl, PCI_CONFIGURATION_WRITE_TYPE_0, &g_pcie_rc0_cfg_reg_write);

    /* memory bus enable (RC) */
    if (0 == g_pci_rc0_cfg.channel)
    {
        R_PCIE0->PCI_EP_COM_STA_F0 |= 0x00000006;
    }
    else
    {
        R_PCIE1->PCI_EP_COM_STA_F0 |= 0x00000006;
    }

    /* write test data */
    printf("      Transfer Start!\n");
    for (i = 0; i < ((pcie_rc_extended_cfg_t*)g_pci_rc0_cfg.p_extend)->pci_window_settings[0].mask_address; i = i + 4)
    {
        /* Write data to PCIe test memory */
        *(volatile uint32_t *)((uintptr_t)pcie_mirror_addr + i) = (uint32_t)((uintptr_t)pcie_mirror_addr + i);
        __DSB();

        /* Read data from PCIe test memory */
        rdata = *(volatile uint32_t*)((uintptr_t)pcie_mirror_addr + i);

        /* data verify */
        if ((pcie_mirror_addr + i) != rdata)
        {
            /* Display the index and data value when a data transfer verification fails. */
            printf("      Transfer Failed : Data No.%u=%08x\n", (unsigned int)i, (unsigned int)rdata);
        }
    }
    printf("      Transfer Completed!!\n");
}
/**********************************************************************************************************************
 End of function pcie_memory_read_write_test
 *********************************************************************************************************************/


/******************************************************************************************
 * Function Name: pcie_dmac_read_write_test
 * Description  :
 * Arguments    : none
 * Return Value : none
 *****************************************************************************************/
void pcie_dmac_read_write_test()
{
    printf("\n");
    printf("   * DMAC Read/Write EP Device Memory From RC Device\n");
    printf("      Write Value to AXI Window of EP Device\n");
    printf("      Transfer Start!\n");

    fsp_err_t err;

    /* PCIe DMAC Write (AXI -> PCIe) */
    err = R_PCIE_RC_DmacSet(&g_pci_rc0_ctrl, PCIE_DMAC_CH, AXItoPCI, PCI_DMAC_WRITE_ADDR,
            ((pcie_rc_extended_cfg_t*)g_pci_rc0_cfg.p_extend)->pci_window_settings[0].destination_address,
            PCI_WRITE_BUF);
    handle_error(err);

    err = R_PCIe_RC_DmacStart(&g_pci_rc0_ctrl, PCIE_DMAC_CH);
    handle_error(err);

    /* PCIe DMAC Read  (PCIe -> AXI) */
    err = R_PCIE_RC_DmacSet(&g_pci_rc0_ctrl, PCIE_DMAC_CH, PCItoAXI,
            ((pcie_rc_extended_cfg_t*)g_pci_rc0_cfg.p_extend)->pci_window_settings[0].destination_address,
            PCI_DMAC_WRITE_ADDR + PCI_WRITE_BUF, PCI_WRITE_BUF);
    handle_error(err);

    err = R_PCIe_RC_DmacStart(&g_pci_rc0_ctrl, PCIE_DMAC_CH);
    handle_error(err);

    printf("      Transfer Completed!!\n");
}
/**********************************************************************************************************************
 End of function pcie_dmac_read_write_test
 *********************************************************************************************************************/


/******************************************************************************************
 * Function Name: pcie_memory_read_write_speed_test
 * Description  :
 * Arguments    : none
 * Return Value : none
 *****************************************************************************************/
void pcie_memory_read_write_speed_test()
{
    printf("\n");
    printf("   Memory R/W Test buffer size ... 0x%08x\n", PCI_WRITE_BUF);
    pcie_memory_write_speed_test(PCI_WRITE_BUF);
    pcie_memory_read_speed_test(PCI_WRITE_BUF);
}
/**********************************************************************************************************************
 End of function pcie_memory_read_write_speed_test
 *********************************************************************************************************************/


/******************************************************************************************
 * Function Name: pcie_memory_write_speed_test
 * Description  :
 * Arguments    : none
 * Return Value : none
 *****************************************************************************************/
void pcie_memory_write_speed_test(uint32_t write_buf)
{
    uint32_t i = 0;
    uint32_t pcie_mirror_addr = PCIE_MIRROR_BASE_ADDR(g_pci_rc0_cfg.channel);

    printf("   * Measure the speed of writing to EP Device Memory From RC Device\n");

    /* memory bus enable (EP) */
    g_pcie_rc0_cfg_reg_read.header_word_b.register_number = 1U; /* PCI_EP_COM_STA_F0 */
    R_PCIE_RC_ConfigurationRegisterRead(&g_pci_rc0_ctrl, PCI_CONFIGURATION_READ_TYPE_0, &g_pcie_rc0_cfg_reg_read);
    g_pcie_rc0_cfg_reg_write.header_word_b.register_number = 1U; /* PCI_EP_COM_STA_F0 */
    g_pcie_rc0_cfg_reg_write.data = g_pcie_rc0_cfg_reg_read.data | 0x00000006;
    R_PCIE_RC_ConfigurationRegisterWrite(&g_pci_rc0_ctrl, PCI_CONFIGURATION_WRITE_TYPE_0, &g_pcie_rc0_cfg_reg_write);

    /* memory bus enable (RC) */
    if (0 == g_pci_rc0_cfg.channel)
    {
        R_PCIE0->PCI_EP_COM_STA_F0 |= 0x00000006;
    }
    else
    {
        R_PCIE1->PCI_EP_COM_STA_F0 |= 0x00000006;
    }

    R_CMTW_Reset(&g_timer0_ctrl);
    R_CMTW_Start(&g_timer0_ctrl);

    for (i = 0; i < write_buf; i = i + 4)
    {
        /* Initialize the PCIe mirror memory with its own address as the test pattern. */
        *(volatile uint32_t *)((uintptr_t)pcie_mirror_addr + i) = (uint32_t)((uintptr_t)pcie_mirror_addr + i);
        __DSB();
    }

    R_CMTW_Stop(&g_timer0_ctrl);
    R_CMTW_StatusGet(&g_timer0_ctrl, &g_timer_status);

    g_momory_RW_time = g_timer_status.counter * g_us_counter_time;

    printf("      write time      = %.3lf[us]\n", g_momory_RW_time);
}
/**********************************************************************************************************************
 End of function pcie_memory_write_speed_test
 *********************************************************************************************************************/


/******************************************************************************************
 * Function Name: pcie_memory_read_speed_test
 * Description  :
 * Arguments    : none
 * Return Value : none
 *****************************************************************************************/
void pcie_memory_read_speed_test(uint32_t read_buf)
{
    uint32_t i = 0;
    uint32_t rdata = 0;
    uint32_t pcie_mirror_addr = PCIE_MIRROR_BASE_ADDR(g_pci_rc0_cfg.channel);

    printf("   * Measure the speed of reading to EP device memory from RC device\n");

    /* memory bus enable (EP) */
    g_pcie_rc0_cfg_reg_read.header_word_b.register_number = 1U;  /* PCI_EP_COM_STA_F0 */
    R_PCIE_RC_ConfigurationRegisterRead(&g_pci_rc0_ctrl, PCI_CONFIGURATION_READ_TYPE_0, &g_pcie_rc0_cfg_reg_read);
    g_pcie_rc0_cfg_reg_write.header_word_b.register_number = 1U;  /* PCI_EP_COM_STA_F0 */
    g_pcie_rc0_cfg_reg_write.data = g_pcie_rc0_cfg_reg_read.data | 0x00000006;
    R_PCIE_RC_ConfigurationRegisterWrite(&g_pci_rc0_ctrl, PCI_CONFIGURATION_WRITE_TYPE_0, &g_pcie_rc0_cfg_reg_write);

    /* memory bus enable (RC) */
    if (0 == g_pci_rc0_cfg.channel)
    {
        R_PCIE0->PCI_EP_COM_STA_F0 |= 0x00000006;
    }
    else
    {
        R_PCIE1->PCI_EP_COM_STA_F0 |= 0x00000006;
    }

    R_CMTW_Reset(&g_timer0_ctrl);

    for (i = 0; i < read_buf; i = i + 4)
    {
        R_CMTW_Start(&g_timer0_ctrl);

        /* Read back the data from the PCIe mirror memory for verification. */
        rdata = *(volatile uint32_t *)((uintptr_t)pcie_mirror_addr + i);

        R_CMTW_Stop(&g_timer0_ctrl);

        /* data verify */
        if ((pcie_mirror_addr + i) != (rdata))
        {
            /* Display the index and data value when the read-back verification fails. */
            printf("      Transfer Failed : Data No.%u=%08x\n", (unsigned int)i, (unsigned int)rdata);
        }
    }

    R_CMTW_StatusGet(&g_timer0_ctrl, &g_timer_status);

    /* Convert the elapsed counter value to microseconds. */
    g_momory_RW_time = g_timer_status.counter * g_us_counter_time;

    printf("      read time       = %.3lf[us]\n", g_momory_RW_time);
}
/**********************************************************************************************************************
 End of function pcie_memory_read_speed_test
 *********************************************************************************************************************/


/******************************************************************************************
 * Function Name: pcie_dmac_read_write_speed_test
 * Description  :
 * Arguments    : none
 * Return Value : none
 *****************************************************************************************/
void pcie_dmac_read_write_speed_test()
{
    printf("\n");
    printf("   DMAC R/W Test buffer size   ... 0x%08x\n", PCI_WRITE_BUF);

    /* PCIe DMAC Write */
    pcie_dmac_read_speed_test();

    /* PCIe DMAC Read */
    pcie_dmac_write_speed_test();
}
/**********************************************************************************************************************
 End of function pcie_dmac_read_write_speed_test
 *********************************************************************************************************************/


/******************************************************************************************
 * Function Name: pcie_dmac_write_speed_test
 * Description  :
 * Arguments    : none
 * Return Value : none
 *****************************************************************************************/
void pcie_dmac_write_speed_test()
{
    fsp_err_t err;

    err = R_PCIE_RC_DmacSet(&g_pci_rc0_ctrl, PCIE_DMAC_CH, AXItoPCI, PCI_DMAC_WRITE_ADDR,
            ((pcie_rc_extended_cfg_t*)g_pci_rc0_cfg.p_extend)->pci_window_settings[0].destination_address,
            PCI_WRITE_BUF);
    handle_error(err);

    /* memory bus enable (EP) */
    g_pcie_rc0_cfg_reg_read.header_word_b.register_number = 1U;  /* PCI_EP_COM_STA_F0 */
    R_PCIE_RC_ConfigurationRegisterRead(&g_pci_rc0_ctrl, PCI_CONFIGURATION_READ_TYPE_0, &g_pcie_rc0_cfg_reg_read);
    g_pcie_rc0_cfg_reg_write.header_word_b.register_number = 1U;  /* PCI_EP_COM_STA_F0 */
    g_pcie_rc0_cfg_reg_write.data = g_pcie_rc0_cfg_reg_read.data | 0x00000006;
    R_PCIE_RC_ConfigurationRegisterWrite(&g_pci_rc0_ctrl, PCI_CONFIGURATION_WRITE_TYPE_0, &g_pcie_rc0_cfg_reg_write);

    /* memory bus enable (RC) */
    if (0 == g_pci_rc0_cfg.channel)
    {
        R_PCIE0->PCI_EP_COM_STA_F0 |= 0x00000006;
    }
    else
    {
        R_PCIE1->PCI_EP_COM_STA_F0 |= 0x00000006;
    }

    R_CMTW_Reset(&g_timer0_ctrl);
    R_CMTW_Start(&g_timer0_ctrl);

    err = R_PCIe_RC_DmacStart(&g_pci_rc0_ctrl, PCIE_DMAC_CH);
    handle_error(err);

    R_CMTW_Stop(&g_timer0_ctrl);
    R_CMTW_StatusGet(&g_timer0_ctrl, &g_timer_status);

    /* Convert the elapsed counter value to microseconds. */
    g_momory_RW_time = g_timer_status.counter * g_us_counter_time;

    printf("   * Measure the speed of DMAC writing to EP Device Memory From RC Device\n");
    printf("      DMAC write time = %.3lf[us]\n", g_momory_RW_time);
}
/**********************************************************************************************************************
 End of function pcie_dmac_write_speed_test
 *********************************************************************************************************************/


/******************************************************************************************
 * Function Name: pcie_dmac_read_speed_test
 * Description  :
 * Arguments    : none
 * Return Value : none
 *****************************************************************************************/
void pcie_dmac_read_speed_test()
{
    fsp_err_t err;

    err = R_PCIE_RC_DmacSet(
            &g_pci_rc0_ctrl, PCIE_DMAC_CH, PCItoAXI,
            ((pcie_rc_extended_cfg_t*)g_pci_rc0_cfg.p_extend)->pci_window_settings[0].destination_address,
            PCI_DMAC_WRITE_ADDR + PCI_WRITE_BUF, PCI_WRITE_BUF);
    handle_error(err);

    /* memory bus enable (EP) */
    g_pcie_rc0_cfg_reg_read.header_word_b.register_number = 1U;  /* PCI_EP_COM_STA_F0 */
    R_PCIE_RC_ConfigurationRegisterRead(&g_pci_rc0_ctrl, PCI_CONFIGURATION_READ_TYPE_0, &g_pcie_rc0_cfg_reg_read);
    g_pcie_rc0_cfg_reg_write.header_word_b.register_number = 1U;  /* PCI_EP_COM_STA_F0 */
    g_pcie_rc0_cfg_reg_write.data = g_pcie_rc0_cfg_reg_read.data | 0x00000006;
    R_PCIE_RC_ConfigurationRegisterWrite(&g_pci_rc0_ctrl, PCI_CONFIGURATION_WRITE_TYPE_0, &g_pcie_rc0_cfg_reg_write);

    /* memory bus enable (RC) */
    if (0 == g_pci_rc0_cfg.channel)
    {
        R_PCIE0->PCI_EP_COM_STA_F0 |= 0x00000006;
    }
    else
    {
        R_PCIE1->PCI_EP_COM_STA_F0 |= 0x00000006;
    }

    R_CMTW_Reset(&g_timer0_ctrl);
    R_CMTW_Start(&g_timer0_ctrl);

    err = R_PCIe_RC_DmacStart(&g_pci_rc0_ctrl, PCIE_DMAC_CH);
    handle_error(err);

    R_CMTW_Stop(&g_timer0_ctrl);
    R_CMTW_StatusGet(&g_timer0_ctrl, &g_timer_status);

    g_momory_RW_time = g_timer_status.counter * g_us_counter_time;

    printf("   * Measure the speed of DMAC reading to EP Device Memory From RC Device\n");
    printf("      DMAC read time  = %.3lf[us]\n", g_momory_RW_time);
}
/**********************************************************************************************************************
 End of function pcie_dmac_read_speed_test
 *********************************************************************************************************************/


/***********************************************************************************************************************
 * Function Name: sci_uart_callback
 * Description  : It receives a callback for the sci_uart instruction and processes it according to the events in the
 *              : received callback.
 * Arguments    : uart_callback_args_t *p_args ; I : Pointer to argument information.
 * Return Value : none
 **********************************************************************************************************************/
void user_uart_callback (uart_callback_args_t * p_args)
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
                    /* Store the received byte and advance the receive buffer index. */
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
void handle_error (fsp_err_t err)
{
    FSP_PARAMETER_NOT_USED(err);
}
/**********************************************************************************************************************
 End of function handle_error
 *********************************************************************************************************************/

