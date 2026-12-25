/***********************************************************************************************************************
 * File Name    : r_usb_pmsc_apl.c
 * Description  : Contains USB Peripheral Mass Storage Class application processing.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

/***********************************************************************************************************************
 Includes   <System Includes> , "Project Includes"
 **********************************************************************************************************************/

#include "r_usb_pmsc_apl.h"
#include "common_utils.h"

#if (BSP_CFG_RTOS == 2)
#include "r_usb_rtos_apl.h"
#endif /* (BSP_CFG_RTOS == 2) */

#ifdef USB_CFG_PMSC_USE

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
void main_task (void);

extern uint8_t g_apl_device[];
extern uint8_t g_apl_configuration[];
extern uint8_t g_apl_hs_configuration[];
extern uint8_t g_apl_qualifier_descriptor[];

extern uint8_t * g_apl_string_table[];
volatile uint8_t configured_flag = 0;

const usb_descriptor_t g_usb_descriptor =
{
    g_apl_device,
    g_apl_configuration,
    g_apl_hs_configuration,         /* Pointer to the configuration descriptor for Hi-speed */
    g_apl_qualifier_descriptor,     /* Pointer to the qualifier descriptor */
    g_apl_string_table,
    NUM_STRING_DESCRIPTOR
};

extern const rm_block_media_api_t g_rm_block_media_on_user_media;

extern void r_usb_pmsc_block_media_event_callback (rm_block_media_callback_args_t * p_args);

const rm_block_media_cfg_t g_rm_block_media0_cfg =
{
    .p_extend   = NULL,
    .p_callback = r_usb_pmsc_block_media_event_callback,
    .p_context  = NULL,
};

rm_block_media_instance_t g_rm_block_media0 =
{
    .p_api = &g_rm_block_media_on_user_media,
    .p_ctrl = NULL,
    .p_cfg = &g_rm_block_media0_cfg,
};

/***********************************************************************************************************************
 Exported global functions (to be accessed by other files)
 **********************************************************************************************************************/

/***********************************************************************************************************************
 Renesas Peripheral Communications Devices Class Sample Code functions
 **********************************************************************************************************************/

#if (BSP_CFG_RTOS == 2)
/***********************************************************************************************************************
 Function Name   : usb_apl_callback
 Description     : Callback function for Application program
 Arguments       : usb_ctrl_t *p_ctrl   : Control structure for USB API.
                   usb_hdl_t  cur_task  : Task Handle
                   uint8_t    usb_state : USB_ON(USB_STATUS_REQUEST) / USB_OFF
 Return value    : none
 **********************************************************************************************************************/
void usb_apl_callback (usb_event_info_t *p_api_event, usb_hdl_t cur_task, usb_onoff_t usb_state)
{
    (void)usb_state;
    (void)cur_task;

    USB_APL_SND_MSG(USB_APL_MBX, (usb_msg_t *)p_api_event);
} /* End of function usb_apl_callback */

#endif /* (BSP_CFG_RTOS == 2) */

/***********************************************************************************************************************
 Function Name   : usb_main
 Description     : Peripheral Mass Storage Class application main process
 Arguments       : none
 Return value    : none
 **********************************************************************************************************************/
void main_task(void)
{
#if (BSP_CFG_RTOS == 2)
    usb_event_info_t  *p_mess;
    usb_event_info_t   usb_event;
#else /* (BSP_CFG_RTOS == 2) */
    usb_status_t       event;
    usb_event_info_t   event_info;
#endif /* (BSP_CFG_RTOS == 2) */

    fsp_err_t err;

    err = g_usb_on_usb.open(&g_basic0_ctrl, &g_basic0_cfg);
    if (FSP_SUCCESS != err)
    {
        APP_PRINT("[ERROR] USB open failed. Error code = %d.\r\n", (int)err);

        while (1)
        {
            ;
        }
    }

    APP_PRINT("[INFO] USB PMSC driver opened successfully.\r\n");
    APP_PRINT("[INFO] Waiting for host enumeration...\r\n");

    /* Loop back between PC(TerminalSoft) and USB MCU */
    while (1)
    {
#if (BSP_CFG_RTOS == 2)
        USB_APL_RCV_MSG(USB_APL_MBX, (usb_msg_t **)&p_mess);
        usb_event = *p_mess;
        /* Analyzing the received message */
        switch (usb_event.event)
#else   /* (BSP_CFG_RTOS == 2) */
        R_USB_EventGet(&event_info, &event);

        switch (event)
#endif  /* (BSP_CFG_RTOS == 2) */
        {
            case USB_STATUS_CONFIGURED :
                configured_flag = 1U;
                APP_PRINT("[PASS] USB PMSC configured by host.\r\n");
                APP_PRINT("[PASS] RAM disk is available to the host as USB mass storage.\r\n");
                break;
            case USB_STATUS_SUSPEND :
            case USB_STATUS_DETACH :
                configured_flag = 0U;

                if (USB_STATUS_SUSPEND == event)
                {
                    APP_PRINT("[INFO] USB PMSC suspended by host.\r\n");
                }
                else
                {
                    APP_PRINT("[INFO] USB PMSC detached from host.\r\n");
                }

#if USB_SUPPORT_LPW == USB_APL_ENABLE
#endif /* USB_SUPPORT_LPW == USB_APL_ENABLE */
                break;
            default :
                break;
        }
    }
} /* End of function main_task() */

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

#endif /* (BSP_CFG_RTOS == 2) */

#endif /* USB_CFG_PMSC_USE */

/***********************************************************************************************************************
End of file
 **********************************************************************************************************************/
