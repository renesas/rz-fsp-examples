/***********************************************************************************************************************
 * File Name    : r_usb_hhid_example.c
 * Description  : Contains USB Host HID example processing and received-data logging.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

#include "common_utils.h"
#include <r_usb_basic.h>
#include "r_usb_hhid_api.h"
#include "r_usb_hhid.h"
#include "sio_char.h"
#include <stdio.h>

/***********************************************************************************************************************
 * @addtogroup r_usb_hhid_ep
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define HID_PIPELINE
#define SET_PROTOCOL               (USB_HID_SET_PROTOCOL | USB_HOST_TO_DEV | USB_CLASS | USB_INTERFACE)
#define GET_REPORT                 (USB_HID_GET_REPORT | USB_DEV_TO_HOST | USB_CLASS | USB_INTERFACE)
#define BOOT_PROTOCOL              (0)
#define BUFSIZE                    (4 * 1024)
#define USB_RCV_BUF_SIZE           (64)
#define USB_FS_DEVICE_ADDRESS_1    (1)

#ifdef HID_PIPELINE
 #define FSP_VECTOR_USB_USBIR_IPL    (3U)
 #define FSP_VECTOR_USB_D0FIFO       ((IRQn_Type) 0)
 #define FSP_VECTOR_USB_D1FIFO       ((IRQn_Type) 1)
 #define FSP_VECTOR_USB_USBI         ((IRQn_Type) 2)
 #define FSP_VECTOR_USB_USBI_IPL     (3U)
 #define FSP_VECTOR_USB_USBR         ((IRQn_Type) 3)
 #define FSP_VECTOR_USB_USBR_IPL     (3U)
 #define FSP_VECTOR_USB_USBIR        ((IRQn_Type) 5)
#endif

/***********************************************************************************************************************
 * Private global variables and functions
 **********************************************************************************************************************/
static void set_protocol (usb_instance_ctrl_t * p_ctrl, uint8_t protocol, uint8_t device_address);
static void output_log (void);
static uint16_t hid_memcpy (uint8_t * p_dest, uint8_t * p_src, uint16_t offset, uint16_t size);

void r_usb_hhid_example (void);
void user_uart_callback (uart_callback_args_t * p_args);

void handle_error (fsp_err_t err,  const char * err_str);

/***********************************************************************************************************************
 * Exported global variables
 **********************************************************************************************************************/
static uint8_t  g_buf[USB_RCV_BUF_SIZE];              /* USB Receive data */
static uint8_t  g_hid_type;
static uint32_t g_setup_data[32];
static uint16_t g_mxps;
static uint8_t  g_store_buf[BUFSIZE] USB_BUFFER_PLACE_IN_SECTION;

volatile uint32_t g_transfer_complete = 0;
volatile uint32_t g_receive_complete  = 0;

extern const usb_cfg_t g_basic0_cfg;

uint8_t  g_out_of_band_received[TRANSFER_LENGTH];
uint32_t g_out_of_band_index = 0;

#if (BSP_CFG_RTOS == 2)
/**********************************************************************************************************************
 * Function Name: usb_apl_callback
 * Description  : Callback function for the USB application program.
 * Arguments    : p_api_event   - Pointer to USB event information.
 *                cur_task      - USB task handle.
 *                usb_state     - USB state.
 * Return Value : None.
 *********************************************************************************************************************/
void usb_apl_callback(usb_event_info_t * p_api_event, usb_hdl_t cur_task, usb_onoff_t usb_state)
{
    (void) usb_state;
    (void) cur_task;

    USB_APL_SND_MSG(USB_APL_MBX, (usb_msg_t *) p_api_event);
}
/**********************************************************************************************************************
 End of function usb_apl_callback
 *********************************************************************************************************************/
#endif

/**********************************************************************************************************************
 * Function Name   : r_usb_hhid_example
 * Description     : Host HID application main process
 * Arguments       : None
 * Return value    : None
 *********************************************************************************************************************/
void r_usb_hhid_example(void)
{
#if (BSP_CFG_RTOS == 2)
    usb_event_info_t * p_mess;
#endif

    usb_status_t     event;
    usb_event_info_t event_info;
    uint16_t         offset = 0;

    fsp_err_t err = FSP_SUCCESS;

    err = R_USB_Open(&g_basic0_ctrl, &g_basic0_cfg);
    handle_error(err, "\r\n** R_USB_Open API failed **\r\n");

    while (1)
    {
#if (BSP_CFG_RTOS == 2)
        USB_APL_RCV_MSG(USB_APL_MBX, (usb_msg_t **) &p_mess);
        event_info = *p_mess;
        event      = event_info.event;
#else
        /* Get event code */
        err = R_USB_EventGet(&event_info, &event);
        handle_error(err, "\r\n** R_USB_EventGet API failed **\r\n");
#endif

        switch (event)
        {
            case USB_STATUS_CONFIGURED:
            {
                err = R_USB_HHID_TypeGet(&g_basic0_ctrl, &g_hid_type, USB_FS_DEVICE_ADDRESS_1);
                handle_error(err, "\r\n** R_USB_HHID_TypeGet API failed **\r\n");

                err = R_USB_HHID_MaxPacketSizeGet(&g_basic0_ctrl, &g_mxps, USB_HID_IN, USB_FS_DEVICE_ADDRESS_1);
                handle_error(err, "\r\n** R_USB_HHID_MaxPacketSizeGet API failed **\r\n");

                /* Send the HID request (SetProtocol) to HID device */
                set_protocol(&g_basic0_ctrl, BOOT_PROTOCOL, USB_FS_DEVICE_ADDRESS_1);
                break;
            }

            case USB_STATUS_READ_COMPLETE:
            {
                offset = hid_memcpy(g_store_buf, g_buf, offset, g_mxps);

                err = R_USB_Read(&g_basic0_ctrl, g_buf, (uint32_t)g_mxps, USB_FS_DEVICE_ADDRESS_1);
                handle_error(err, "\r\n** R_USB_Read API failed **\r\n");

                output_log();
                break;
            }

            case USB_STATUS_REQUEST_COMPLETE:
            {
                if (USB_HID_SET_PROTOCOL == (event_info.setup.request_type & USB_BREQUEST))
                {
                    err = R_USB_Read(&g_basic0_ctrl, g_buf, (uint32_t)g_mxps, USB_FS_DEVICE_ADDRESS_1);
                    handle_error(err, "\r\n** R_USB_Read API failed **\r\n");

                    output_log();
                }

                break;
            }

            default:
            {
                break;
            }
        }
    }
}
/**********************************************************************************************************************
 End of function r_usb_hhid_example
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Function Name   : set_protocol
 * Description     : Sending SetProtocol request to HID device
 * Arguments       : usb_ctrl_t   *p_ctrl : Pointer to usb_instance_ctrl_t structure.
 *                 : uint8_t      protocol: Protocol Type
 *                 : uint8_t      device_address: Device address that sends this request
 * Return value    : None
 *********************************************************************************************************************/
static void set_protocol(usb_instance_ctrl_t * p_ctrl, uint8_t protocol, uint8_t device_address)
{
    usb_setup_t setup;

    setup.request_type   = SET_PROTOCOL;      /* bRequestCode:SET_PROTOCOL, bmRequestType */
    setup.request_value  = protocol;          /* wValue: Protocol Type */
    setup.request_index  = 0x0000;            /* wIndex:Interface */
    setup.request_length = 0x0000;            /* wLength:Zero */
    fsp_err_t err = FSP_SUCCESS;
    err = R_USB_HostControlTransfer(p_ctrl, &setup, (uint8_t *) &g_setup_data, device_address); /* Request Control transfer */
    handle_error(err, "\r\n** R_USB_Read API failed **\r\n");
}
/**********************************************************************************************************************
 End of function set_protocol
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Function Name   : hid_memcpy
 * Description     : Copy received HHID data to the application buffer
 * Arguments       : uint8_t      *p_dest   : Pointer to application buffer
 *                 : uint8_t      *p_src    : Pointer to received buffer
 *                 : uint16_t     offset    : Application buffer offset
 *                 : uint16_t     size      : Size of received HHID data
 * Return value    : uint16_t     offset + i: Offset
 *********************************************************************************************************************/
static uint16_t hid_memcpy(uint8_t * p_dest, uint8_t * p_src, uint16_t offset, uint16_t size)
{
    uint16_t i;

    for (i = 0; i < size; i++)
    {
        if ((offset + i) == BUFSIZE)
        {
            offset = 0;
        }

        *(p_dest + offset + i) = *(p_src + i);
    }

    return (uint16_t) (offset + i);
}
/**********************************************************************************************************************
 End of function hid_memcpy
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Function Name: output_log
 * Description  : Print the latest received HID data through the existing UART console.
 * Arguments    : None.
 * Return Value : None.
 *********************************************************************************************************************/
static void output_log(void)
{
    printf("HID data :");

    for (int32_t i = 0; i < USB_RCV_BUF_SIZE; i++)
    {
        printf(" %3u,", g_buf[i]);
    }
    printf("\r\n");
}
/**********************************************************************************************************************
 End of function output_log
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Function Name: user_uart_callback
 * Description  : Handle UART receive and transfer-complete events.
 * Argument     : p_args - Pointer to UART callback arguments.
 * Return Value : None.
 *********************************************************************************************************************/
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
                    g_out_of_band_received[g_out_of_band_index++] = (uint8_t) p_args->data;
                }
#if (TRANSFER_LENGTH >= 2)
                else if ((sizeof(g_out_of_band_received) - g_out_of_band_index) >= sizeof(uint16_t))
                {
                    uint16_t received_data = (uint16_t) p_args->data;

                    memcpy(&g_out_of_band_received[g_out_of_band_index], &received_data, sizeof(received_data));

                    g_out_of_band_index += sizeof(received_data);
                }
#endif
                else
                {
                    /* Ignore data that does not fit in the receive buffer. */
                    ;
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
 * @} (end addtogroup r_usb_hhid_ep)
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * End of file
 *********************************************************************************************************************/
