/***********************************************************************************************************************
    @file    tinyusb_device_dual_cdc.c
    @author  FD Team
    @date    15-March-2024
    @brief   THIS FILE PROVIDES ALL THE SYSTEM FUNCTIONS.
  **********************************************************************************************************************
    @attention

    <h2><center>&copy; Copyright(c) <2024> <MindMotion></center></h2>

      Redistribution and use in source and binary forms, with or without modification, are permitted provided that the
    following conditions are met:
    1. Redistributions of source code must retain the above copyright notice,
       this list of conditions and the following disclaimer.
    2. Redistributions in binary form must reproduce the above copyright notice, this list of conditions and
       the following disclaimer in the documentation and/or other materials provided with the distribution.
    3. Neither the name of the copyright holder nor the names of its contributors may be used to endorse or
       promote products derived from this software without specific prior written permission.

      THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES,
    INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
    DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
    SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
    SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
    WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
    OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
  *********************************************************************************************************************/

/* Define to prevent recursive inclusion */
#define _TINYUSB_DEVICE_DUAL_CDC_C_

/* Files include */
#include <stdio.h>
#include "platform.h"
#include "tinyusb_device_cdc_dual.h"
#include "ctype.h"


/**
  * @addtogroup MM32F5370_TinyUSB
  * @{
  */

/**
  * @addtogroup TinyUSB_Device
  * @{
  */

/**
  * @addtogroup TinyUSB_Device_Dual_CDC
  * @{
  */

/* Private typedef ****************************************************************************************************/

/* Private define *****************************************************************************************************/

/* Private macro ******************************************************************************************************/

/* Private variables **************************************************************************************************/
//------------- prototypes -------------//
static void cdc_task(void);

/* Private functions **************************************************************************************************/
/***********************************************************************************************************************
  * @brief  TinyUSB Device Configure.
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void TinyUSB_Device_Configure(void)
{
    USB_DeviceClockInit();

    // init device stack on configured roothub port
    tud_init(BOARD_TUD_RHPORT);
}

/***********************************************************************************************************************
  * @brief  TinyUSB Device CDC Dual Port Sample.
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void TinyUSB_Device_CDC_Dual_Sample(void)
{
    printf("\r\nTest %s", __FUNCTION__);

    TinyUSB_Device_Configure();

    while (1)
    {
        tud_task(); // tinyusb device task
        cdc_task();
    }
}

/***********************************************************************************************************************
  * @brief Echo to Serial.
  * @note  With Serial0 as all lower case, Serial1 as all upper case
  * @param  itf : Serial index.
  * @param  buf : buf addr
  * @param  count : buf count.
  * @retval none
  *********************************************************************************************************************/
static void echo_serial_port(uint8_t itf, uint8_t buf[], uint32_t count)
{
    uint8_t const case_diff = 'a' - 'A';

    for (uint32_t i = 0; i < count; i++)
    {
        if (itf == 0)
        {
            // echo back 1st port as lower case
            if (isupper(buf[i]))
            {
                buf[i] += case_diff;
            }
        }
        else
        {
            // echo back 2nd port as upper case
            if (islower(buf[i]))
            {
                buf[i] -= case_diff;
            }
        }

        tud_cdc_n_write_char(itf, buf[i]);
    }

    tud_cdc_n_write_flush(itf);
}

/***********************************************************************************************************************
  * @brief TinyUSB Device CDC Task.
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
static void cdc_task(void)
{
    uint8_t itf;

    for (itf = 0; itf < CFG_TUD_CDC; itf++)
    {
        // connected() check for DTR bit
        // Most but not all terminal client set this when making connection
        // if ( tud_cdc_n_connected(itf) )
        {
            if (tud_cdc_n_available(itf))
            {
                uint8_t buf[64];
                uint32_t count = tud_cdc_n_read(itf, buf, sizeof(buf));

                // echo back to both serial ports
                echo_serial_port(0, buf, count);
                echo_serial_port(1, buf, count);
            }
        }
    }
}

/**
  * @}
  */

/**
  * @}
  */

/**
  * @}
  */

/********************************************** (C) Copyright MindMotion **********************************************/
