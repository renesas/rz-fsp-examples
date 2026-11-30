/***********************************************************************************************************************
 * File Name    : freertos_usr_func.c
 * Description  : Contains FreeRTOS user-defined functions.
 **********************************************************************************************************************/
/***********************************************************************************************************************
 * Copyright (c) 2026 Renesas Electronics Corporation and/or its affiliates
 *
 * SPDX-License-Identifier: BSD-3-Clause
 **********************************************************************************************************************/

/******************************************************************************
Includes   <System Includes> , "Project Includes"
******************************************************************************/
#include "bsp_api.h"
#include <r_usb_basic_cfg.h>
#include <bsp_cfg.h>

#if (BSP_CFG_RTOS == 2)
#include "../r_usb_basic/src/driver/inc/r_usb_cstd_rtos.h"
#include <r_usb_basic_api.h>

/******************************************************************************
Macro definitions
******************************************************************************/

/******************************************************************************
Typedef definitions
******************************************************************************/
#define USB_VAL_512 (512U)

/******************************************************************************
Private global variables and functions
******************************************************************************/

/************* semaphore initialization *****************/
static QueueHandle_t g_apl_mbx_hdl;

/******************************************************************************
Exported global variables (to be accessed by other files)
******************************************************************************/
QueueHandle_t * g_apl_mbx_table[] =
{
    &g_apl_mbx_hdl,
};

/******************************************************************************
Exported global functions (to be accessed by other files)
******************************************************************************/

/* FreeRTOS's system timer. */
void vApplicationSetupTimerInterrupt (void);

/* Hook functions used by FreeRTOS. */
void vAssertCalled (void);
void vApplicationIdleHook (void);
void vApplicationTickHook (void);

/* FreeRTOS's processing before start the kernel. */
void usb_create_apl_task (void);

TaskHandle_t    taskMain_hdl;
#if defined(USB_CFG_HMSC_USE)
TaskHandle_t    readtask_hdl;
#endif /* defined(USB_CFG_HMSC_USE) */
/* Main task. */
extern void main_task (void * pvParameters);

#if defined(USB_CFG_HMSC_USE)
extern void file_read_task(void *pvParameters);
#endif /* defined(USB_CFG_HMSC_USE) */

/******************************************************************************
* Function Name: vAssertCalled
* Description  : This function is used to validate the input parameters.
* Arguments    : None.
* Return Value : None.
******************************************************************************/
void vAssertCalled(void)
{
    volatile unsigned long ul = 0;

    taskENTER_CRITICAL();
    {
        /* Use the debugger to set ul to a non-zero value in order to step out
        of this function to determine why it was called. */
        while (0 == ul)
        {
            portNOP();
        }
    }
    taskEXIT_CRITICAL();

} /* End of function vAssertCalled() */

/******************************************************************************
* Function Name: vApplicationIdleHook
* Description  : This function will be called on each cycle of the idle task.
*                NOTE: vApplicationIdleHook() MUST NOT CALL A FUNCTION
*                      THAT MIGHT BLOCK UNDER ANY CIRCUMSTANCES.
* Arguments    : None.
* Return Value : None.
******************************************************************************/
#if false
void vApplicationIdleHook(void)
{
    /* Implement user-code for user own purpose. */
    ;
} /* End of function vApplicationIdleHook() */
#endif

/******************************************************************************
* Function Name: vApplicationTickHook
* Description  : This function will be called every tick interrupt.
*                NOTE: vApplicationTickHook() EXECUTES FROM WITHIN AN ISR,
*                      SO MUST BE VERY SHORT AND NOT USE MUCH STACK.
*                      IN ADDITION, NOT CALL ANY APIs WITHOUT "FromISR" OR
*                      "FROM_ISR" AT THE END.
* Arguments    : None.
* Return Value : None.
******************************************************************************/
void vApplicationTickHook(void)
{
    /* Implement user-code for user own purpose. */
    ;
} /* End of function vApplicationTickHook() */


/******************************************************************************
 * Function Name: usb_create_apl_task
 * Description  : Create a main task, FreeRTOS's objects (e.g. mailbox, task,
 *              : semaphore, mutex...) if required.
 * Arguments    : None.
 * Return Value : None.
 *****************************************************************************/
void usb_create_apl_task(void)
{
    BaseType_t ret;


    /************** semaphore creation ***********************/



    /************** mutex creation ***************************/


    /************** queues creation **************************/


    /************** event groups creation ********************/


    /************** mailbox creation *************************/
    g_apl_mbx_hdl = xQueueCreate(QUEUE_SIZE, sizeof(void *));
    if (NULL == g_apl_mbx_hdl)
    {
        while (1)
        {
            /* Failed! The mailbox for the application can not be created. */
            ;
        }
    }

    /************** memory pool creation *********************/

#if 1
    /************** task creation ****************************/
    /* Main task. */
    ret = xTaskCreate(main_task, "MAIN_TASK", USB_VAL_512, NULL, 4, &taskMain_hdl);
    if (pdPASS != ret)
    {
        while (1)
        {
            /* Failed! Task can not be created. */
            ;
        }
    }
#endif

#if defined(USB_CFG_HMSC_USE)
    /************** task creation ****************************/
    /* file read task. */
    ret = xTaskCreate(file_read_task, "FILE_READ", USB_VAL_512, NULL, 2, &readtask_hdl);
    if (pdPASS != ret)
    {
        while(1)
        {
            /* Failed! Task can not be created. */
        }
    }

    /************** task creation ****************************/

#endif /* defined(USB_CFG_HMSC_USE) */
} /* End of function usb_create_apl_task() */

#endif /* (BSP_CFG_RTOS == 2) */
