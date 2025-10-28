/***********************************************************************************************************************
    @file    tinyusb_device_uac2.c
    @author  FD Team
    @date    15-March-2024
    @brief   THIS FILE PROVIDES ALL THE SYSTEM FUNCTIONS.
  **********************************************************************************************************************
    @attention

    <h2><center>&copy; Copyright(c) <2023> <MindMotion></center></h2>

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
#define _TINYUSB_DEVICE_UAC2_C_

/* Files include */
#include <stdio.h>
#include "platform.h"
#include "tinyusb_device_uac2.h"

#include "bsp/board_api.h"
#include "tusb.h"
#include "common.h"

/**
  * @addtogroup MM32F5370_TinyUSB
  * @{
  */

/**
  * @addtogroup TinyUSB_Device
  * @{
  */

/**
  * @addtogroup TinyUSB_Device_UAC2
  * @{
  */

/* Private typedef ****************************************************************************************************/

/* Private define *****************************************************************************************************/

/* Private macro ******************************************************************************************************/

/* Private variables **************************************************************************************************/
static uint32_t blink_interval_ms;
/* Private functions **************************************************************************************************/
void led_blinking_task(void);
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
  * @brief  TinyUSB Device UAC2 Sample
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void TinyUSB_Device_UAC2_Sample(void)
{
    printf("\r\nTest %s", __FUNCTION__);

    TinyUSB_Device_Configure();

    while (1)
    {
        tud_task(); // TinyUSB device task
    }
}

/***********************************************************************************************************************
  * @brief  tud mount cb.
  * @note   Invoked when device is mounted
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void tud_mount_cb(void)
{
  blink_interval_ms = BLINK_MOUNTED;
}

/***********************************************************************************************************************
  * @brief  tud umount cb.
  * @note   Invoked when device is unmounted
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void tud_umount_cb(void)
{
  blink_interval_ms = BLINK_NOT_MOUNTED;
}

/***********************************************************************************************************************
  * @brief  tud suspend cb.
  * @note   Invoked when usb bus is suspended
  * @param  remote_wakeup_en : if host allow us  to perform remote wakeup
  *         Within 7ms, device must draw an average of current less than 2.5 mA from bus
  * @retval none
  *********************************************************************************************************************/
void tud_suspend_cb(bool remote_wakeup_en)
{
  (void)remote_wakeup_en;
  blink_interval_ms = BLINK_SUSPENDED;
}

/***********************************************************************************************************************
  * @brief  tud resume cb.
  * @note   Invoked when usb bus is resumed
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void tud_resume_cb(void)
{
  blink_interval_ms = BLINK_MOUNTED;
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
