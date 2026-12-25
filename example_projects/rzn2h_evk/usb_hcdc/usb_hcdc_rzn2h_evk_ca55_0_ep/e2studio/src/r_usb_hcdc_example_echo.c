/***********************************************************************************************************************
 * File Name    : r_usb_hcdc_example_echo.c
 * Description  : Contains USB Host CDC example processing and echo operation.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "common_utils.h"

/***********************************************************************************************************************
 * @addtogroup r_usb_pvnd_ep
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define DATA_LEN                    (512)
#define USB_DEVICE_ADDRESS_1        (1)
#define SET_LINE_CODING             (USB_CDC_SET_LINE_CODING | USB_HOST_TO_DEV | USB_CLASS | USB_INTERFACE)
#define GET_LINE_CODING             (USB_CDC_GET_LINE_CODING | USB_DEV_TO_HOST | USB_CLASS | USB_INTERFACE)
#define SET_CONTROL_LINE_STATE      (USB_CDC_SET_CONTROL_LINE_STATE | USB_HOST_TO_DEV | USB_CLASS | USB_INTERFACE)
#define COM_SPEED                   (9600U)
#define COM_DATA_BIT                (8U)
#define COM_STOP_BIT                (0)
#define COM_PARITY_BIT              (0)
#define LINE_CODING_LENGTH          (7)

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/
typedef struct
{
    usb_setup_t setup;                       /* Class Specific Notification */
    uint8_t     bitmap[2];                   /* UART State bitmap */
} serial_state_t;

/***********************************************************************************************************************
 * Private global variables and functions
 **********************************************************************************************************************/
static usb_hcdc_linecoding_t g_com_param;        /* Set Line Coding parameter */
static usb_hcdc_linecoding_t g_com_param_temp;   /* Set Line Coding parameter */
static serial_state_t        g_serial_state;     /* Serial state */
static uint8_t               g_snd_buf[DATA_LEN];
static uint8_t               g_rcv_buf[DATA_LEN];
static uint8_t               g_usb_dummy;       /* Dummy buffer for zero-length control transfers */
static bool                  g_pcdc_receive_confirmed = false;

void usb_basic_example (void);
void set_control_line_state (usb_instance_ctrl_t * p_ctrl, uint8_t device_address);
void set_line_coding (usb_instance_ctrl_t * p_ctrl, uint8_t device_address);
void get_line_coding (usb_instance_ctrl_t * p_ctrl, uint8_t device_address);
static void handle_error (fsp_err_t err, const char * p_api_name);

/**********************************************************************************************************************
 * Function Name   : handle_error
 * Description     : Print the API name and return value if a USB API call failed.
 * Arguments       : err        : Return value of the USB API call.
 *                 : p_api_name : Name of the API, for the log message.
 * Return value    : none
 *********************************************************************************************************************/
static void handle_error(fsp_err_t err, const char * p_api_name)
{
    if (FSP_SUCCESS != err)
    {
        APP_PRINT("%s API failed with err=%d.\r\n", p_api_name, (int) err);
    }
}

/**********************************************************************************************************************
 * Function Name: usb_basic_example
 * Description  : Run the USB Host CDC event loop and echo received data.
 * Arguments    : None.
 * Return Value : None.
 *********************************************************************************************************************/
void usb_basic_example(void)
{
    usb_status_t     event;
    usb_event_info_t event_info;
    uint16_t         i;
    fsp_err_t        err;

    /* Open the USB Host CDC instance */
    err = g_usb_on_usb.open(&g_basic0_ctrl, &g_basic0_cfg);
    handle_error(err, "open");

    while (1)
    {
        /* Get USB event data */
        err = g_usb_on_usb.eventGet(&event_info, &event);
        handle_error(err, "eventGet");

        /* Handle the received event (if any) */
        switch (event)
        {
            case USB_STATUS_CONFIGURED:
                APP_PRINT("\r\n[USB HCDC] PCDC device configured successfully.\r\n");

                /* Configure virtual UART settings */
                set_line_coding(&g_basic0_ctrl, event_info.device_address); /* CDC Class request "SetLineCoding" */
                break;

            case USB_STATUS_READ_COMPLETE:
                if (USB_CLASS_HCDC == event_info.type)
                {
                    if (event_info.data_size > 0)
                    {
                        /*
                         * Confirm that HCDC received actual data from the PCDC device.
                         * The PCDC example echoes the HCDC test pattern, so compare the
                         * received payload with the previously transmitted data.
                         */
                        if ((event_info.data_size <= DATA_LEN)
                                && (0 == memcmp(g_rcv_buf, g_snd_buf, event_info.data_size)))
                        {
                            if (false == g_pcdc_receive_confirmed)
                            {
                                APP_PRINT("\r\n============================================================\r\n");
                                APP_PRINT("[PASS] PCDC -> HCDC data reception confirmed.\r\n");
                                APP_PRINT("[PASS] Received size : %u bytes.\r\n", (unsigned int)event_info.data_size);
                                APP_PRINT("[PASS] Payload check : MATCH.\r\n");
                                APP_PRINT("[PASS] USB HCDC <-> PCDC communication is working.\r\n");
                                APP_PRINT("============================================================\r\n");

                                g_pcdc_receive_confirmed = true;
                            }
                        }
                        else
                        {
                            APP_PRINT("\r\n[ERROR] PCDC data received, but payload verification failed.\r\n");
                            APP_PRINT("[ERROR] Received size : %u bytes.\r\n", (unsigned int)event_info.data_size);
                        }

                        /* Send the received data back to the connected peripheral */
                        err = g_usb_on_usb.write(&g_basic0_ctrl, g_snd_buf, event_info.data_size, USB_DEVICE_ADDRESS_1);
                        handle_error(err, "write");
                    }
                    else
                    {
                        /* Send the data reception request when the zero-length packet is received */
                        err = g_usb_on_usb.read(&g_basic0_ctrl, g_rcv_buf, DATA_LEN, USB_DEVICE_ADDRESS_1);
                        handle_error(err, "read");
                    }
                }
                else
                {
                    /* Control Class notification "SerialState" receive start */
                    err = g_usb_on_usb.read(&g_basic0_ctrl, (uint8_t *) &g_serial_state,
                                            USB_HCDC_SERIAL_STATE_MSG_LEN, USB_DEVICE_ADDRESS_1);
                    handle_error(err, "read");
                }
                break;

            case USB_STATUS_WRITE_COMPLETE:

                /* Start receive operation */
                err = g_usb_on_usb.read(&g_basic0_ctrl, g_rcv_buf, DATA_LEN, USB_DEVICE_ADDRESS_1);
                handle_error(err, "read");
                break;

            case USB_STATUS_REQUEST_COMPLETE:
                if (USB_CDC_SET_LINE_CODING == (event_info.setup.request_type & USB_BREQUEST))
                {
                    /* Set virtual RTS/DTR signal state */
                    /* CDC Class request "SetControlLineState" */
                    set_control_line_state(&g_basic0_ctrl, event_info.device_address);
                }
                /* Check Complete request "SetControlLineState" */
                else if (USB_CDC_SET_CONTROL_LINE_STATE == (event_info.setup.request_type & USB_BREQUEST))
                {
                    /* Read back virtual UART settings */
                    /* CDC Class request "SetLineCoding" */
                    get_line_coding(&g_basic0_ctrl, event_info.device_address);
                }
                else if (USB_CDC_GET_LINE_CODING == (event_info.setup.request_type & USB_BREQUEST))
                {
                    /* Now that setup is complete, start loop back operation */
                    for (i = 0; i < DATA_LEN; i++)
                    {
                        g_snd_buf[i] = (uint8_t)i;
                    }

                    APP_PRINT("[USB HCDC] Sending %u-byte test pattern to PCDC.\r\n", (unsigned int)DATA_LEN);

                    err = g_usb_on_usb.write(&g_basic0_ctrl, g_snd_buf, DATA_LEN, USB_DEVICE_ADDRESS_1);
                    handle_error(err, "write");
                }
                else
                {
                    /* Unsupported request */
                    ;
                }
                break;
            case USB_STATUS_DETACH:
            {
                APP_PRINT("\r\n[USB HCDC] PCDC device detached.\r\n");
                g_pcdc_receive_confirmed = false;
                break;
            }
            default:

                /* Other event */
                break;
        }
    }
}
/**********************************************************************************************************************
 End of function usb_basic_example
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Function Name: set_control_line_state
 * Description  : Send the CDC SetControlLineState class request.
 * Arguments    : p_ctrl            Pointer to the USB instance control structure.
 *              : device_address    Connected USB device address.
 * Return Value : None.
 *********************************************************************************************************************/
void set_control_line_state(usb_instance_ctrl_t * p_ctrl, uint8_t device_address)
{
    usb_setup_t setup;
    fsp_err_t   err;

    setup.request_type   = SET_CONTROL_LINE_STATE; /* bRequestCode:SET_CONTROL_LINE_STATE, bmRequestType */
    setup.request_value  = 0x0000;                 /* wValue:Zero */
    setup.request_index  = 0x0000;                 /* wIndex:Interface */
    setup.request_length = 0x0000;                 /* wLength:Zero */

    err = g_usb_on_usb.hostControlTransfer(p_ctrl, &setup, &g_usb_dummy, device_address);
    handle_error(err, "hostControlTransfer");
}
/**********************************************************************************************************************
 End of function set_control_line_state
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Function Name: set_line_coding
 * Description  : Configure the connected CDC device line-coding parameters.
 * Arguments    : p_ctrl            Pointer to the USB instance control structure.
 *              : device_address    Connected USB device address.
 * Return Value : None.
 *********************************************************************************************************************/
void set_line_coding(usb_instance_ctrl_t * p_ctrl, uint8_t device_address)
{
    usb_setup_t setup;
    fsp_err_t   err;

    g_com_param.dwdte_rate   = (usb_hcdc_line_speed_t) COM_SPEED;
    g_com_param.bchar_format = (usb_hcdc_stop_bit_t) COM_STOP_BIT;
    g_com_param.bparity_type = (usb_hcdc_parity_bit_t) COM_PARITY_BIT;
    g_com_param.bdata_bits   = (usb_hcdc_data_bit_t) COM_DATA_BIT;

    setup.request_type   = SET_LINE_CODING;    /* bRequestCode:SET_LINE_CODING, bmRequestType */
    setup.request_value  = 0x0000;             /* wValue:Zero */
    setup.request_index  = 0x0000;             /* wIndex:Interface */
    setup.request_length = LINE_CODING_LENGTH; /* Data:Line Coding Structure */

    /* Request Control transfer */
    err = g_usb_on_usb.hostControlTransfer(p_ctrl, &setup, (uint8_t *) &g_com_param, device_address);
    handle_error(err, "hostControlTransfer");
}
/**********************************************************************************************************************
 End of function set_line_coding
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Function Name: get_line_coding
 * Description  : Read the connected CDC device line-coding parameters.
 * Arguments    : p_ctrl            Pointer to the USB instance control structure.
 *              : device_address    Connected USB device address.
 * Return Value : None.
 *********************************************************************************************************************/
void get_line_coding(usb_instance_ctrl_t * p_ctrl, uint8_t device_address)
{
    usb_setup_t setup;
    fsp_err_t   err;

    setup.request_type   = GET_LINE_CODING;    /* bRequestCode:GET_LINE_CODING, bmRequestType */
    setup.request_value  = 0x0000;             /* wValue:Zero */
    setup.request_index  = 0x0000;             /* wIndex:Interface */
    setup.request_length = LINE_CODING_LENGTH; /* Data:Line Coding Structure */

    /* Request Control transfer */
    err = g_usb_on_usb.hostControlTransfer(p_ctrl, &setup, (uint8_t *) &g_com_param_temp, device_address);
    handle_error(err, "hostControlTransfer");
}
/**********************************************************************************************************************
 End of function get_line_coding
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * @} (end addtogroup r_usb_pvnd_ep)
 *********************************************************************************************************************/