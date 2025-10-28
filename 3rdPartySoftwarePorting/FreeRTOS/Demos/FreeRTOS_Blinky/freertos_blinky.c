/***********************************************************************************************************************
    @file    freertos_blinky.c
    @author  FD Team
    @date    31-Aug-2023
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
#define _FREERTOS_BLINKY_C_

/* Files include */
#include "freertos_blinky.h"
#include "task.h"
#include "stdio.h"

/**
  * @addtogroup MM32F5370_FreeRTOS
  * @{
  */

/**
  * @addtogroup FreeRTOS
  * @{
  */

/**
  * @addtogroup FreeRTOS_Blinky
  * @{
  */

/* Private typedef ****************************************************************************************************/

/* Private define *****************************************************************************************************/

/* Private macro ******************************************************************************************************/

/* Private variables **************************************************************************************************/

/* Private functions **************************************************************************************************/

/***********************************************************************************************************************
  * @brief  LED1_Blinky_Task
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void LED1_Blinky_Task(void * pvParameters)
{
    (void)pvParameters;

    while(1)
    {
        PLATFORM_LED_Toggle(LED1);
        PLATFORM_DelayMS(200);
    }
}

/***********************************************************************************************************************
  * @brief  LED2_Blinky_Task
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void LED2_Blinky_Task(void * pvParameters)
{
    (void)pvParameters;

    while(1)
    {
        PLATFORM_LED_Toggle(LED2);
        PLATFORM_DelayMS(500);
    }
}

/***********************************************************************************************************************
  * @brief  FreeRTOS Blinky Sample.
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void FreeRTOS_Blinky_Sample(void)
{
    printf("\r\nTest %s", __FUNCTION__);

    xTaskCreate(LED1_Blinky_Task, "LED1_Blinky_Task", 128, NULL, 3, NULL);
    xTaskCreate(LED2_Blinky_Task, "LED2_Blinky_Task", 128, NULL, 3, NULL);

    vTaskStartScheduler();

    while (1)
    {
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

