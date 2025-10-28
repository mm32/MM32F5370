/***********************************************************************************************************************
    @file    flexcan_fd_fifo_interrupt.c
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
#define _FLEXCAN_FD_FIFO_INTERRUPT_C_

/* Files include */
#include <stdio.h>
#include "platform.h"
#include "flexcan_fd_fifo_interrupt.h"

/**
  * @addtogroup MM32F5370_LibSamples
  * @{
  */

/**
  * @addtogroup FlexCAN
  * @{
  */

/**
  * @addtogroup FlexCAN_FD_FIFO_Interrupt
  * @{
  */

/* Private typedef ****************************************************************************************************/

/* Private define *****************************************************************************************************/

/* Private macro ******************************************************************************************************/
#define RxFIFO_STD 1

#ifndef RxFIFO_STD
#define RxFIFO_EXT  1
#endif

/* Private variables **************************************************************************************************/
/* Type 0: Standard filter elements, Based on masks and filters */
uint32_t FlexCAN_FDRxFIFO_STD_FilterTable_0[2] =
{
    FLEXCAN_FD_RX_FIFO_STD_FILTER_TYPE_0(0x123, 0, 0x3FF, 0), /* Standard ID = 0x123 */
    FLEXCAN_FD_RX_FIFO_STD_FILTER_TYPE_0(0x345, 0, 0x3FF, 0), /* Standard ID = 0x345 */
};

/* Type 1: Standard filter elements, Based on masks and filters */
uint32_t FlexCAN_FDRxFIFO_STD_FilterTable_1[2] =
{
    FLEXCAN_FD_RX_FIFO_STD_FILTER_TYPE_1(0x156, 0, 0x154, 0), /* 0x154 <= Standard ID <= 0x156 */
    FLEXCAN_FD_RX_FIFO_STD_FILTER_TYPE_1(0x123, 0, 0x088, 0), /* 0x088 <= Standard ID <= 0x123 */
};

/* Type 2: Standard filter elements, Based on masks and filters */
uint32_t FlexCAN_FDRxFIFO_STD_FilterTable_2[2] =
{
    FLEXCAN_FD_RX_FIFO_STD_FILTER_TYPE_2(0x123, 0, 0x256, 0),  /* Standard ID = 0x123,  Standard ID = 0x256 */
    FLEXCAN_FD_RX_FIFO_STD_FILTER_TYPE_2(0x333, 0, 0x212, 0),  /* Standard ID = 0x333,  Standard ID = 0x212 */
};


/* Type 0: Extended filter elements, Based on masks and filters */
uint32_t FlexCAN_FDRxFIFO_EXT_FilterTable_0[2] =
{
    FLEXCAN_FD_RX_FIFO_EXT_FILTER_TYPE_0_0(0x678, 0), 
    FLEXCAN_FD_RX_FIFO_EXT_FILTER_TYPE_0_1(0x3FFFFFFF, 0), /* Standard ID = 0x123 */
};

/* Type 1: Extended filter elements, Based on masks and filters */
uint32_t FlexCAN_FDRxFIFO_EXT_FilterTable_1[2] =
{
    FLEXCAN_FD_RX_FIFO_EXT_FILTER_TYPE_1_0(0x156, 0),
    FLEXCAN_FD_RX_FIFO_EXT_FILTER_TYPE_1_1(0x154, 0), /* 0x154 <= Extended ID <= 0x156 */
};

/* Type 2: Extended filter elements, Based on masks and filters */
uint32_t FlexCAN_FDRxFIFO_EXT_FilterTable_2[2] =
{
    FLEXCAN_FD_RX_FIFO_EXT_FILTER_TYPE_2_0(0x888, 0),  /* Extended ID = 0x888 */
    FLEXCAN_FD_RX_FIFO_EXT_FILTER_TYPE_2_1(0x666, 0),  /* Extended ID = 0x666 */
};

/* Private functions **************************************************************************************************/
/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void FlexCAN_FD_RxFIFO_Handler(void)
{
	uint8_t i = 0;
    uint32_t ID = 0;
    uint8_t  Buffer[64], Length = 0;

    flexcan_fd_frame_t FlexCAN_FD_FrameStruct;

    FLEXCAN_ReadFDRxFifo(FLEXCAN1, 0, &FlexCAN_FD_FrameStruct);

    ID     = FlexCAN_FD_FrameStruct.id;
    Length = FlexCAN_FD_FrameStruct.length;

    for(i = 0; i < 16; i++)
    {        
        Buffer[i*4+0] = (FlexCAN_FD_FrameStruct.dataWord[i] >> 0x18) & 0xFF;
        Buffer[i*4+1] = (FlexCAN_FD_FrameStruct.dataWord[i] >> 0x10) & 0xFF;
        Buffer[i*4+2] = (FlexCAN_FD_FrameStruct.dataWord[i] >> 0x08) & 0xFF;
        Buffer[i*4+3] = (FlexCAN_FD_FrameStruct.dataWord[i] >> 0x00) & 0xFF;
    }

    if (FlexCAN_FD_FrameStruct.format == (uint8_t)Enum_Flexcan_FrameFormatStandard)
    {
        if (FlexCAN_FD_FrameStruct.type == (uint8_t)Enum_Flexcan_FrameTypeData)
        {
            FlexCAN_FD_SendStandardFrameMessage((ID >> FLEXCAN_ERFDID_STD_Pos), Buffer, Length);
        }
    }
    else if (FlexCAN_FD_FrameStruct.format == (uint8_t)Enum_Flexcan_FrameFormatExtend)
    {
        FlexCAN_FD_SendExtendFrameMessage((ID >> FLEXCAN_ERFDID_EXT_Pos), Buffer, Length);
    }
}


/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void FlexCAN_Configure(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    NVIC_InitTypeDef NVIC_InitStruct;

    flexcan_config_t         FlexCAN_ConfigStruct;
    flexcan_fd_rx_fifo_config_t FlexCAN_FD_RxFIFO_ConfigStruct;

    RCC_ClocksTypeDef RCC_Clocks;

    RCC_GetClocksFreq(&RCC_Clocks);

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_FLEXCAN1, ENABLE);
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOD, ENABLE);

    GPIO_PinAFConfig(GPIOD, GPIO_PinSource8, GPIO_AF_25);
    GPIO_PinAFConfig(GPIOD, GPIO_PinSource9, GPIO_AF_25);

    GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_8;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_High;
    GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_FLOATING;
    GPIO_Init(GPIOD, &GPIO_InitStruct);

    GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_9;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_High;
    GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOD, &GPIO_InitStruct);

    NVIC_InitStruct.NVIC_IRQChannel = FLEXCAN1_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);

    FLEXCAN_GetDefaultConfig(&FlexCAN_ConfigStruct);

    FlexCAN_ConfigStruct.baudRate             = 1000000U; /* 1Mbps */
    FlexCAN_ConfigStruct.baudRateFD           = 2000000U; /* 2Mbps */
    FlexCAN_ConfigStruct.clkSrc               = Enum_Flexcan_ClkSrc1;
    FlexCAN_ConfigStruct.enableLoopBack       = false;
    FlexCAN_ConfigStruct.disableSelfReception = true;
    FlexCAN_ConfigStruct.enableIndividMask    = true;
    FLEXCAN_Init(FLEXCAN1, &FlexCAN_ConfigStruct);

    FLEXCAN_EnterFreezeMode(FLEXCAN1);

    FLEXCAN1->MCR   |= 1 << 13;
    FLEXCAN1->CTRL1 &= ~(1 << FLEXCAN_CTRL1_SMP_Pos);

    FLEXCAN_ExitFreezeMode(FLEXCAN1);

#if 1 /* Baudrate calculate by automatically */
    FLEXCAN_FDCalculateImprovedTimingValues(FlexCAN_ConfigStruct.baudRate, FlexCAN_ConfigStruct.baudRateFD,
                                            RCC_Clocks.PCLK1_Frequency, &FlexCAN_ConfigStruct.timingConfig);

#else  /* You can modify the parameters yourself */
    /* FD Normal Rate */
    FlexCAN_ConfigStruct.timingConfig.preDivider = 1;
    FlexCAN_ConfigStruct.timingConfig.propSeg    = 22;
    FlexCAN_ConfigStruct.timingConfig.phaseSeg1  = 11;
    FlexCAN_ConfigStruct.timingConfig.phaseSeg2  = 11;
    FlexCAN_ConfigStruct.timingConfig.rJumpwidth = 9;

    /* FD Data Rate */
    FlexCAN_ConfigStruct.timingConfig.fpreDivider = 1;
    FlexCAN_ConfigStruct.timingConfig.fpropSeg    = 11;
    FlexCAN_ConfigStruct.timingConfig.fphaseSeg1  = 5;
    FlexCAN_ConfigStruct.timingConfig.fphaseSeg2  = 5;
    FlexCAN_ConfigStruct.timingConfig.frJumpwidth = 4;
#endif

    FLEXCAN_FDInit(FLEXCAN1, &FlexCAN_ConfigStruct, FLEXCAN_64BperMB, ENABLE);

    FLEXCAN_FDTxMbConfig(FLEXCAN1, 1, ENABLE);
    FLEXCAN_FDTxMbConfig(FLEXCAN1, 3, ENABLE);

    /* Select one of the above defined arrays containing filter elements. */
    FlexCAN_FD_RxFIFO_ConfigStruct.idFilterTable  = FlexCAN_FDRxFIFO_STD_FilterTable_0;
    //FlexCAN_FD_RxFIFO_ConfigStruct.idFilterTable  = FlexCAN_FDRxFIFO_STD_FilterTable_1;
    //FlexCAN_FD_RxFIFO_ConfigStruct.idFilterTable  = FlexCAN_FDRxFIFO_STD_FilterTable_2;
    //FlexCAN_FD_RxFIFO_ConfigStruct.idFilterTable  = FlexCAN_FDRxFIFO_EXT_FilterTable_0;
    //FlexCAN_FD_RxFIFO_ConfigStruct.idFilterTable  = FlexCAN_FDRxFIFO_EXT_FilterTable_1;
    //FlexCAN_FD_RxFIFO_ConfigStruct.idFilterTable  = FlexCAN_FDRxFIFO_EXT_FilterTable_2;

    FlexCAN_FD_RxFIFO_ConfigStruct.rfWaterline    = 3;
    FlexCAN_FD_RxFIFO_ConfigStruct.idFilterType   = Enum_Flexcan_FD_RxFifoFilterType0;
#ifdef RxFIFO_STD
    FlexCAN_FD_RxFIFO_ConfigStruct.idFilterFormat = Enum_Flexcan_FD_RxFifoFilterFormatSTD;
#else
    FlexCAN_FD_RxFIFO_ConfigStruct.idFilterFormat = Enum_Flexcan_FD_RxFifoFilterFormatEXT;
#endif
    FLEXCAN_FDRxFifoConfig(FLEXCAN1, &FlexCAN_FD_RxFIFO_ConfigStruct, ENABLE);

    FLEXCAN_FDRxFifoITConfig(FLEXCAN1, 
                             (FlexCANFD_RxFifoUsableInterrupt | FlexCANFD_RxFifoWaterlineInterrupt | \
                              FlexCANFD_RxFifoOverflowInterrupt | FlexCANFD_RxFifoUnderflowInterrupt),
                             ENABLE);
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void FlexCAN_FD_SendStandardFrameMessage(uint32_t ID, uint8_t *Buffer, uint8_t Length)
{
	uint8_t i = 0;
    flexcan_fd_frame_t FlexCAN_FD_FrameStruct;

    FlexCAN_FD_FrameStruct.length = Length;
    FlexCAN_FD_FrameStruct.type   = (uint8_t)Enum_Flexcan_FrameTypeData;
    FlexCAN_FD_FrameStruct.format = (uint8_t)Enum_Flexcan_FrameFormatStandard;
    FlexCAN_FD_FrameStruct.brs    = 1;
    FlexCAN_FD_FrameStruct.edl    = 1;
    FlexCAN_FD_FrameStruct.id     = ID;

    for (i = 0; i < 16; i++)
    {
        FlexCAN_FD_FrameStruct.dataWord[i] = Buffer[i * 4] << 24 | Buffer[i * 4 + 1] << 16 | Buffer[i * 4 + 2] << 8 | Buffer[i * 4 + 3];
    }

    FLEXCAN_WriteFDTxMb(FLEXCAN1, 1, &FlexCAN_FD_FrameStruct);
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void FlexCAN_FD_SendExtendFrameMessage(uint32_t ID, uint8_t *Buffer, uint8_t Length)
{
	uint8_t i = 0;
    flexcan_fd_frame_t FlexCAN_FD_FrameStruct;

    FlexCAN_FD_FrameStruct.length = Length;
    FlexCAN_FD_FrameStruct.type   = (uint8_t)Enum_Flexcan_FrameTypeData;
    FlexCAN_FD_FrameStruct.format = (uint8_t)Enum_Flexcan_FrameFormatExtend;
    FlexCAN_FD_FrameStruct.brs    = 1;
    FlexCAN_FD_FrameStruct.edl    = 1;
    FlexCAN_FD_FrameStruct.id     = ID;

    for (i = 0; i < 16; i++)
    {
        FlexCAN_FD_FrameStruct.dataWord[i] = Buffer[i * 4] << 24 | Buffer[i * 4 + 1] << 16 | Buffer[i * 4 + 2] << 8 | Buffer[i * 4 + 3];
    }

    FLEXCAN_WriteFDTxMb(FLEXCAN1, 3, &FlexCAN_FD_FrameStruct);
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void FlexCAN_FD_FIFO_Interrupt_Sample(void)
{
	uint8_t Buffer[64] =
    {
        0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x0A,0x0B,0x0C,0x0D,0x0E,0x0F,0xAA,
        0xAA,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x0A,0x0B,0x0C,0x0D,0x0E,0x0F,0x55,
        0x55,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x0A,0x0B,0x0C,0x0D,0x0E,0x0F,0xAA,
        0xAA,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x0A,0x0B,0x0C,0x0D,0x0E,0x0F,0x88,
    };
	
    printf("\r\nTest %s", __FUNCTION__);

    FlexCAN_Configure();

    while (1)
    {
		FlexCAN_FD_SendStandardFrameMessage(0x214, Buffer, FlexCANFD_TX_64Bytes_DataLen);
		
        PLATFORM_LED_Toggle(LED1);
        PLATFORM_DelayMS(1000);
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

