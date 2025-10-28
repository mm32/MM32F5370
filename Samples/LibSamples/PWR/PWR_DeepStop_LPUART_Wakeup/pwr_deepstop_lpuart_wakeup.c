/***********************************************************************************************************************
    @file    pwr_deepstop_lpuart_wakeup.c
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
#define _PWR_DEEPSTOP_LPUART_WAKEUP_C_

/* Files include */
#include <stdio.h>
#include "platform.h"
#include "pwr_deepstop_lpuart_wakeup.h"

/**
  * @addtogroup MM32F5370_LibSamples
  * @{
  */

/**
  * @addtogroup PWR
  * @{
  */

/**
  * @addtogroup PWR_DeepStop_LPUART_Wakeup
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
void PWR_GPIO_Configure(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;

    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOA, ENABLE);
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOB, ENABLE);
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOC, ENABLE);
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOD, ENABLE);
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOH, ENABLE);
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOI, ENABLE);

    GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.GPIO_Pin  = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3 |
                                GPIO_Pin_4 | GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7 |
                                GPIO_Pin_8 | GPIO_Pin_9 | GPIO_Pin_10 | GPIO_Pin_11 |
                                GPIO_Pin_12 | GPIO_Pin_15;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AIN;
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.GPIO_Pin  = GPIO_Pin_All;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AIN;
    GPIO_Init(GPIOB, &GPIO_InitStruct);
    GPIO_Init(GPIOC, &GPIO_InitStruct);
    GPIO_Init(GPIOD, &GPIO_InitStruct);
    GPIO_Init(GPIOH, &GPIO_InitStruct);
    GPIO_Init(GPIOI, &GPIO_InitStruct);
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void LPUART_AutoCalcBR_MCTL(uint32_t Clock, uint32_t Baudrate, uint16_t *BR, uint16_t *MCTL)
{
    uint8_t  i = 0;
    uint32_t S[13], N[13];
    uint32_t MIN = 0, MODU = 0;

    printf("\r\nFuclk : %dHz", Clock);
    printf("\r\nFbsp  : %dbps", Baudrate);

    for (i = 0; i < 13; i++)
    {
        S[i] = 0;
        N[i] = 0;
    }

    for (i = 1; i < 13; i++)
    {
        S[i] = (uint32_t)((Clock * i / (Baudrate / 10) + 5) / 10);
        N[i] = S[i] - S[i - 1];
    }

    MIN = N[1];

    for (i = 2; i < 13; i++)
    {
        if (MIN > N[i])
        {
            MIN = N[i];
        }
    }

    *BR = MIN - 1;

    for (i = 1; i < 13; i++)
    {
        if (N[i] - *BR - 1)
        {
            MODU |= (1 << i);
        }
    }

    *MCTL = MODU >> 1;
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void PWR_LPUART_Configure(void)
{
    GPIO_InitTypeDef   GPIO_InitStruct;
    EXTI_InitTypeDef   EXTI_InitStruct;
    LPUART_InitTypeDef LPUART_InitStruct;
    NVIC_InitTypeDef   NVIC_InitStruct;

    uint16_t BR = 0, MCTL = 0;

    RCC_ClocksTypeDef RCC_Clocks;
    RCC_GetClocksFreq(&RCC_Clocks);

    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOD, ENABLE);

    GPIO_PinAFConfig(GPIOD, GPIO_PinSource0, GPIO_AF_13);
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource1, GPIO_AF_13);

    GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_0;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_High;
    GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOD, &GPIO_InitStruct);

    GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_1;
    GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_IPU;
    GPIO_Init(GPIOD, &GPIO_InitStruct);

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_LPUART, ENABLE);

    LPUART_StructInit(&LPUART_InitStruct);
    LPUART_InitStruct.LPUART_BaudRate    = LPUART_Baudrate_9600;
    LPUART_InitStruct.LPUART_WordLength  = LPUART_WordLength_8b;
    LPUART_InitStruct.LPUART_StopBits    = LPUART_StopBits_1;
    LPUART_InitStruct.LPUART_Parity      = LPUART_Parity_No;
    LPUART_InitStruct.LPUART_ClockSource = LPUART_ClockSource_LSI;
    LPUART_InitStruct.LPUART_MODU        = 0x952;
    LPUART_InitStruct.LPUART_NEDET       = LPUART_NegativeDectect_Use;
    LPUART_InitStruct.LPUART_RecvEvent   = LPUART_RecvEvent_OneByte_Complete;

    if (LPUART_ClockSource_LSE == LPUART_InitStruct.LPUART_ClockSource) /* 32.768kHz */
    {
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWRDBG | RCC_APB1Periph_BKP, ENABLE);
        PWR_BackupAccessCmd(ENABLE);

        RCC_LSEConfig(RCC_LSE_ON);

        while (RESET == RCC_GetFlagStatus(RCC_FLAG_LSERDY))
        {
            __NOP();
        }

        switch (LPUART_InitStruct.LPUART_BaudRate)
        {
            case LPUART_Baudrate_9600:
                LPUART_InitStruct.LPUART_MODU = 0x952;
                break;

            case LPUART_Baudrate_4800:
                LPUART_InitStruct.LPUART_MODU = 0xEFB;
                break;

            case LPUART_Baudrate_2400:
                LPUART_InitStruct.LPUART_MODU = 0x6DB;
                break;

            case LPUART_Baudrate_1200:
                LPUART_InitStruct.LPUART_MODU = 0x492;
                break;

            case LPUART_Baudrate_600:
                LPUART_InitStruct.LPUART_MODU = 0x6D6;
                break;

            case LPUART_Baudrate_300:
                LPUART_InitStruct.LPUART_MODU = 0x842;
                break;

            default:
                printf("\r\nBaudrate not supported!!!");
                break;
        }

        MCTL = LPUART_InitStruct.LPUART_MODU;
    }
    else if (LPUART_ClockSource_LSI == LPUART_InitStruct.LPUART_ClockSource)
    {
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWRDBG | RCC_APB1Periph_BKP, ENABLE);
        PWR_BackupAccessCmd(ENABLE);

        RCC_LSICmd(ENABLE);

        while (RESET == RCC_GetFlagStatus(RCC_FLAG_LSIRDY))
        {
            __NOP();
        }

        LPUART_AutoCalcBR_MCTL(LSI_VALUE, 9600, &BR, &MCTL);
    }
    else if (LPUART_ClockSource_PCLK == LPUART_InitStruct.LPUART_ClockSource)
    {
        LPUART_AutoCalcBR_MCTL(RCC_Clocks.PCLK2_Frequency, 9600, &BR, &MCTL);
    }
    else
    {
    }

    printf("\r\n-->BR   = 0x%x", BR);
    printf("\r\n-->MCTL = 0x%x", MCTL);

    LPUART_Init(LPUART, &LPUART_InitStruct);

    if (LPUART_ClockSource_LSE != LPUART_InitStruct.LPUART_ClockSource)
    {
        if ((0 == BR) || (1 == BR) || (2 == BR))
        {
            printf("\r\nBaudrate not supported!!!");
        }
        else
        {
            MODIFY_REG(LPUART->LPUBAUD, LPUART_LPUBAUD_BR, BR << LPUART_LPUBAUD_BR_Pos);
            MODIFY_REG(LPUART->LPUBAUD, LPUART_LPUBAUD_BAUD_Msk, 0x01U << LPUART_LPUBAUD_BAUD_Pos);
            MODIFY_REG(LPUART->LPUBAUD, LPUART_LPUBAUD_BREN, 0x01U << LPUART_LPUBAUD_BREN_Pos);
            MODIFY_REG(LPUART->MODU, LPUART_MODU_MCTL_Msk, MCTL << LPUART_MODU_MCTL_Pos);
        }
    }

    LPUART_ITConfig(LPUART, LPUART_LPUCON_RXIE, ENABLE);

    EXTI_StructInit(&EXTI_InitStruct);
    EXTI_InitStruct.EXTI_Line    = EXTI_Line23;
    EXTI_InitStruct.EXTI_Mode    = EXTI_Mode_Interrupt;
    EXTI_InitStruct.EXTI_Trigger = EXTI_Trigger_Rising_Falling;
    EXTI_InitStruct.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStruct);

    NVIC_InitStruct.NVIC_IRQChannel = LPUART_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);

    LPUART_Cmd(LPUART, ENABLE);
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void PWR_Pretreatment(void)
{
    printf("\r\n-->Entry deep stop mode");

    PLATFORM_DelayMS(10);

    PWR_GPIO_Configure();

    PWR_LPUART_Configure();
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void PWR_Reinitialize(void)
{
    SystemInit();

    PLATFORM_Init();

    PLATFORM_DelayMS(100);

    printf("\r\n-->Wakeup by LPUART");
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void PWR_DeepStop_LPUART_Wakeup_Sample(void)
{
    uint8_t i = 0;

    printf("\r\nTest %s", __FUNCTION__);

    while (1)
    {
        printf("\r\n-->Running...");

        for (i = 0; i < 20; i++)
        {
            PLATFORM_LED_Toggle(LED1);
            PLATFORM_DelayMS(100);
        }

        PWR_Pretreatment();

        /* Deep Stop Mode */
        RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWRDBG, ENABLE);
        PWR_EnterSTOPMode(PWR_Regulator_LowPower, PWR_STOPEntry_WFI);

        PWR_Reinitialize();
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

