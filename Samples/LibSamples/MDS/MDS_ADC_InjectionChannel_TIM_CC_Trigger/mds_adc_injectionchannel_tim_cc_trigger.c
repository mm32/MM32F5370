/***********************************************************************************************************************
    @file    mds_adc_injectionchannel_tim_cc_trigger.c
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
#define _MDS_ADC_INJECTIONCHANNEL_TIM_CC_TRIGGER_C_

/* Files include */
#include <stdio.h>
#include "platform.h"
#include "mds_adc_injectionchannel_tim_cc_trigger.h"

/**
  * @addtogroup MM32F5370_LibSamples
  * @{
  */

/**
  * @addtogroup MDS
  * @{
  */

/**
  * @addtogroup MDS_ADC_InjectionChannel_TIM_CC_Trigger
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
void MDS_Configure(void)
{
    ADC_InitTypeDef           ADC_InitStruct;
    GPIO_InitTypeDef          GPIO_InitStruct;
    MDS_TriggerNotCLU_TypeDef MDS_TriggerNotCLU;
    TIM_TimeBaseInitTypeDef   TIM_TimeBaseInitStruct;
    TIM_OCInitTypeDef         TIM_OCInitStruct;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);

    ADC_CalibrationConfig(ADC1, 0x1FE);

    ADC_StructInit(&ADC_InitStruct);
    ADC_InitStruct.ADC_Resolution = ADC_Resolution_12b;
    ADC_InitStruct.ADC_Prescaler  = ADC_Prescaler_16;
    ADC_InitStruct.ADC_Mode       = ADC_Mode_Scan;
    ADC_InitStruct.ADC_DataAlign  = ADC_DataAlign_Right;
    ADC_Init(ADC1, &ADC_InitStruct);

    ADC_SampleTimeConfig(ADC1, ADC_Channel_4, ADC_SampleTime_240_5);
    ADC_SampleTimeConfig(ADC1, ADC_Channel_5, ADC_SampleTime_240_5);

    ADC_InjectedChannelNumCfg(ADC1, 1);
    ADC_InjectedChannelSelect(ADC1, ADC_InjectedChannel_0, ADC_Channel_4);
    ADC_InjectedChannelSelect(ADC1, ADC_InjectedChannel_1, ADC_Channel_5);
    ADC_InjectedConvCmd(ADC1, ENABLE);

    ADC_InjectedExternalTrigSourceConfig(ADC1, ADC_InjectedExtTrig_Edge_Up, ADC_InjectedExtTrig_Shift_16);
    ADC_InjectedExternalTrigConvCmd(ADC1, ENABLE);

    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOA, ENABLE);

    /* PA4(POT1) PA5(POT2) */
    GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_4 | GPIO_Pin_5;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_High;
    GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_AIN;
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    ADC_Cmd(ADC1, ENABLE);

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_MDS, ENABLE);

    MDS_TriggerNotCluStructInit(&MDS_TriggerNotCLU);
    MDS_TriggerNotCLU.MDS_Channel     = MDS_TriggerOutput_ADC1_INJ_TRIGGER;
    MDS_TriggerNotCLU.MDS_InputEdge   = MDS_InputEdge_Both;
    MDS_TriggerNotCLU.MDS_InputSource = MDS_TriggerSource_TIM1_CC1;
    MDS_TriggerNotCluInit(&MDS_TriggerNotCLU);

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);

    TIM_TimeBaseStructInit(&TIM_TimeBaseInitStruct);
    TIM_TimeBaseInitStruct.TIM_Prescaler         = TIM_GetTIMxClock(TIM1) / 10000 - 1;
    TIM_TimeBaseInitStruct.TIM_CounterMode       = TIM_CounterMode_Up;
    TIM_TimeBaseInitStruct.TIM_Period            = 10000 - 1;
    TIM_TimeBaseInitStruct.TIM_ClockDivision     = TIM_CKD_Div1;
    TIM_TimeBaseInitStruct.TIM_RepetitionCounter = 0x00;
    TIM_TimeBaseInit(TIM1, &TIM_TimeBaseInitStruct);

    TIM_ARRPreloadConfig(TIM1, ENABLE);

    TIM_OCStructInit(&TIM_OCInitStruct);
    TIM_OCInitStruct.TIM_OCMode       = TIM_OCMode_PWM1;
    TIM_OCInitStruct.TIM_OutputState  = TIM_OutputState_Enable;
    TIM_OCInitStruct.TIM_Pulse        = 5000 - 1;
    TIM_OCInitStruct.TIM_OCPolarity   = TIM_OCPolarity_Low;
    TIM_OCInitStruct.TIM_OCIdleState  = TIM_OCIdleState_Reset;
    TIM_OC1Init(TIM1, &TIM_OCInitStruct);

    TIM_OC1PreloadConfig(TIM1, TIM_OCPreload_Enable);

    TIM_Cmd(TIM1, ENABLE);
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void MDS_ADC_InjectionChannel_TIM_CC_Trigger_Sample(void)
{
    float RVxVoltage[2];

    printf("\r\nTest %s", __FUNCTION__);

    MDS_Configure();

    while (1)
    {
        while (RESET == ADC_GetFlagStatus(ADC1, ADC_FLAG_INJEOS))
        {
        }

        ADC_ClearFlag(ADC1, ADC_FLAG_INJEOS);

        RVxVoltage[0] = (float)ADC_GetInjectedChannelConvertedValue(ADC1, ADC_InjectedChannel_0) * (float)3.3 / (float)4096.0;
        RVxVoltage[1] = (float)ADC_GetInjectedChannelConvertedValue(ADC1, ADC_InjectedChannel_1) * (float)3.3 / (float)4096.0;

        printf("\r\nRV1 Voltage = %0.2f  \tRV2 Voltage = %0.2f", RVxVoltage[0], RVxVoltage[1]);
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

