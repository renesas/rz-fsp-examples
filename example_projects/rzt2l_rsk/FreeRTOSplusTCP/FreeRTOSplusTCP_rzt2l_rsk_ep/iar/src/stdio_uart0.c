/***********************************************************************************************************************
 * File Name    : stdio_uart0.c
 * Description  : stdio UART bridge. FreeRTOS TX-complete wait uses a binary semaphore.
 *                IAR __write uses a line buffer (flush on newline or when full).
 **********************************************************************************************************************/
/***********************************************************************************************************************
* Copyright (c) 2024 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
***********************************************************************************************************************/

/******************************************************************************
 Includes   <System Includes> , "Project Includes"
 ******************************************************************************/

#include <string.h>
#include <stdio.h>
#if !defined(__ICCARM__)
#include <fcntl.h>
#else
#include <LowLevelIOInterface.h>
#endif

#include "bsp_api.h"
#include "hal_data.h"
/*  #include "r_os_abstraction_api.h"  */
#if (BSP_CFG_RTOS == 2)
#include "FreeRTOS.h"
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

void app_read(unsigned char* p_data);
int app_check_data(void);
/******************************************************************************
 Imported global variables and functions (from other files)
 ******************************************************************************/
static uint32_t stdio_initialized = 0;
#if (BSP_CFG_RTOS == 2)
static SemaphoreHandle_t  printf_semaphore = NULL; /* mutual exclusion */
static SemaphoreHandle_t  printf_tx_done = NULL;   /* TX complete wait (created empty) */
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
        printf_tx_done = xSemaphoreCreateBinary();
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
    /* Discard any stale TX-complete token before starting a new transfer. */
    (void)xSemaphoreTake(printf_tx_done, 0);
#else
    wait_tx = 0;
#endif
    ret = g_uart0.p_api->write(g_uart0.p_ctrl, pbyBuffer, uiCount);
    if (FSP_SUCCESS != ret)
    {
#if (BSP_CFG_RTOS == 2)
        xSemaphoreGive(printf_semaphore);
#endif
        return ret;
    }
#if (BSP_CFG_RTOS == 2)
    xSemaphoreTake(printf_tx_done, portMAX_DELAY);
    xSemaphoreGive(printf_semaphore);
#else
    while(wait_tx == 0);
#endif
    /* IAR __write / syscalls expect 0 = bytes not written on success. */
    return 0;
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
            BaseType_t xHigherPriorityTaskWoken = pdFALSE;

            (void)xSemaphoreGiveFromISR(printf_tx_done, &xHigherPriorityTaskWoken);
            portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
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

int app_check_data(void)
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
/***********************************************************************************************************************
 End  Of File
 **********************************************************************************************************************/

#if defined(__ICCARM__)
/* EWARM migration: IAR DLIB standard I/O hooks.
 * Line-buffer in __write (IAR DLIB may lack setvbuf/stdout). Flush on '\n' or full. */
size_t __write(int handle, const unsigned char * buffer, size_t size)
{
    static unsigned char line_buf[256];
    static size_t        line_len = 0U;
    size_t               i;

    if (NULL == buffer)
    {
        /* IAR may call with NULL to flush; drain any pending bytes. */
        if ((0U != line_len) &&
            ((_LLIO_STDOUT == handle) || (_LLIO_STDERR == handle)))
        {
            if (0 != stdio_write(line_buf, (uint32_t) line_len))
            {
                return _LLIO_ERROR;
            }
            line_len = 0U;
        }
        return 0U;
    }

    if ((_LLIO_STDOUT != handle) && (_LLIO_STDERR != handle))
    {
        return _LLIO_ERROR;
    }

    for (i = 0U; i < size; i++)
    {
        line_buf[line_len++] = buffer[i];

        if (('\n' == buffer[i]) || (line_len >= sizeof(line_buf)))
        {
            if (0 != stdio_write(line_buf, (uint32_t) line_len))
            {
                return _LLIO_ERROR;
            }
            line_len = 0U;
        }
    }

    return size;
}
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
