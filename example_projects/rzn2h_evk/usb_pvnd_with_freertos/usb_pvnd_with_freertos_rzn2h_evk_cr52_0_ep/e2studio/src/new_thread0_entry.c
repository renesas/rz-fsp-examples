/***********************************************************************************************************************
 * File Name    : new_thread0_entry.c
 * Description  : Contains the FreeRTOS thread entry function.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "new_thread0.h"
#include "common_utils.h"

/***********************************************************************************************************************
 * @addtogroup r_usb_pvnd_ep
 * @{
 **********************************************************************************************************************/

void usb_create_apl_task (void);
void main_task (void);

/******************************************************************************
 * Function Name: new_thread0_entry
 * Description  : New Thread entry function.
 * Argument     : pvParameters - Contains TaskHandle_t
 * Return Value : None.
 *****************************************************************************/
void new_thread0_entry(void *pvParameters)
{
    FSP_PARAMETER_NOT_USED (pvParameters);

    fsp_pack_version_t version = {RESET_VALUE};

    /* Get the FSP version */
    R_FSP_VersionGet(&version);

    /* Example project information printed on the console */
    APP_PRINT(BANNER_INFO, EP_VERSION,
            version.version_id_b.major, version.version_id_b.minor, version.version_id_b.patch);

    /* Print the EP information on the Tera Term */
    APP_PRINT("\r\nExample Project Overview\r\n");
    APP_PRINT("This example demonstrates USB Peripheral Vendor communication using control, bulk, "
            "and interrupt transfers.\r\n");
    APP_PRINT("Received bulk and interrupt data is verified and returned to the USB host.\r\n");

    usb_create_apl_task();
    while (1)
    {
        vTaskDelay (1);
    }
}
/******************************************************************************
 End of function new_thread0_entry
 *****************************************************************************/

/******************************************************************************
 * @} (end addtogroup r_usb_pvnd_ep)
 ******************************************************************************/