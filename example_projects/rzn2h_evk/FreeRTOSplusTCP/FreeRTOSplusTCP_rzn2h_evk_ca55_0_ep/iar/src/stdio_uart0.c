/***********************************************************************************************************************
 * File Name    : stdio_uart0.c
 * Description  : Contains data structures and functions used in stdio_uart0.c.
 **********************************************************************************************************************/

/***********************************************************************************************************************
* File Name    : stdio_uart0.c
* Description  : Contains data structures and functions used in stdio_uart0.c.
***********************************************************************************************************************/
/***********************************************************************************************************************
* Copyright (c) 2024 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/
/***********************************************************************************************************************
 Includes   <System Includes> , "Project Includes"
 **********************************************************************************************************************/

#include <string.h>
#include <stdio.h>
#if defined(__ICCARM__)
#include <LowLevelIOInterface.h>
#endif
#if !defined(__ICCARM__)
#include <fcntl.h>
#endif
#include <stdarg.h>

#include "bsp_api.h"
#include "hal_data.h"
/*  #include "r_os_abstraction_api.h"  */
#if (BSP_CFG_RTOS == 2)
#include "FreeRTOS.h"
#include "event_groups.h"
#include "semphr.h"
#endif

/******************************************************************************
 Macro Definitions
 ******************************************************************************/
/******************************************************************************
 Private global variables and functions
 ******************************************************************************/
int stdio_open(void);
void stdio_close(void);
int stdio_read(uint8_t *pbyBuffer, uint32_t uiCount);
int stdio_write(const uint8_t * pbyBuffer, uint32_t uiCount);

void app_read (unsigned char* p_data);
int  app_check_data ();
int  app_printf (const char *p_format, ...);
/******************************************************************************
 Imported global variables and functions (from other files)
 ******************************************************************************/
static uint32_t stdio_initialized = 0;
#if (BSP_CFG_RTOS == 2)
static EventGroupHandle_t  printf_event = NULL;
static SemaphoreHandle_t  printf_semaphore = NULL;
#else
static volatile int wait_tx = 0;
#endif
static volatile uint32_t scan_write = 0;
static uint32_t scan_read = 0;
static uint8_t scan_buffer[1024];

char g_buff[1024];   // Stream buff

/**********************************************************************************************************************
 Private global variables and functions
 **********************************************************************************************************************/
/* Dummy driver configuration */

int stdio_open(void)
{
    int ret = 0;
    if (stdio_initialized == 0)
    {
#if (BSP_CFG_RTOS == 2)
        printf_event = xEventGroupCreate();
        printf_semaphore = xSemaphoreCreateBinary();
        xSemaphoreGive(printf_semaphore);
#endif
        scan_write = 0;
        scan_read = 0;
        memset(scan_buffer,0,sizeof(scan_buffer));
        stdio_initialized = 1;
    }
    ret = g_uart0.p_api->open(g_uart0.p_ctrl, g_uart0.p_cfg);
    g_uart0.p_api->read(g_uart0.p_ctrl, &scan_buffer[scan_write], 0);
    return ret;
}

void stdio_close(void)
{
    g_uart0.p_api->close(g_uart0.p_ctrl);
}

int stdio_read(uint8_t *pbyBuffer, uint32_t uiCount)
{
#if 1 /* if you use only getchar for standard input, change 1 -> 0 */
    uint32_t ret = 0;
    uint8_t  current_data;
    if (stdio_initialized == 0)
    {
        stdio_open();
    }

    while(ret < uiCount)
    {
        while(scan_write == scan_read)
        {
#if (BSP_CFG_RTOS == 2)
            vTaskDelay(1);
#else
#endif
        }
        current_data = scan_buffer[scan_read];
        *pbyBuffer = current_data;
        scan_read++;
        pbyBuffer++;
        ret++;
        if( scan_read >= sizeof(scan_buffer) )
        {
            scan_read = 0;
        }
        if( current_data == '\n' )
        {
            break;
        }
        if( current_data == '\r' )
        {
            if( scan_buffer[scan_read] != '\n' )
            {
                break;
            }
        }
    }
    return (int)ret;
#else
    int ret = 0;

    if (stdio_initialized == 0)
    {
        stdio_open();
    }
    while(scan_write == scan_read)
    {
#if (BSP_CFG_RTOS == 2)
        vTaskDelay(1);
#else
#endif
    }

    if( scan_write < scan_read )
    {
        if( scan_read + uiCount < sizeof(scan_buffer) )
        {
            ret = uiCount;
        }
        else
        {
            ret = sizeof(scan_buffer) - scan_read;
        }
    }
    else
    {
        if( scan_read + uiCount < scan_write )
        {
            ret = uiCount;
        }
        else
        {
            ret = scan_write - scan_read;
        }
    }
    memcpy(pbyBuffer,&scan_buffer[scan_read],ret);
    scan_read += ret;
    if( scan_read > sizeof(scan_buffer) )
    {
        scan_read = 0;
    }
    return ret;
#endif
}

int stdio_write(const uint8_t * pbyBuffer, uint32_t uiCount)
{
    int ret;

    if (stdio_initialized == 0)
    {
        stdio_open();
    }
#if (BSP_CFG_RTOS == 2)
    xSemaphoreTake(printf_semaphore,portMAX_DELAY);
#else
    wait_tx = 0;
#endif
    ret = g_uart0.p_api->write(g_uart0.p_ctrl, pbyBuffer, uiCount);
#if (BSP_CFG_RTOS == 2)
    xEventGroupWaitBits(printf_event,1,pdTRUE,pdTRUE,portMAX_DELAY);
    xSemaphoreGive(printf_semaphore);
#else
    while(wait_tx == 0);
#endif
    return ret;
}

void uart0_cb_stdio (uart_callback_args_t * p_args)
{
    if (stdio_initialized == 0)
    {
        stdio_open();
    }
    if(p_args!=NULL)
    {
        if(p_args->event & UART_EVENT_TX_COMPLETE)
        {
#if (BSP_CFG_RTOS == 2)
            BaseType_t xHigherPriorityTaskWoken, xResult;

            /* xHigherPriorityTaskWoken must be initialised to pdFALSE. */
            xHigherPriorityTaskWoken = pdFALSE;

            /* Set bit 0 and bit 4 in xEventGroup. */
            xResult = xEventGroupSetBitsFromISR(
                                  printf_event,   /* The event group being updated. */
                                  1, /* The bits being set. */
                                  &xHigherPriorityTaskWoken );

            /* Was the message posted successfully? */
            if( xResult != pdFAIL )
            {
                /* If xHigherPriorityTaskWoken is now set to pdTRUE then a context
                switch should be requested.  The macro used is port specific and will
                be either portYIELD_FROM_ISR() or portEND_SWITCHING_ISR() - refer to
                the documentation page for the port being used. */
                portYIELD_FROM_ISR( xHigherPriorityTaskWoken );
            }
#else
            wait_tx = 1;
#endif
        }
        if(p_args->event & UART_EVENT_RX_CHAR)
        {
            scan_buffer[scan_write] = (uint8_t)p_args->data;

            if(scan_write < sizeof(scan_buffer))
            {
                scan_write++;
            }
            if (scan_write >= sizeof(scan_buffer))
            {
                scan_write = 0;
            }
        }
    }
}

void app_read(unsigned char* p_data)
{
    if (stdio_initialized == 0)
    {
        stdio_open();
    }
    scanf("%1023s", p_data);
    sscanf(g_buff, "%1023s", p_data);

}

int app_check_data()
{
    if (stdio_initialized == 0)
    {
        stdio_open();
    }
    if (scan_write != scan_read)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

/**********************************************************************************************************************
 * Function Name: app_printf
 * Description  : Format a variable argument list into a temporary buffer and write the formatted data through
 *                stdio_write(). The data length is limited by the internal buffer size (650 bytes). This function
 *                acts similar to printf(), intended for printing logs from multiple threads. The caller must ensure
 *                thread-safe protection around stdio_write() if required.
 * Argument     : p_format   - Pointer to C-style format string
 * Return Value : Number of formatted characters written (or a negative value if formatting fails)
 *********************************************************************************************************************/
int app_printf(const char *p_format, ...)
{
    char    buff[700]; /* Temporary local buffer for formatted output */
    va_list args; /* Argument list handler */

    /* Initialize argument list from format string */
    va_start(args, p_format);

    /* Format output into buffer using safe bounded function */
    int len = vsnprintf(buff, sizeof(buff), p_format, args);

    /* Clean up argument list */
    va_end(args);

    if (len > 0)
    {
        stdio_write((uint8_t*)buff, (uint32_t)len);
    }

    return len;
}
/**********************************************************************************************************************
 End of function app_printf
 *********************************************************************************************************************/

#if defined(__ICCARM__)
/* EWARM migration: IAR DLIB standard I/O hooks. */
/* Write data to the output stream. */
size_t __write(int handle, const unsigned char * buffer, size_t size)
{
    if (NULL == buffer)
    {
        return 0U;
    }

    if ((_LLIO_STDOUT != handle) && (_LLIO_STDERR != handle))
    {
        return _LLIO_ERROR;
    }

    return (0 == stdio_write(buffer, (uint32_t) size)) ? size : _LLIO_ERROR;
}
/* Read data from the input stream. */
size_t __read(int handle, unsigned char * buffer, size_t size)
{
    if (0U == size)
    {
        return 0U;
    }

    if ((_LLIO_STDIN != handle) || (NULL == buffer))
    {
        return _LLIO_ERROR;
    }

    int const bytes_read = stdio_read(buffer, (uint32_t) size);

    return (bytes_read < 0) ? _LLIO_ERROR : (size_t) bytes_read;
}
#endif
/***********************************************************************************************************************
 End  Of File
 **********************************************************************************************************************/
