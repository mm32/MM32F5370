/***********************************************************************************************************************
    @file    bkp_tamperdetection.c
    @author  FAE Team
    @date    31-Jul-2024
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
#define _BKP_TAMPERDETECTION_C_

/* Files include */
#include <stdio.h>
#include "platform.h"
#include "bkp_tamperdetection.h"

/**
  * @addtogroup MM32F5370_LibSamples
  * @{
  */

/**
  * @addtogroup BKP
  * @{
  */

/**
  * @addtogroup BKP_TamperDetection
  * @{
  */

/* Private typedef ****************************************************************************************************/

/* Private define *****************************************************************************************************/

/* Private macro ******************************************************************************************************/

/* Private variables **************************************************************************************************/

/* Private functions **************************************************************************************************/

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void BKP_Configure(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    NVIC_InitTypeDef NVIC_InitStruct;

    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOC, ENABLE);

    GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.GPIO_Pin  = GPIO_Pin_13;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(GPIOC, &GPIO_InitStruct);

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_BKP, ENABLE);

    PWR_BackupAccessCmd(ENABLE);

    BKP_TamperPinCmd(DISABLE);
    BKP_ClearFlag();

    if (BKP_ReadBackupRegister(BKP_DR1) != 0x5A5A)
    {
        printf("\r\nInit BKP_DR1...");

        BKP_WriteBackupRegister(BKP_DR1, 0x5A5A);

        printf("0x%04X", BKP_ReadBackupRegister(BKP_DR1));
    }

    BKP_TamperPinLevelConfig(BKP_TamperPinLevel_Low);
    BKP_ITConfig(ENABLE);
    BKP_TamperPinCmd(ENABLE);

    NVIC_InitStruct.NVIC_IRQChannel = BKP_TAMPER_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void BKP_TamperDetection_Sample(void)
{
    uint16_t Value = 0;

    printf("\r\nTest %s", __FUNCTION__);

    BKP_Configure();

    printf("\r\nPress K1 for test...");

    while (1)
    {
        if (BKP_TAMPER_InterruptFlag == 1)
        {
            BKP_TAMPER_InterruptFlag = 0;

            BKP_TamperPinCmd(DISABLE);
            BKP_ClearFlag();

            printf("\r\nRead BKP_DR1 after BKP_TAMPER_IRQ: 0x%04X", BKP_ReadBackupRegister(BKP_DR1));

            printf("\r\nWrite BKP_DR1 New Value...");

            BKP_WriteBackupRegister(BKP_DR1, Value++);

            printf("0x%04X", BKP_ReadBackupRegister(BKP_DR1));

            BKP_TamperPinCmd(ENABLE);
        }

        PLATFORM_LED_Toggle(LED1);
        PLATFORM_DelayMS(100);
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

