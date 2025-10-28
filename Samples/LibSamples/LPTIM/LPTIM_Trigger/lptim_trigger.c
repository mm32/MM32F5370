/***********************************************************************************************************************
    @file    lptim_trigger.c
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
#define _LPTIM_TRIGGER_C_

/* Files include */
#include <stdio.h>
#include "platform.h"
#include "lptim_trigger.h"

/**
  * @addtogroup MM32F5370_LibSamples
  * @{
  */

/**
  * @addtogroup LPTIM
  * @{
  */

/**
  * @addtogroup LPTIM_Trigger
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
void LPTIM_Configure(void)
{
    GPIO_InitTypeDef            GPIO_InitStruct;
    NVIC_InitTypeDef            NVIC_InitStruct;
    LPTIM_TimeBaseInit_TypeDef  LPTIM_TimeBaseStruct;

    RCC_ClocksTypeDef RCC_Clocks;
    RCC_GetClocksFreq(&RCC_Clocks);

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_LPTIM, ENABLE);

    LPTIM_TimeBaseStructInit(&LPTIM_TimeBaseStruct);
    LPTIM_TimeBaseStruct.ClockSource    = LPTIM_CLK_PCLK;
    LPTIM_TimeBaseStruct.CountMode      = LPTIM_CNT_Continuous;
    LPTIM_TimeBaseStruct.WorkMode       = LPTIM_MODE_TrigCNT;
    LPTIM_TimeBaseStruct.Waveform       = LPTIM_Waveform_CycleSquare;
    LPTIM_TimeBaseStruct.Polarity       = LPTIM_Positive_Wave;
    LPTIM_TimeBaseStruct.ClockDivision  = LPTIM_CLK_Div1;

    if (LPTIM_CLK_LSE == LPTIM_TimeBaseStruct.ClockSource)
    {
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWRDBG | RCC_APB1Periph_BKP, ENABLE);
        PWR_BackupAccessCmd(ENABLE);

        RCC_LSEConfig(RCC_LSE_ON);

        while (RESET == RCC_GetFlagStatus(RCC_FLAG_LSERDY))
        {
            __NOP();
        }

        LPTIM_SetCompare(LPTIM, (LSE_VALUE / 10000) / 2 - 1);
        LPTIM_SetTarget(LPTIM, (LSE_VALUE / 10000) - 1);
    }
    else if (LPTIM_CLK_LSI == LPTIM_TimeBaseStruct.ClockSource)
    {
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWRDBG | RCC_APB1Periph_BKP, ENABLE);
        PWR_BackupAccessCmd(ENABLE);

        RCC_LSICmd(ENABLE);

        while (RESET == RCC_GetFlagStatus(RCC_FLAG_LSIRDY))
        {
            __NOP();
        }

        LPTIM_SetCompare(LPTIM, (LSI_VALUE / 10000) / 2 - 1);
        LPTIM_SetTarget(LPTIM, (LSI_VALUE / 10000) - 1);
    }
    else
    {
        LPTIM_SetCompare(LPTIM, (RCC_Clocks.PCLK2_Frequency / 10000) / 2 - 1);
        LPTIM_SetTarget(LPTIM, (RCC_Clocks.PCLK2_Frequency / 10000) - 1);
    }

    LPTIM_TimeBaseInit(LPTIM, &LPTIM_TimeBaseStruct);

    LPTIM_ExternalTrigSourceConfig(LPTIM, LPTIM_Trig_ExternalPIN, LPTIM_TrigEdge_DownEdge);

    LPTIM_ITConfig(LPTIM, LPTIM_IT_TRIGIE, ENABLE);

    NVIC_InitStruct.NVIC_IRQChannel = LPTIM_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);

    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOB, ENABLE);

    GPIO_PinAFConfig(GPIOB, GPIO_PinSource11, GPIO_AF_12);

    GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_11;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_High;
    GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_IPU;
    GPIO_Init(GPIOB, &GPIO_InitStruct);

    LPTIM_Cmd(LPTIM, ENABLE);
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void LPTIM_Trigger_Sample(void)
{
    printf("\r\nTest %s", __FUNCTION__);

    LPTIM_InterruptFlag = 0;

    LPTIM_Configure();

    printf("\r\nShort PB11(LPTIM_TRIGGER) and PE1(K4), press K4 to trigger LPTIM.");

    while (1)
    {
        if (1 == LPTIM_InterruptFlag)
        {
            LPTIM_InterruptFlag = 0;

            PLATFORM_LED_Toggle(LED4);

            printf("\r\nLPTIM Counter : %d", LPTIM_GetCounter(LPTIM));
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

