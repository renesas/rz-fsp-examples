/***********************************************************************************************************************
 * File Name    : sio_char.c
 * Description  : SCI character input/output functions.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/

/*******************************************************************************
Includes   <System Includes> , "Project Includes"
*******************************************************************************/
#include <stdint.h>
#include "hal_data.h"
#include "sio_char.h"
#include "r_uart_api.h"
#include "r_sci_uart.h"

extern volatile uint32_t g_transfer_complete;
extern volatile uint32_t g_receive_complete;

extern sci_uart_instance_ctrl_t g_uart0_ctrl;

/*******************************************************************************
Typedef definitions
*******************************************************************************/


/*******************************************************************************
Macro definitions
*******************************************************************************/


/*******************************************************************************
Imported global variables and functions (from other files)
*******************************************************************************/


/*******************************************************************************
Exported global variables and functions (to be accessed by other files)
*******************************************************************************/


/*******************************************************************************
Private global variables and functions
*******************************************************************************/

/*******************************************************************************
 * Function Name: IoGetchar
 * Description  : One character is received from SCI, and its data is returned.
 *              : This function keeps waiting until it can obtain the receiving data.
 * Arguments    : None.
 * Return Value : Received character (byte), or -1 on a receive error.
 ******************************************************************************/
int32_t IoGetchar(void)
{
    int32_t data;
    uint8_t data_char;

    /* Start asynchronous UART reception. */
    if (FSP_SUCCESS != R_SCI_UART_Read(&g_uart0_ctrl, &data_char, TRANSFER_LENGTH))
    {
        return -1;
    }

    /* Wait for the UART receive callback to signal completion. */
    while (0 == g_receive_complete)
    {
        ;
    }

    /* Clear the receive completion flag for the next operation. */
    g_receive_complete = 0;

    /* Convert the received byte to a 32-bit integer. */
    data = (int32_t) (data_char & 0xff);

    return data;
}

/*******************************************************************************
 * Function Name: IoPutchar
 * Description  : Character "buffer" is output to SCI. This function keeps waiting until
 *              : the transmission is complete.
 * Arguments    : buffer -
 *                    Character to output.
 * Return Value : None.
 ******************************************************************************/
void IoPutchar(int32_t buffer)
{
    /* Start UART transmission. */
    R_SCI_UART_Write(&g_uart0_ctrl, (uint8_t *) &buffer, TRANSFER_LENGTH);

    while (0 == g_transfer_complete)
    {
        ;
    }

    g_transfer_complete = 0;
}

/* End of File */
