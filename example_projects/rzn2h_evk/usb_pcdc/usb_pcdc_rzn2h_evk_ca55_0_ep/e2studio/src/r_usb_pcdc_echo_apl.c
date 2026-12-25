/***********************************************************************************************************************
 * File Name    : r_usb_pcdc_echo_apl.c
 * Description  : USB Peripheral Communications Devices Class Sample Code
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

/***********************************************************************************************************************
 Includes   <System Includes> , "Project Includes"
 **********************************************************************************************************************/
 #include "r_usb_pcdc_apl.h"
#include "common_utils.h"
/***********************************************************************************************************************
 * @addtogroup r_usb_pcdc_ep
 * @{
 **********************************************************************************************************************/

#if USB_CFG_DTC == USB_CFG_ENABLE
#include "r_dtc_rx_if.h"
#endif /* USB_CFG_DTC == USB_CFG_ENABLE */

#if USB_CFG_DMA == USB_CFG_ENABLE
#endif /* USB_CFG_DMA == USB_CFG_ENABLE */

#if (BSP_CFG_RTOS == 2)
#include "inc/r_usb_rtos_apl.h"
#endif /* (BSP_CFG_RTOS == 2) */

#ifdef USB_CFG_PCDC_USE

#if OPERATION_MODE == USB_ECHO
/***********************************************************************************************************************
 Macro definitions
 **********************************************************************************************************************/

#define FSP_VECTOR_USB_D0FIFO          ((IRQn_Type)1)

#define FSP_VECTOR_USB_D1FIFO          ((IRQn_Type)2)

#define FSP_VECTOR_USB_USBI            ((IRQn_Type)3)
#define FSP_VECTOR_USB_USBI_IPL        (1U)

#define FSP_VECTOR_USB_USBR            ((IRQn_Type)4)
#define FSP_VECTOR_USB_USBR_IPL        (2U)

#define FSP_VECTOR_USB_USBIR           ((IRQn_Type)5)
#define FSP_VECTOR_USB_USBIR_IPL       (3U)


/***********************************************************************************************************************
 Private global variables and functions
 **********************************************************************************************************************/

uint8_t g_buf[DATA_LEN];

static usb_pcdc_linecoding_t g_line_coding;

extern uint8_t g_apl_device[];
extern uint8_t g_apl_configuration[];
extern uint8_t g_apl_hs_configuration[];
extern uint8_t g_apl_qualifier_descriptor[];

extern uint8_t * gp_apl_string_table[];

/* const */ usb_descriptor_t g_usb_descriptor =
{
    g_apl_device,                   /* Pointer to the device descriptor */
    g_apl_configuration,            /* Pointer to the configuration descriptor for Full-speed */
    g_apl_hs_configuration,         /* Pointer to the configuration descriptor for Hi-speed */
    g_apl_qualifier_descriptor,     /* Pointer to the qualifier descriptor */
    gp_apl_string_table,             /* Pointer to the string descriptor table */
    NUM_STRING_DESCRIPTOR
};

static void handle_error(fsp_err_t err, const char * p_api_name);
void usb_basic_example (void);

/***********************************************************************************************************************
 Exported global functions (to be accessed by other files)
 **********************************************************************************************************************/
extern const usb_api_t g_usb_on_usb;

/***********************************************************************************************************************
 Renesas Peripheral Communications Devices Class Sample Code functions
 **********************************************************************************************************************/

#if (BSP_CFG_RTOS == 2)
/**********************************************************************************************************************
 * Function Name: usb_apl_callback
 * Description  : Callback function for Application program.
 * Arguments    : p_api_event   Pointer to the USB event information
 *              : cur_task      Task Handle
 *              : usb_state     USB_ON(USB_STATUS_REQUEST) / USB_OFF
 * Return Value : None.
 *********************************************************************************************************************/
void usb_apl_callback (usb_event_info_t *p_api_event, usb_hdl_t cur_task, usb_onoff_t usb_state)
{
    (void)usb_state;
    (void)cur_task;

    USB_APL_SND_MSG(USB_APL_MBX, (usb_msg_t *)p_api_event);
} /* End of function usb_apl_callback */
#endif /* (BSP_CFG_RTOS == 2) */

/***********************************************************************************************************************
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
 * Description  : Peripheral CDC application main process.
 * Return Value : None.
 *********************************************************************************************************************/
void usb_basic_example(void)
{
    usb_event_info_t event_info;
    usb_status_t     event;
    fsp_err_t        err;

    err = g_usb_on_usb.open(&g_basic0_ctrl, &g_basic0_cfg);
    handle_error(err, "open");

#if !defined(BSP_MCU_GROUP_RZT2M) && !defined(BSP_MCU_GROUP_RZT2L)
#if USB_CFG_DMA == USB_CFG_ENABLE
        r_usb_dmaca_init();
#endif
#endif /* BSP_MCU_GROUP_RZT2M */

    while (1)
    {
        /* Get USB event data */
        err = g_usb_on_usb.eventGet(&event_info, &event);
        handle_error(err, "eventGet");

        /* Handle the received event (if any) */
        switch (event)
        {
            case USB_STATUS_CONFIGURED:
            case USB_STATUS_WRITE_COMPLETE:

                /* Initialization complete; get data from host */
                err = g_usb_on_usb.read(&g_basic0_ctrl, g_buf, DATA_LEN, USB_CLASS_PCDC);
                handle_error(err, "read");
                break;
            case USB_STATUS_READ_COMPLETE:

                /* Loop back received data to host */
                err = g_usb_on_usb.write(&g_basic0_ctrl, g_buf, event_info.data_size, USB_CLASS_PCDC);
                handle_error(err, "write");
                break;
            case USB_STATUS_REQUEST:   /* Receive Class Request */
                if (USB_PCDC_SET_LINE_CODING == (event_info.setup.request_type & USB_BREQUEST))
                {
                    /* Configure virtual UART settings */
                    err = g_usb_on_usb.periControlDataGet(&g_basic0_ctrl, (uint8_t *) &g_line_coding, LINE_CODING_LENGTH);
                    handle_error(err, "periControlDataGet");
                }
                else if (USB_PCDC_GET_LINE_CODING == (event_info.setup.request_type & USB_BREQUEST))
                {
                    /* Send virtual UART settings back to host */
                    err = g_usb_on_usb.periControlDataSet(&g_basic0_ctrl, (uint8_t *) &g_line_coding, LINE_CODING_LENGTH);
                    handle_error(err, "periControlDataSet");
                }
                else
                {
                    /* ACK all other status requests */
                    err = g_usb_on_usb.periControlStatusSet(&g_basic0_ctrl, USB_SETUP_STATUS_ACK);
                    handle_error(err, "periControlStatusSet");
                }
                break;
            case USB_STATUS_SUSPEND:
            case USB_STATUS_DETACH:
                break;
            default:
                break;
        }
    }
} /* End of function usb_basic_example */

#if (BSP_CFG_RTOS == 2)
/***********************************************************************************************************************
 Function Name   : usb_apl_rec_msg
 Description     : Receive a message to the specified id (mailbox).
 Argument        : uint8_t id        : ID number (mailbox).
                 : usb_msg_t** mess  : Message pointer
                 : usb_tm_t tm       : Timeout Value
  Return          : uint16_t          : USB_OK / USB_ERROR
 **********************************************************************************************************************/
usb_er_t usb_apl_rec_msg (uint8_t id, usb_msg_t** mess, usb_tm_t tm)
{
    BaseType_t err;
    QueueHandle_t handle;
    usb_er_t result;

    (void)tm;

    if (NULL == mess)
    {
        return USB_APL_ERROR;
    }

    handle = (*(g_apl_mbx_table[id]));
    *mess  = NULL;

    /** Receive message from queue specified by *(mbx_table[id]) **/
    err = xQueueReceive(handle, (void *)mess,(portMAX_DELAY));
    if ((pdTRUE == err) && (NULL != (*mess)))
    {
        result = USB_APL_OK;
    }
    else
    {
        result = USB_APL_ERROR;
    }

    return result;
}
/***********************************************************************************************************************
 End of function usb_apl_rec_msg
 **********************************************************************************************************************/

/***********************************************************************************************************************
 Function Name   : usb_apl_snd_msg
 Description     : Send a message to the specified id (mailbox).
 Argument        : uint8_t id        : ID number (mailbox).
                 : usb_msg_t* mess   : Message pointer
 Return          : usb_er_t          : USB_OK / USB_ERROR
 **********************************************************************************************************************/
usb_er_t usb_apl_snd_msg (uint8_t id, usb_msg_t* mess)
{
    BaseType_t err;
    QueueHandle_t handle;
    usb_er_t result;

    if (NULL == mess)
    {
        return USB_APL_ERROR;
    }

    handle = (*(g_apl_mbx_table[id]));

    /** Send message to queue specified by *(mbx_table[id]) **/
    err = xQueueSend(handle, (const void *)&mess, (TickType_t)(0));
    if (pdTRUE == err)
    {
        result = USB_APL_OK;
    }
    else
    {
        result = USB_APL_ERROR;
    }

    return result;
}
/***********************************************************************************************************************
 End of function usb_apl_snd_msg
 **********************************************************************************************************************/
#endif /* #if (BSP_CFG_RTOS == 2) */
#endif /* OPERATION_MODE == USB_ECHO */
#endif /* USB_CFG_PCDC_USE */

/***********************************************************************************************************************
 End Of File
 **********************************************************************************************************************/
