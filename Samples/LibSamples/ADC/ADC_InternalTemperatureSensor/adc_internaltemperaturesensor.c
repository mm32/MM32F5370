/***********************************************************************************************************************
    @file    adc_internaltemperaturesensor.c
    @author  FAE Team
    @date    12-Oct-2024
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
#define _ADC_INTERNALTEMPERATURESENSOR_C_

/* Files include */
#include <stdio.h>
#include "platform.h"
#include "adc_internaltemperaturesensor.h"

/**
  * @addtogroup MM32F5370_LibSamples
  * @{
  */

/**
  * @addtogroup ADC
  * @{
  */

/**
  * @addtogroup ADC_InternalTemperatureSensor
  * @{
  */

/* Private typedef ****************************************************************************************************/

/* Private define *****************************************************************************************************/
#define  AVG_SLOPE  4.72

/* Private macro ******************************************************************************************************/

/* Private variables **************************************************************************************************/

/* Private functions **************************************************************************************************/

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void ADC_Configure(void)
{
    ADC_InitTypeDef  ADC_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC2, ENABLE);

    ADC_CalibrationConfig(ADC2, 0x1FE);

    ADC_StructInit(&ADC_InitStructure);
    ADC_InitStructure.ADC_Resolution       = ADC_Resolution_12b;
    ADC_InitStructure.ADC_Prescaler        = ADC_Prescaler_16;
    ADC_InitStructure.ADC_Mode             = ADC_Mode_Scan;
    ADC_InitStructure.ADC_DataAlign        = ADC_DataAlign_Right;
    ADC_Init(ADC2, &ADC_InitStructure);

    ADC_SampleTimeConfig(ADC2, ADC_Channel_TempSensor, ADC_SampleTime_240_5);
    ADC_SampleTimeConfig(ADC2, ADC_Channel_VoltReference, ADC_SampleTime_240_5);

    ADC_AnyChannelNumCfg(ADC2, 1);
    ADC_AnyChannelSelect(ADC2, ADC_AnyChannel_0, ADC_Channel_TempSensor);
    ADC_AnyChannelSelect(ADC2, ADC_AnyChannel_1, ADC_Channel_VoltReference);
    ADC_AnyChannelCmd(ADC2, ENABLE);

    ADC_TempSensorCmd(ENABLE);
    ADC_VrefSensorCmd(ENABLE);

    ADC_Cmd(ADC2, ENABLE);
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void ADC_InternalTemperatureSensor_Sample(void)
{
    uint16_t Value;

    float Voltage, Temperature;

    uint16_t OffsetV = (*(volatile uint32_t *)(0x1FFFF7FC) & 0x00000FFF) >> 0x00;
    uint16_t OffsetT = (*(volatile uint32_t *)(0x1FFFF7FC) & 0x0FFF0000) >> 0x10;


    printf("\r\nTest %s, OffsetV : 0x%X, OffsetT : 0x%X", __FUNCTION__, OffsetV, OffsetT);

    ADC_Configure();

    while (1)
    {
        ADC_SoftwareStartConvCmd(ADC2, ENABLE);

        while (RESET == ADC_GetFlagStatus(ADC2, ADC_FLAG_EOS))
        {
        }

        ADC_ClearFlag(ADC2, ADC_FLAG_EOS);

        /* Internal voltage sensor */
        Value = ADC_GetAnyChannelConvertedValue(ADC2, ADC_AnyChannel_1);

        Voltage = (float)(OffsetV) * (float)3.3 / (float)Value;

        /* Internal temperature sensor */
        Value = ADC_GetAnyChannelConvertedValue(ADC2, ADC_AnyChannel_0);

        Temperature = 25 + ((float)Value * (float)Voltage * (float)1000 - (float)OffsetT * (float)3300) / ((float)4096 * (float)AVG_SLOPE);

        printf("\r\nVDD : %0.2f, Temperature : %0.2f", Voltage, Temperature);

        PLATFORM_DelayMS(500);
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

