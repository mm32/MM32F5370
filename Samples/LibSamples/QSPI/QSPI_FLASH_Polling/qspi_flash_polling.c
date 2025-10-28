/***********************************************************************************************************************
    @file    qspi_flash_polling.c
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
#define _QSPI_FLASH_POLLING_C_

/* Files include */
#include <stdio.h>
#include <string.h>
#include "platform.h"
#include "qspi_flash_polling.h"

/**
  * @addtogroup MM32F5370_LibSamples
  * @{
  */

/**
  * @addtogroup QSPI
  * @{
  */

/**
  * @addtogroup QSPI_FLASH_Polling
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
void QSPI_Configure(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    QSPI_InitTypeDef QSPI_InitStruct;

    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOE, ENABLE);

    GPIO_PinAFConfig(GPIOE, GPIO_PinSource10, GPIO_AF_26); /* QSPI_SCK */
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource11, GPIO_AF_10); /* QSPI_NSS */
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource12, GPIO_AF_26); /* QSPI_DA0 */
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource13, GPIO_AF_26); /* QSPI_DA1 */
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource14, GPIO_AF_26); /* QSPI_DA2 */
    GPIO_PinAFConfig(GPIOE, GPIO_PinSource15, GPIO_AF_26); /* QSPI_DA3 */
    
    GPIO_StructInit(&GPIO_InitStruct);
    GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_10 | GPIO_Pin_11 | GPIO_Pin_12 |
                                 GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_High;
    GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOE, &GPIO_InitStruct);

    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_QSPI, ENABLE);

    QSPI_StructInit(&QSPI_InitStruct);
    QSPI_InitStruct.ClockPrescaler   = QSPI_Prescaler_8;
    QSPI_InitStruct.NssHighLevelHold = QSPI_CS_HIGH_TIME_AHB_2;
    QSPI_InitStruct.ModeSelection    = QSPI_MODE_0;
    QSPI_Init(QSPI, &QSPI_InitStruct);
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void QSPI_FLASH_StandardSPI_WriteEnable(void)
{
    QSPI_CommonConfig_TypeDef         QSPI_CommonConfig_Struct;
    QSPI_IndirectExtendConfig_TypeDef QSPI_IndirectExtendConfig_Struct;

    QSPI_CommonConfigStructInit(&QSPI_CommonConfig_Struct);
    QSPI_CommonConfig_Struct.InstructionCode      = 0x06;
    QSPI_CommonConfig_Struct.InstructPhaseMode    = QSPI_InstructPhaseMode_Single;
    QSPI_CommonConfig_Struct.AddressPhaseMode     = QSPI_AddressPhaseMode_None;
    QSPI_CommonConfig_Struct.AddressPhaseSize     = QSPI_AddressPhaseSize_8Bit;
    QSPI_CommonConfig_Struct.AltBytesPhaseMode    = QSPI_AltBytePhaseMode_None;
    QSPI_CommonConfig_Struct.AltBytesPhaseSize    = QSPI_AltBytePhaseSize_8Bit;
    QSPI_CommonConfig_Struct.DataPhaseMode        = QSPI_DataPhaseMode_None;
    QSPI_CommonConfig_Struct.DataPhaseSize        = QSPI_DataPhaseSize_8Bit;
    QSPI_CommonConfig_Struct.RxSampleDelayCycles = QSPI_DelayCycles_0;
    QSPI_CommonConfig_Struct.DummyPhaseCycles     = 0;
    QSPI_CommonConfig_Struct.AltBytesValue        = 0;

    QSPI_IndirectExtendConfig_Struct.address = 0;
    QSPI_IndirectExtendConfig_Struct.length  = 0;
    QSPI_IndirectExtendConfig_Struct.count   = 0;

    QSPI_IndirectInit(QSPI, &QSPI_CommonConfig_Struct, &QSPI_IndirectExtendConfig_Struct, QSPI_IndirectModeAccess_Write);

    while (QSPI_GetFlagStatus(QSPI, QSPI_FLAG_TCF) == RESET)
    {
    }

    QSPI_ClearFlag(QSPI, QSPI_FLAG_TCF);

    QSPI_SetOperationMode(QSPI, QSPI_OperationMode_Inactive);
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void QSPI_FLASH_StandardSPI_WriteDisable(void)
{
    QSPI_CommonConfig_TypeDef         QSPI_CommonConfig_Struct;
    QSPI_IndirectExtendConfig_TypeDef QSPI_IndirectExtendConfig_Struct;

    QSPI_CommonConfigStructInit(&QSPI_CommonConfig_Struct);
    QSPI_CommonConfig_Struct.InstructionCode      = 0x04;
    QSPI_CommonConfig_Struct.InstructPhaseMode    = QSPI_InstructPhaseMode_Single;
    QSPI_CommonConfig_Struct.AddressPhaseMode     = QSPI_AddressPhaseMode_None;
    QSPI_CommonConfig_Struct.AddressPhaseSize     = QSPI_AddressPhaseSize_8Bit;
    QSPI_CommonConfig_Struct.AltBytesPhaseMode    = QSPI_AltBytePhaseMode_None;
    QSPI_CommonConfig_Struct.AltBytesPhaseSize    = QSPI_AltBytePhaseSize_8Bit;
    QSPI_CommonConfig_Struct.DataPhaseMode        = QSPI_DataPhaseMode_None;
    QSPI_CommonConfig_Struct.DataPhaseSize        = QSPI_DataPhaseSize_8Bit;
    QSPI_CommonConfig_Struct.RxSampleDelayCycles = QSPI_DelayCycles_0;
    QSPI_CommonConfig_Struct.DummyPhaseCycles     = 0;
    QSPI_CommonConfig_Struct.AltBytesValue        = 0;

    QSPI_IndirectExtendConfig_Struct.address = 0;
    QSPI_IndirectExtendConfig_Struct.length  = 0;
    QSPI_IndirectExtendConfig_Struct.count   = 0;

    QSPI_IndirectInit(QSPI, &QSPI_CommonConfig_Struct, &QSPI_IndirectExtendConfig_Struct, QSPI_IndirectModeAccess_Write);

    while (QSPI_GetFlagStatus(QSPI, QSPI_FLAG_TCF) == RESET)
    {
    }

    QSPI_ClearFlag(QSPI, QSPI_FLAG_TCF);

    QSPI_SetOperationMode(QSPI, QSPI_OperationMode_Inactive);
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void QSPI_FLASH_StandardSPI_VolatileSRWriteEnable(void)
{
    QSPI_CommonConfig_TypeDef         QSPI_CommonConfig_Struct;
    QSPI_IndirectExtendConfig_TypeDef QSPI_IndirectExtendConfig_Struct;

    QSPI_CommonConfigStructInit(&QSPI_CommonConfig_Struct);
    QSPI_CommonConfig_Struct.InstructionCode      = 0x50;
    QSPI_CommonConfig_Struct.InstructPhaseMode    = QSPI_InstructPhaseMode_Single;
    QSPI_CommonConfig_Struct.AddressPhaseMode     = QSPI_AddressPhaseMode_None;
    QSPI_CommonConfig_Struct.AddressPhaseSize     = QSPI_AddressPhaseSize_8Bit;
    QSPI_CommonConfig_Struct.AltBytesPhaseMode    = QSPI_AltBytePhaseMode_None;
    QSPI_CommonConfig_Struct.AltBytesPhaseSize    = QSPI_AltBytePhaseSize_8Bit;
    QSPI_CommonConfig_Struct.DataPhaseMode        = QSPI_DataPhaseMode_None;
    QSPI_CommonConfig_Struct.DataPhaseSize        = QSPI_DataPhaseSize_8Bit;
    QSPI_CommonConfig_Struct.RxSampleDelayCycles = QSPI_DelayCycles_0;
    QSPI_CommonConfig_Struct.DummyPhaseCycles     = 0;
    QSPI_CommonConfig_Struct.AltBytesValue        = 0;

    QSPI_IndirectExtendConfig_Struct.address = 0;
    QSPI_IndirectExtendConfig_Struct.length  = 0;
    QSPI_IndirectExtendConfig_Struct.count   = 0;

    QSPI_IndirectInit(QSPI, &QSPI_CommonConfig_Struct, &QSPI_IndirectExtendConfig_Struct, QSPI_IndirectModeAccess_Write);

    while (QSPI_GetFlagStatus(QSPI, QSPI_FLAG_TCF) == RESET)
    {
    }

    QSPI_ClearFlag(QSPI, QSPI_FLAG_TCF);

    QSPI_SetOperationMode(QSPI, QSPI_OperationMode_Inactive);
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
uint8_t QSPI_FLASH_StandardSPI_ReadStatusRegister1(void)
{
    uint8_t Status1 = 0;

    QSPI_CommonConfig_TypeDef         QSPI_CommonConfig_Struct;
    QSPI_IndirectExtendConfig_TypeDef QSPI_IndirectExtendConfig_Struct;

    QSPI_CommonConfigStructInit(&QSPI_CommonConfig_Struct);
    QSPI_CommonConfig_Struct.InstructionCode      = 0x05;
    QSPI_CommonConfig_Struct.InstructPhaseMode    = QSPI_InstructPhaseMode_Single;
    QSPI_CommonConfig_Struct.AddressPhaseMode     = QSPI_AddressPhaseMode_None;
    QSPI_CommonConfig_Struct.AddressPhaseSize     = QSPI_AddressPhaseSize_8Bit;
    QSPI_CommonConfig_Struct.AltBytesPhaseMode    = QSPI_AltBytePhaseMode_None;
    QSPI_CommonConfig_Struct.AltBytesPhaseSize    = QSPI_AltBytePhaseSize_8Bit;
    QSPI_CommonConfig_Struct.DataPhaseMode        = QSPI_DataPhaseMode_Single;
    QSPI_CommonConfig_Struct.DataPhaseSize        = QSPI_DataPhaseSize_8Bit;
    QSPI_CommonConfig_Struct.RxSampleDelayCycles = QSPI_DelayCycles_0;
    QSPI_CommonConfig_Struct.DummyPhaseCycles     = 0;
    QSPI_CommonConfig_Struct.AltBytesValue        = 0;

    QSPI_IndirectExtendConfig_Struct.address = 0;
    QSPI_IndirectExtendConfig_Struct.length  = 0;
    QSPI_IndirectExtendConfig_Struct.count   = 0;

    QSPI_IndirectInit(QSPI, &QSPI_CommonConfig_Struct, &QSPI_IndirectExtendConfig_Struct, QSPI_IndirectModeAccess_Read);

    while (QSPI_GetFlagStatus(QSPI, QSPI_FLAG_TCF) == RESET)
    {
    }

    QSPI_ClearFlag(QSPI, QSPI_FLAG_TCF);

    Status1 = QSPI_ReceiveIndirectDataFifo(QSPI);

    QSPI_SetOperationMode(QSPI, QSPI_OperationMode_Inactive);

    printf("\r\n%s -> Status1 : 0x%02X", __FUNCTION__, Status1);

    return Status1;
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
uint8_t QSPI_FLASH_StandardSPI_ReadStatusRegister2(void)
{
    uint8_t Status2 = 0;

    QSPI_CommonConfig_TypeDef         QSPI_CommonConfig_Struct;
    QSPI_IndirectExtendConfig_TypeDef QSPI_IndirectExtendConfig_Struct;

    QSPI_CommonConfigStructInit(&QSPI_CommonConfig_Struct);
    QSPI_CommonConfig_Struct.InstructionCode      = 0x35;
    QSPI_CommonConfig_Struct.InstructPhaseMode    = QSPI_InstructPhaseMode_Single;
    QSPI_CommonConfig_Struct.AddressPhaseMode     = QSPI_AddressPhaseMode_None;
    QSPI_CommonConfig_Struct.AddressPhaseSize     = QSPI_AddressPhaseSize_8Bit;
    QSPI_CommonConfig_Struct.AltBytesPhaseMode    = QSPI_AltBytePhaseMode_None;
    QSPI_CommonConfig_Struct.AltBytesPhaseSize    = QSPI_AltBytePhaseSize_8Bit;
    QSPI_CommonConfig_Struct.DataPhaseMode        = QSPI_DataPhaseMode_Single;
    QSPI_CommonConfig_Struct.DataPhaseSize        = QSPI_DataPhaseSize_8Bit;
    QSPI_CommonConfig_Struct.RxSampleDelayCycles = QSPI_DelayCycles_0;
    QSPI_CommonConfig_Struct.DummyPhaseCycles     = 0;
    QSPI_CommonConfig_Struct.AltBytesValue        = 0;

    QSPI_IndirectExtendConfig_Struct.address = 0;
    QSPI_IndirectExtendConfig_Struct.length  = 0;
    QSPI_IndirectExtendConfig_Struct.count   = 0;

    QSPI_IndirectInit(QSPI, &QSPI_CommonConfig_Struct, &QSPI_IndirectExtendConfig_Struct, QSPI_IndirectModeAccess_Read);

    while (QSPI_GetFlagStatus(QSPI, QSPI_FLAG_TCF) == RESET)
    {
    }

    QSPI_ClearFlag(QSPI, QSPI_FLAG_TCF);

    Status2 = QSPI_ReceiveIndirectDataFifo(QSPI);

    QSPI_SetOperationMode(QSPI, QSPI_OperationMode_Inactive);

    printf("\r\n%s -> Status2 : 0x%02X", __FUNCTION__, Status2);

    return Status2;
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void QSPI_FLASH_WaitBusy(void)
{
    uint8_t  Status1 = 0;
    uint32_t Timeout = 0;

    do
    {
        Status1 = QSPI_FLASH_StandardSPI_ReadStatusRegister1();

        if(Timeout++ >= 0xFFFF)
        {
            break;
        }
    }while(Status1 & 0x01);
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void QSPI_FLASH_StandardSPI_WriteStatusRegister2(uint8_t Value)
{
    QSPI_CommonConfig_TypeDef         QSPI_CommonConfig_Struct;
    QSPI_IndirectExtendConfig_TypeDef QSPI_IndirectExtendConfig_Struct;

    QSPI_FLASH_StandardSPI_WriteEnable();

    QSPI_CommonConfigStructInit(&QSPI_CommonConfig_Struct);
    QSPI_CommonConfig_Struct.InstructionCode      = 0x31;
    QSPI_CommonConfig_Struct.InstructPhaseMode    = QSPI_InstructPhaseMode_Single;
    QSPI_CommonConfig_Struct.AddressPhaseMode     = QSPI_AddressPhaseMode_None;
    QSPI_CommonConfig_Struct.AddressPhaseSize     = QSPI_AddressPhaseSize_8Bit;
    QSPI_CommonConfig_Struct.AltBytesPhaseMode    = QSPI_AltBytePhaseMode_None;
    QSPI_CommonConfig_Struct.AltBytesPhaseSize    = QSPI_AltBytePhaseSize_8Bit;
    QSPI_CommonConfig_Struct.DataPhaseMode        = QSPI_DataPhaseMode_Single;
    QSPI_CommonConfig_Struct.DataPhaseSize        = QSPI_DataPhaseSize_8Bit;
    QSPI_CommonConfig_Struct.RxSampleDelayCycles = QSPI_DelayCycles_0;
    QSPI_CommonConfig_Struct.DummyPhaseCycles     = 0;
    QSPI_CommonConfig_Struct.AltBytesValue        = 0;

    QSPI_IndirectExtendConfig_Struct.address = 0;
    QSPI_IndirectExtendConfig_Struct.length  = 0;
    QSPI_IndirectExtendConfig_Struct.count   = 0;

    QSPI_IndirectInit(QSPI, &QSPI_CommonConfig_Struct, &QSPI_IndirectExtendConfig_Struct, QSPI_IndirectModeAccess_Write);

    while(QSPI_GetFlagStatus(QSPI, QSPI_FLAG_EMPTY) == RESET)
    {
    }

    QSPI_ClearFlag(QSPI, QSPI_FLAG_EMPTY);

    QSPI_SendIndirectDataFifo(QSPI, Value);

    while (QSPI_GetFlagStatus(QSPI, QSPI_FLAG_TCF) == RESET)
    {
    }

    QSPI_ClearFlag(QSPI, QSPI_FLAG_TCF);

    QSPI_SetOperationMode(QSPI, QSPI_OperationMode_Inactive);

    QSPI_FLASH_WaitBusy();

    QSPI_FLASH_StandardSPI_WriteDisable();
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void QSPI_FLASH_StandardSPI_FastRead(uint32_t Address, uint8_t *Buffer, uint32_t Length)
{
    uint32_t i = 0;

    QSPI_CommonConfig_TypeDef         QSPI_CommonConfig_Struct;
    QSPI_IndirectExtendConfig_TypeDef QSPI_IndirectExtendConfig_Struct;

    QSPI_CommonConfigStructInit(&QSPI_CommonConfig_Struct);
    QSPI_CommonConfig_Struct.InstructionCode      = 0x0B;
    QSPI_CommonConfig_Struct.InstructPhaseMode    = QSPI_InstructPhaseMode_Single;
    QSPI_CommonConfig_Struct.AddressPhaseMode     = QSPI_AddressPhaseMode_Single;
    QSPI_CommonConfig_Struct.AddressPhaseSize     = QSPI_AddressPhaseSize_24Bit;
    QSPI_CommonConfig_Struct.AltBytesPhaseMode    = QSPI_AltBytePhaseMode_None;
    QSPI_CommonConfig_Struct.AltBytesPhaseSize    = QSPI_AltBytePhaseSize_8Bit;
    QSPI_CommonConfig_Struct.DataPhaseMode        = QSPI_DataPhaseMode_Single;
    QSPI_CommonConfig_Struct.DataPhaseSize        = QSPI_DataPhaseSize_8Bit;
    QSPI_CommonConfig_Struct.RxSampleDelayCycles = QSPI_DelayCycles_0;
    QSPI_CommonConfig_Struct.DummyPhaseCycles     = 8;
    QSPI_CommonConfig_Struct.AltBytesValue        = 0;

    QSPI_IndirectExtendConfig_Struct.address = Address;
    QSPI_IndirectExtendConfig_Struct.length  = Length - 1;
    QSPI_IndirectExtendConfig_Struct.count   = 0;

    QSPI_IndirectInit(QSPI, &QSPI_CommonConfig_Struct, &QSPI_IndirectExtendConfig_Struct, QSPI_IndirectModeAccess_Read);

    while (QSPI_GetFlagStatus(QSPI, QSPI_FLAG_TCF) == RESET)
    {
        while(QSPI_GetFlagStatus(QSPI, QSPI_FLAG_EMPTY) == RESET)
        {
            Buffer[i++] = QSPI_ReceiveIndirectDataFifo(QSPI);
        }
    }

    QSPI_ClearFlag(QSPI, QSPI_FLAG_TCF);

    for(; i < Length; i++)
    {
        Buffer[i] = QSPI_ReceiveIndirectDataFifo(QSPI);
    }

    QSPI_SetOperationMode(QSPI, QSPI_OperationMode_Inactive);

    printf("\r\n%s -> Address : 0x%08X, Length : %d", __FUNCTION__, Address, Length);

    for(i = 0; i < Length; i++)
    {
        if((i % 10) == 0) printf("\r\n");

        printf("0x%02X ", Buffer[i]);
    }
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void QSPI_FLASH_DualdSPI_FastRead(uint32_t Address, uint8_t *Buffer, uint32_t Length)
{
    uint32_t i = 0;

    QSPI_CommonConfig_TypeDef         QSPI_CommonConfig_Struct;
    QSPI_IndirectExtendConfig_TypeDef QSPI_IndirectExtendConfig_Struct;

    QSPI_CommonConfigStructInit(&QSPI_CommonConfig_Struct);
    QSPI_CommonConfig_Struct.InstructionCode      = 0xBB;
    QSPI_CommonConfig_Struct.InstructPhaseMode    = QSPI_InstructPhaseMode_Single;
    QSPI_CommonConfig_Struct.AddressPhaseMode     = QSPI_AddressPhaseMode_Dual;
    QSPI_CommonConfig_Struct.AddressPhaseSize     = QSPI_AddressPhaseSize_24Bit;
    QSPI_CommonConfig_Struct.AltBytesPhaseMode    = QSPI_AltBytePhaseMode_None;
    QSPI_CommonConfig_Struct.AltBytesPhaseSize    = QSPI_AltBytePhaseSize_8Bit;
    QSPI_CommonConfig_Struct.DataPhaseMode        = QSPI_DataPhaseMode_Dual;
    QSPI_CommonConfig_Struct.DataPhaseSize        = QSPI_DataPhaseSize_8Bit;
    QSPI_CommonConfig_Struct.RxSampleDelayCycles = QSPI_DelayCycles_0;
    QSPI_CommonConfig_Struct.DummyPhaseCycles     = 4;
    QSPI_CommonConfig_Struct.AltBytesValue        = 0;

    QSPI_IndirectExtendConfig_Struct.address = Address;
    QSPI_IndirectExtendConfig_Struct.length  = Length - 1;
    QSPI_IndirectExtendConfig_Struct.count   = 0;

    QSPI_IndirectInit(QSPI, &QSPI_CommonConfig_Struct, &QSPI_IndirectExtendConfig_Struct, QSPI_IndirectModeAccess_Read);

    while (QSPI_GetFlagStatus(QSPI, QSPI_FLAG_TCF) == RESET)
    {
        while(QSPI_GetFlagStatus(QSPI, QSPI_FLAG_EMPTY) == RESET)
        {
            Buffer[i++] = QSPI_ReceiveIndirectDataFifo(QSPI);
        }
    }

    QSPI_ClearFlag(QSPI, QSPI_FLAG_TCF);

    for(; i < Length; i++)
    {
        Buffer[i] = QSPI_ReceiveIndirectDataFifo(QSPI);
    }

    QSPI_SetOperationMode(QSPI, QSPI_OperationMode_Inactive);

    printf("\r\n%s -> Address : 0x%08X, Length : %d", __FUNCTION__, Address, Length);

    for(i = 0; i < Length; i++)
    {
        if((i % 10) == 0) printf("\r\n");

        printf("0x%02X ", Buffer[i]);
    }
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void QSPI_FLASH_QuadSPI_FastRead(uint32_t Address, uint8_t *Buffer, uint32_t Length)
{
    uint32_t i = 0;

    QSPI_CommonConfig_TypeDef         QSPI_CommonConfig_Struct;
    QSPI_IndirectExtendConfig_TypeDef QSPI_IndirectExtendConfig_Struct;

    QSPI_CommonConfigStructInit(&QSPI_CommonConfig_Struct);
    QSPI_CommonConfig_Struct.InstructionCode      = 0xEB;
    QSPI_CommonConfig_Struct.InstructPhaseMode    = QSPI_InstructPhaseMode_Single;
    QSPI_CommonConfig_Struct.AddressPhaseMode     = QSPI_AddressPhaseMode_Quad;
    QSPI_CommonConfig_Struct.AddressPhaseSize     = QSPI_AddressPhaseSize_24Bit;
    QSPI_CommonConfig_Struct.AltBytesPhaseMode    = QSPI_AltBytePhaseMode_None;
    QSPI_CommonConfig_Struct.AltBytesPhaseSize    = QSPI_AltBytePhaseSize_8Bit;
    QSPI_CommonConfig_Struct.DataPhaseMode        = QSPI_DataPhaseMode_Quad;
    QSPI_CommonConfig_Struct.DataPhaseSize        = QSPI_DataPhaseSize_8Bit;
    QSPI_CommonConfig_Struct.RxSampleDelayCycles = QSPI_DelayCycles_0;
    QSPI_CommonConfig_Struct.DummyPhaseCycles     = 6;
    QSPI_CommonConfig_Struct.AltBytesValue        = 0;

    QSPI_IndirectExtendConfig_Struct.address = Address;
    QSPI_IndirectExtendConfig_Struct.length  = Length - 1;
    QSPI_IndirectExtendConfig_Struct.count   = 0;

    QSPI_IndirectInit(QSPI, &QSPI_CommonConfig_Struct, &QSPI_IndirectExtendConfig_Struct, QSPI_IndirectModeAccess_Read);

    while (QSPI_GetFlagStatus(QSPI, QSPI_FLAG_TCF) == RESET)
    {
        while(QSPI_GetFlagStatus(QSPI, QSPI_FLAG_EMPTY) == RESET)
        {
            Buffer[i++] = QSPI_ReceiveIndirectDataFifo(QSPI);
        }
    }

    QSPI_ClearFlag(QSPI, QSPI_FLAG_TCF);

    for(; i < Length; i++)
    {
        Buffer[i] = QSPI_ReceiveIndirectDataFifo(QSPI);
    }

    QSPI_SetOperationMode(QSPI, QSPI_OperationMode_Inactive);

    printf("\r\n%s -> Address : 0x%08X, Length : %d", __FUNCTION__, Address, Length);

    for(i = 0; i < Length; i++)
    {
        if((i % 10) == 0) printf("\r\n");

        printf("0x%02X ", Buffer[i]);
    }
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void QSPI_FLASH_StandardSPI_PageProgram(uint32_t Address, uint8_t *Buffer, uint32_t Length)
{
    uint32_t i = 0;

    QSPI_CommonConfig_TypeDef         QSPI_CommonConfig_Struct;
    QSPI_IndirectExtendConfig_TypeDef QSPI_IndirectExtendConfig_Struct;

    QSPI_FLASH_StandardSPI_WriteEnable();

    QSPI_CommonConfigStructInit(&QSPI_CommonConfig_Struct);
    QSPI_CommonConfig_Struct.InstructionCode      = 0x02;
    QSPI_CommonConfig_Struct.InstructPhaseMode    = QSPI_InstructPhaseMode_Single;
    QSPI_CommonConfig_Struct.AddressPhaseMode     = QSPI_AddressPhaseMode_Single;
    QSPI_CommonConfig_Struct.AddressPhaseSize     = QSPI_AddressPhaseSize_24Bit;
    QSPI_CommonConfig_Struct.AltBytesPhaseMode    = QSPI_AltBytePhaseMode_None;
    QSPI_CommonConfig_Struct.AltBytesPhaseSize    = QSPI_AltBytePhaseSize_8Bit;
    QSPI_CommonConfig_Struct.DataPhaseMode        = QSPI_DataPhaseMode_Single;
    QSPI_CommonConfig_Struct.DataPhaseSize        = QSPI_DataPhaseSize_8Bit;
    QSPI_CommonConfig_Struct.RxSampleDelayCycles = QSPI_DelayCycles_0;
    QSPI_CommonConfig_Struct.DummyPhaseCycles     = 0;
    QSPI_CommonConfig_Struct.AltBytesValue        = 0;

    QSPI_IndirectExtendConfig_Struct.address = Address;
    QSPI_IndirectExtendConfig_Struct.length  = Length - 1;
    QSPI_IndirectExtendConfig_Struct.count   = 0;

    QSPI_IndirectInit(QSPI, &QSPI_CommonConfig_Struct, &QSPI_IndirectExtendConfig_Struct, QSPI_IndirectModeAccess_Write);

    for(i = 0; i < Length; i++)
    {
        if((i % 8) == 0)
        {
            while(QSPI_GetFlagStatus(QSPI, QSPI_FLAG_EMPTY) == RESET)
            {
            }

            QSPI_ClearFlag(QSPI, QSPI_FLAG_EMPTY);
        }

        QSPI_SendIndirectDataFifo(QSPI, Buffer[i]);
    }

    while (QSPI_GetFlagStatus(QSPI, QSPI_FLAG_TCF) == RESET)
    {
    }

    QSPI_ClearFlag(QSPI, QSPI_FLAG_TCF);

    QSPI_SetOperationMode(QSPI, QSPI_OperationMode_Inactive);

    QSPI_FLASH_WaitBusy();

    QSPI_FLASH_StandardSPI_WriteDisable();
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void QSPI_FLASH_QuadSPI_PageProgram(uint32_t Address, uint8_t *Buffer, uint32_t Length)
{
    uint32_t i = 0;

    QSPI_CommonConfig_TypeDef         QSPI_CommonConfig_Struct;
    QSPI_IndirectExtendConfig_TypeDef QSPI_IndirectExtendConfig_Struct;

    QSPI_FLASH_StandardSPI_WriteEnable();

    QSPI_CommonConfigStructInit(&QSPI_CommonConfig_Struct);
    QSPI_CommonConfig_Struct.InstructionCode      = 0x32;
    QSPI_CommonConfig_Struct.InstructPhaseMode    = QSPI_InstructPhaseMode_Single;
    QSPI_CommonConfig_Struct.AddressPhaseMode     = QSPI_AddressPhaseMode_Single;
    QSPI_CommonConfig_Struct.AddressPhaseSize     = QSPI_AddressPhaseSize_24Bit;
    QSPI_CommonConfig_Struct.AltBytesPhaseMode    = QSPI_AltBytePhaseMode_None;
    QSPI_CommonConfig_Struct.AltBytesPhaseSize    = QSPI_AltBytePhaseSize_8Bit;
    QSPI_CommonConfig_Struct.DataPhaseMode        = QSPI_DataPhaseMode_Quad;
    QSPI_CommonConfig_Struct.DataPhaseSize        = QSPI_DataPhaseSize_8Bit;
    QSPI_CommonConfig_Struct.RxSampleDelayCycles = QSPI_DelayCycles_0;
    QSPI_CommonConfig_Struct.DummyPhaseCycles     = 0;
    QSPI_CommonConfig_Struct.AltBytesValue        = 0;

    QSPI_IndirectExtendConfig_Struct.address = Address;
    QSPI_IndirectExtendConfig_Struct.length  = Length - 1;
    QSPI_IndirectExtendConfig_Struct.count   = 0;

    QSPI_IndirectInit(QSPI, &QSPI_CommonConfig_Struct, &QSPI_IndirectExtendConfig_Struct, QSPI_IndirectModeAccess_Write);

    for(i = 0; i < Length; i++)
    {
        if((i % 8) == 0)
        {
            while(QSPI_GetFlagStatus(QSPI, QSPI_FLAG_EMPTY) == RESET)
            {
            }

            QSPI_ClearFlag(QSPI, QSPI_FLAG_EMPTY);
        }

        QSPI_SendIndirectDataFifo(QSPI, Buffer[i]);
    }

    while (QSPI_GetFlagStatus(QSPI, QSPI_FLAG_TCF) == RESET)
    {
    }

    QSPI_ClearFlag(QSPI, QSPI_FLAG_TCF);

    QSPI_SetOperationMode(QSPI, QSPI_OperationMode_Inactive);

    QSPI_FLASH_WaitBusy();

    QSPI_FLASH_StandardSPI_WriteDisable();
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void QSPI_FLASH_StandardSPI_SectorErase(uint32_t Index)
{
    QSPI_CommonConfig_TypeDef         QSPI_CommonConfig_Struct;
    QSPI_IndirectExtendConfig_TypeDef QSPI_IndirectExtendConfig_Struct;

    uint32_t Address = Index * 4 * 1024;

    QSPI_FLASH_StandardSPI_WriteEnable();

    QSPI_CommonConfigStructInit(&QSPI_CommonConfig_Struct);
    QSPI_CommonConfig_Struct.InstructionCode      = 0x20;
    QSPI_CommonConfig_Struct.InstructPhaseMode    = QSPI_InstructPhaseMode_Single;
    QSPI_CommonConfig_Struct.AddressPhaseMode     = QSPI_AddressPhaseMode_Single;
    QSPI_CommonConfig_Struct.AddressPhaseSize     = QSPI_AddressPhaseSize_24Bit;
    QSPI_CommonConfig_Struct.AltBytesPhaseMode    = QSPI_AltBytePhaseMode_None;
    QSPI_CommonConfig_Struct.AltBytesPhaseSize    = QSPI_AltBytePhaseSize_8Bit;
    QSPI_CommonConfig_Struct.DataPhaseMode        = QSPI_DataPhaseMode_None;
    QSPI_CommonConfig_Struct.DataPhaseSize        = QSPI_DataPhaseSize_8Bit;
    QSPI_CommonConfig_Struct.RxSampleDelayCycles = QSPI_DelayCycles_0;
    QSPI_CommonConfig_Struct.DummyPhaseCycles     = 0;
    QSPI_CommonConfig_Struct.AltBytesValue        = 0;

    QSPI_IndirectExtendConfig_Struct.address = Address;
    QSPI_IndirectExtendConfig_Struct.length  = 0;
    QSPI_IndirectExtendConfig_Struct.count   = 0;

    QSPI_IndirectInit(QSPI, &QSPI_CommonConfig_Struct, &QSPI_IndirectExtendConfig_Struct, QSPI_IndirectModeAccess_Write);

    while (QSPI_GetFlagStatus(QSPI, QSPI_FLAG_TCF) == RESET)
    {
    }

    QSPI_ClearFlag(QSPI, QSPI_FLAG_TCF);

    QSPI_SetOperationMode(QSPI, QSPI_OperationMode_Inactive);

    QSPI_FLASH_WaitBusy();

    QSPI_FLASH_StandardSPI_WriteDisable();
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void QSPI_FLASH_StandardSPI_ReadIdentification(void)
{
    uint8_t MID = 0, IDH = 0, IDL = 0;

    QSPI_CommonConfig_TypeDef         QSPI_CommonConfig_Struct;
    QSPI_IndirectExtendConfig_TypeDef QSPI_IndirectExtendConfig_Struct;

    QSPI_CommonConfigStructInit(&QSPI_CommonConfig_Struct);
    QSPI_CommonConfig_Struct.InstructionCode      = 0x9F;
    QSPI_CommonConfig_Struct.InstructPhaseMode    = QSPI_InstructPhaseMode_Single;
    QSPI_CommonConfig_Struct.AddressPhaseMode     = QSPI_AddressPhaseMode_None;
    QSPI_CommonConfig_Struct.AddressPhaseSize     = QSPI_AddressPhaseSize_8Bit;
    QSPI_CommonConfig_Struct.AltBytesPhaseMode    = QSPI_AltBytePhaseMode_None;
    QSPI_CommonConfig_Struct.AltBytesPhaseSize    = QSPI_AltBytePhaseSize_8Bit;
    QSPI_CommonConfig_Struct.DataPhaseMode        = QSPI_DataPhaseMode_Single;
    QSPI_CommonConfig_Struct.DataPhaseSize        = QSPI_DataPhaseSize_8Bit;
    QSPI_CommonConfig_Struct.RxSampleDelayCycles = QSPI_DelayCycles_0;
    QSPI_CommonConfig_Struct.DummyPhaseCycles     = 0;
    QSPI_CommonConfig_Struct.AltBytesValue        = 0;

    QSPI_IndirectExtendConfig_Struct.address = 0;
    QSPI_IndirectExtendConfig_Struct.length  = 2;
    QSPI_IndirectExtendConfig_Struct.count   = 0;

    QSPI_IndirectInit(QSPI, &QSPI_CommonConfig_Struct, &QSPI_IndirectExtendConfig_Struct, QSPI_IndirectModeAccess_Read);

    while (QSPI_GetFlagStatus(QSPI, QSPI_FLAG_TCF) == RESET)
    {
    }

    QSPI_ClearFlag(QSPI, QSPI_FLAG_TCF);

    MID = QSPI_ReceiveIndirectDataFifo(QSPI);
    IDH = QSPI_ReceiveIndirectDataFifo(QSPI);
    IDL = QSPI_ReceiveIndirectDataFifo(QSPI);

    QSPI_SetOperationMode(QSPI, QSPI_OperationMode_Inactive);

    printf("\r\n%s -> MID:0x%02X IDH:0x%02X IDL:0x%02X", __FUNCTION__, MID, IDH, IDL);
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void QSPI_FLASH_StandardSPI_ReadUniqueID(void)
{
    uint8_t UID = 0;

    QSPI_CommonConfig_TypeDef         QSPI_CommonConfig_Struct;
    QSPI_IndirectExtendConfig_TypeDef QSPI_IndirectExtendConfig_Struct;

    QSPI_CommonConfigStructInit(&QSPI_CommonConfig_Struct);
    QSPI_CommonConfig_Struct.InstructionCode      = 0xAB;
    QSPI_CommonConfig_Struct.InstructPhaseMode    = QSPI_InstructPhaseMode_Single;
    QSPI_CommonConfig_Struct.AddressPhaseMode     = QSPI_AddressPhaseMode_None;
    QSPI_CommonConfig_Struct.AddressPhaseSize     = QSPI_AddressPhaseSize_8Bit;
    QSPI_CommonConfig_Struct.AltBytesPhaseMode    = QSPI_AltBytePhaseMode_None;
    QSPI_CommonConfig_Struct.AltBytesPhaseSize    = QSPI_AltBytePhaseSize_8Bit;
    QSPI_CommonConfig_Struct.DataPhaseMode        = QSPI_DataPhaseMode_Single;
    QSPI_CommonConfig_Struct.DataPhaseSize        = QSPI_DataPhaseSize_8Bit;
    QSPI_CommonConfig_Struct.RxSampleDelayCycles = QSPI_DelayCycles_0;
    QSPI_CommonConfig_Struct.DummyPhaseCycles     = 24;
    QSPI_CommonConfig_Struct.AltBytesValue        = 0;

    QSPI_IndirectExtendConfig_Struct.address = 0;
    QSPI_IndirectExtendConfig_Struct.length  = 0;
    QSPI_IndirectExtendConfig_Struct.count   = 0;

    QSPI_IndirectInit(QSPI, &QSPI_CommonConfig_Struct, &QSPI_IndirectExtendConfig_Struct, QSPI_IndirectModeAccess_Read);

    while (QSPI_GetFlagStatus(QSPI, QSPI_FLAG_TCF) == RESET)
    {
    }

    QSPI_ClearFlag(QSPI, QSPI_FLAG_TCF);

    UID = QSPI_ReceiveIndirectDataFifo(QSPI);

    printf("\r\n%s -> UID:0x%02X", __FUNCTION__, UID);
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void QSPI_FLASH_Polling_Sample(void)
{
    uint8_t i = 0;
    uint8_t Status2 = 0;
    uint8_t WriteBuffer[100], ReadBuffer[100];

    printf("\r\nTest %s", __FUNCTION__);

    QSPI_Configure();

    QSPI_FLASH_StandardSPI_ReadStatusRegister1();
    QSPI_FLASH_StandardSPI_ReadStatusRegister2();

    printf("\r\n");

    QSPI_FLASH_StandardSPI_ReadIdentification();

    QSPI_FLASH_StandardSPI_ReadUniqueID();

    printf("\r\n");

    /* Standard SPI */
    QSPI_FLASH_StandardSPI_SectorErase(0);

    memset(ReadBuffer, 0, sizeof(ReadBuffer));
    QSPI_FLASH_StandardSPI_FastRead(0, ReadBuffer, 100);

    printf("\r\n");

    for(i = 0; i < 100; i++)
    {
        WriteBuffer[i] = i;
    }

    QSPI_FLASH_StandardSPI_PageProgram(0, WriteBuffer, 100);

    memset(ReadBuffer, 0, sizeof(ReadBuffer));
    QSPI_FLASH_StandardSPI_FastRead(0, ReadBuffer, 100);

    printf("\r\n");

    /* Dual SPI */
    memset(ReadBuffer, 0, sizeof(ReadBuffer));
    QSPI_FLASH_DualdSPI_FastRead(0, ReadBuffer, 100);

    printf("\r\n");

    /* Quad SPI */
    Status2 = QSPI_FLASH_StandardSPI_ReadStatusRegister2();

    if((Status2 & 0x02) != 0x02)
    {
        QSPI_FLASH_StandardSPI_VolatileSRWriteEnable();
        QSPI_FLASH_StandardSPI_WriteStatusRegister2(Status2 | 0x02);

        printf("\r\nUpdate Status2 : 0x%02X", QSPI_FLASH_StandardSPI_ReadStatusRegister2());
    }

    printf("\r\n");

    QSPI_FLASH_StandardSPI_SectorErase(0);

    memset(ReadBuffer, 0, sizeof(ReadBuffer));
    QSPI_FLASH_QuadSPI_FastRead(0, ReadBuffer, 100);

    printf("\r\n");

    for(i = 0; i < 100; i++)
    {
        WriteBuffer[i] = i + 100;
    }

    QSPI_FLASH_QuadSPI_PageProgram(0, WriteBuffer, 100);

    memset(ReadBuffer, 0, sizeof(ReadBuffer));
    QSPI_FLASH_QuadSPI_FastRead(0, ReadBuffer, 100);

    while (1)
    {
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

