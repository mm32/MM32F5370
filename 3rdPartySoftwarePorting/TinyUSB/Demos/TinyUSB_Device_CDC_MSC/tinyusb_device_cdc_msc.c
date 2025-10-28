/***********************************************************************************************************************
    @file    tinyusb_device_hid_port.c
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
#define _TINYUSB_DEVICE_HID_COMP_C_

/* Files include */
#include <stdio.h>
#include "platform.h"

#include "bsp/board_api.h"
#include "tinyusb_device_cdc_msc.h"

/**
  * @addtogroup MM32F5370_TinyUSB
  * @{
  */

/**
  * @addtogroup TinyUSB_Device
  * @{
  */

/**
  * @addtogroup TinyUSB_Device_CDC_MSC
  * @{
  */

/* Private typedef ****************************************************************************************************/

/* Private define *****************************************************************************************************/
/* Blink pattern
 * - 250 ms  : device not mounted
 * - 1000 ms : device mounted
 * - 2500 ms : device is suspended
 */
enum  {
  BLINK_NOT_MOUNTED = 250,
  BLINK_MOUNTED = 1000,
  BLINK_SUSPENDED = 2500,
};
/* Private macro ******************************************************************************************************/

/* Private variables **************************************************************************************************/
static uint32_t blink_interval_ms = BLINK_NOT_MOUNTED;

/* Private functions **************************************************************************************************/
void led_blinking_task(void);
void cdc_task(void);

/***********************************************************************************************************************
  * @brief  TinyUSB Device Configure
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
  * @brief  TinyUSB Device HID  Sample
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void TinyUSB_Device_CDC_MSC_Sample(void)
{
    printf("\r\nTest %s", __FUNCTION__);

    TinyUSB_Device_Configure();

    while (1)
    {
        tud_task(); // TinyUSB device task
        led_blinking_task();
        cdc_task();
    }
}


/***********************************************************************************************************************
  * @brief  TinyUSB Mount Callbacks.
  * @note   none
  * @param  dev_addr: device address.
  * @retval none
  *********************************************************************************************************************/
void tud_mount_cb(void)
{
  blink_interval_ms = BLINK_MOUNTED;
}

/***********************************************************************************************************************
  * @brief  TinyUSB Umount Callbacks.
  * @note   none
  * @param  dev_addr: device address.
  * @retval none
  *********************************************************************************************************************/
void tud_umount_cb(void)
{
  blink_interval_ms = BLINK_NOT_MOUNTED;
}

/***********************************************************************************************************************
  * @brief  cdc task.
  * @note   Every 10ms, we will sent 1 report for each HID profile (keyboard, mouse etc ..)
  * @note   tud_hid_report_complete_cb() is used to send the next report after previous one is complete
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void cdc_task(void) {
  // connected() check for DTR bit
  // Most but not all terminal client set this when making connection
  // if ( tud_cdc_connected() )
  {
    // connected and there are data available
    if (tud_cdc_available()) {
      // read data
      char buf[64];
      uint32_t count = tud_cdc_read(buf, sizeof(buf));
      (void) count;

      // Echo back
      // Note: Skip echo by commenting out write() and write_flush()
      // for throughput test e.g
      //    $ dd if=/dev/zero of=/dev/ttyACM0 count=10000
      tud_cdc_write(buf, count);
      tud_cdc_write_flush();
    }
  }
}

/***********************************************************************************************************************
  * @brief  tud_cdc_line_state_cb
  * @note   Invoked when cdc when line state changed e.g connected/disconnected
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void tud_cdc_line_state_cb(uint8_t itf, bool dtr, bool rts) {
  (void) itf;
  (void) rts;

  // TODO set some indicator
  if (dtr) {
    // Terminal connected
  } else {
    // Terminal disconnected
  }
}

/***********************************************************************************************************************
  * @brief  tud_cdc_rx_cb
  * @note   Invoked when CDC interface received data from host
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void tud_cdc_rx_cb(uint8_t itf) {
  (void) itf;
}

/***********************************************************************************************************************
  * @brief  tud hid report complete callback.
  * @note   Invoked when sent REPORT successfully to host
  * @note   Application can use this to send the next report
  * @note   For composite reports, report[0] is report ID
  * @param  instance
  * @param  report
  * @param  len
  * @retval none.
  *********************************************************************************************************************/
void led_blinking_task(void)
{
  static uint32_t start_ms = 0;
  static bool led_state = false;

  // blink is disabled
  if (!blink_interval_ms) return;

  // Blink every interval ms
  if ( board_millis() - start_ms < blink_interval_ms) return; // not enough time
  start_ms += blink_interval_ms;

  board_led_write(led_state);
  led_state = 1 - led_state; // toggle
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
