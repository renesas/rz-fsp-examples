/***********************************************************************************************************************
 * File Name    : r_usb_rtos_apl.h
 * Description  : Realtime OS header file for the application.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

/******************************************************************************
Macro definitions
******************************************************************************/
#define USB_APL_MBX                 (0)

#define USB_APL_OK                  (0)
#define USB_APL_ERROR               (1)

#define USB_APL_SND_MSG(ID, MESS)   (usb_apl_snd_msg((uint8_t)(ID), (usb_msg_t *)(MESS)))
#define USB_APL_RCV_MSG(ID, MESS)   (usb_apl_rec_msg((uint8_t)(ID), (usb_msg_t **)(MESS), (usb_tm_t)(0U)))

/******************************************************************************
Typedef definitions
******************************************************************************/

/******************************************************************************
Exported global variables
******************************************************************************/
extern QueueHandle_t * g_apl_mbx_table[];

/******************************************************************************
Exported global functions (to be accessed by other files)
******************************************************************************/
void main_task (void);
usb_er_t usb_apl_rec_msg (uint8_t id, usb_msg_t ** mess, usb_tm_t tm);
usb_er_t usb_apl_snd_msg (uint8_t id, usb_msg_t * mess);
void usb_apl_callback (usb_event_info_t * p_api_event, usb_hdl_t cur_task, usb_onoff_t usb_state);

/******************************************************************************
 End  Of File
 ******************************************************************************/
