/***********************************************************************************************************************
    @file    crc_poly_calculation.c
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
#define _CRC_POLY_CALCULATION_C_

/* Files include */
#include <stdio.h>
#include "platform.h"
#include "crc_poly_calculation.h"

/**
  * @addtogroup MM32F5370_LibSamples
  * @{
  */

/**
  * @addtogroup CRC_POLY
  * @{
  */

/**
  * @addtogroup CRC_POLY_Calculation
  * @{
  */

/* Private typedef ****************************************************************************************************/
typedef struct
{
    uint32_t Name;
    uint32_t Width;
    uint32_t Polynomia;
    uint32_t InitialValue;
    uint32_t InputReverse;
    uint32_t OutputReverse;
    uint32_t XORValue;
} CRC_ParamModel_TypeDef;

/* Private define *****************************************************************************************************/

/* Private macro ******************************************************************************************************/
#define CRC8                (0)
#define CRC8_ITU            (1)
#define CRC8_ROHC           (2)
#define CRC8_MAXIM          (3)

#define CRC16               (4)
#define CRC16_IBM           (5)
#define CRC16_ARC           (6)
#define CRC16_LHA           (7)
#define CRC16_MAXIM         (8)
#define CRC16_USB           (9)
#define CRC16_MODBUS        (10)
#define CRC16_CCITT         (11)
#define CRC16_CCITT_TRUE    (12)
#define CRC16_KERMIT        (13)
#define CRC16_CCITT_FALSE   (14)
#define CRC16_X25           (15)
#define CRC16_XMODEM        (16)
#define CRC16_ZMODEM        (17)
#define CRC16_ACORN         (18)
#define CRC16_DNP           (19)

#define CRC32               (20)
#define CRC32_ADCCP         (21)
#define CRC32_MPEG2         (22)

/* Private variables **************************************************************************************************/
CRC_ParamModel_TypeDef CRC_ParamModel[23] =
{
    { CRC8,               8,       0x07,       0x00, false, false,       0x00 },
    { CRC8_ITU,           8,       0x07,       0x00, false, false,       0x55 },
    { CRC8_ROHC,          8,       0x07,       0xFF, true,  true,        0x00 },
    { CRC8_MAXIM,         8,       0x31,       0x00, true,  true,        0x00 },

    { CRC16,             16,     0x8005,     0x0000, true,  true,      0x0000 },
    { CRC16_IBM,         16,     0x8005,     0x0000, true,  true,      0x0000 },
    { CRC16_ARC,         16,     0x8005,     0x0000, true,  true,      0x0000 },
    { CRC16_LHA,         16,     0x8005,     0x0000, true,  true,      0x0000 },
    { CRC16_MAXIM,       16,     0x8005,     0x0000, true,  true,      0xFFFF },
    { CRC16_USB,         16,     0x8005,     0xFFFF, true,  true,      0xFFFF },
    { CRC16_MODBUS,      16,     0x8005,     0xFFFF, true,  true,      0x0000 },
    { CRC16_CCITT,       16,     0x1021,     0x0000, true,  true,      0x0000 },
    { CRC16_CCITT_TRUE,  16,     0x1021,     0x0000, true,  true,      0x0000 },
    { CRC16_KERMIT,      16,     0x1021,     0x0000, true,  true,      0x0000 },
    { CRC16_CCITT_FALSE, 16,     0x1021,     0xFFFF, false, false,     0x0000 },
    { CRC16_X25,         16,     0x1021,     0xFFFF, true,  true,      0xFFFF },
    { CRC16_XMODEM,      16,     0x1021,     0x0000, false, false,     0x0000 },
    { CRC16_ZMODEM,      16,     0x1021,     0x0000, false, false,     0x0000 },
    { CRC16_ACORN,       16,     0x1021,     0x0000, false, false,     0x0000 },
    { CRC16_DNP,         16,     0x3D65,     0x0000, true,  true,      0xFFFF },

    { CRC32,             32, 0x04C11DB7, 0xFFFFFFFF, true,  true,  0xFFFFFFFF },
    { CRC32_ADCCP,       32, 0x04C11DB7, 0xFFFFFFFF, true,  true,  0xFFFFFFFF },
    { CRC32_MPEG2,       32, 0x04C11DB7, 0xFFFFFFFF, false, false, 0x00000000 },
};

/* Private functions **************************************************************************************************/

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
uint32_t CRC_POLY_Calculate(uint32_t Name, void *Buffer, uint32_t Length)
{
    uint32_t i = 0, Index = 0xFF, Result = 0;

    for (i = 0; i < 23; i++)
    {
        if (Name == CRC_ParamModel[i].Name)
        {
            Index = i;
        }
    }

    if (0xFF != Index)
    {
        RCC_AHBPeriphClockCmd(RCC_AHBPeriph_CRC, ENABLE);

        CRCPOLY_DeInit();

        CRCPOLY_InputDataEndianSelectionConfig(CRCPOLY_IN_ENDIAN_LITTLE);

        if (true == CRC_ParamModel[Index].InputReverse)
        {
            CRCPOLY_InputDataReverseConfig(CRCPOLY_IN_REVERSE);
        }
        else
        {
            CRCPOLY_InputDataReverseConfig(CRCPOLY_IN_NONREVERSE);
        }

        if (true == CRC_ParamModel[Index].OutputReverse)
        {
            CRCPOLY_OutputDataReverseConfig(CRCPOLY_OUT_REVERSE);
            CRCPOLY_OutputDataEndianSelectionConfig(CRCPOLY_OUT_ENDIAN_BIG);
        }
        else
        {
            CRCPOLY_OutputDataReverseConfig(CRCPOLY_OUT_NONREVERSE);
            CRCPOLY_OutputDataEndianSelectionConfig(CRCPOLY_OUT_ENDIAN_LITTLE);
        }

        switch (CRC_ParamModel[Index].Width)
        {
            case 8:
                CRCPOLY_PolynomialSizeConfig(CRCPOLY_POLYLENGTH_8);
                break;

            case 16:
                CRCPOLY_PolynomialSizeConfig(CRCPOLY_POLYLENGTH_16);
                break;

            case 32:
                CRCPOLY_PolynomialSizeConfig(CRCPOLY_POLYLENGTH_32);
                break;

            default:
                break;
        }

        CRCPOLY_SetInitialValueRegister(CRC_ParamModel[Index].InitialValue);
        CRCPOLY_SetPolynomialRegister(CRC_ParamModel[Index].Polynomia);

        CRCPOLY_ResetDR();

        switch (CRC_ParamModel[Index].Width)
        {
            case 8:
                Result = CRCPOLY_CalcBlockCRC8(Buffer, Length);
                break;

            case 16:
                Result = CRCPOLY_CalcBlockCRC16(Buffer, Length);
                break;

            case 32:
                Result = CRCPOLY_CalcBlockCRC32(Buffer, Length);
                break;

            default:
                break;
        }

        Result ^= CRC_ParamModel[Index].XORValue;

        return (Result);
    }
    else
    {
        printf("\r\nUnknown CRC Parameter Model!!!");

        return (0);
    }
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void CRC_POLY_Calculation_Sample(void)
{
    uint8_t  Buffer08[100];
    uint16_t Buffer16[100];
    uint32_t Buffer32[100];
    uint32_t i = 0;

    printf("\r\nTest %s", __FUNCTION__);

    for (i = 0; i < 100; i++)
    {
        Buffer08[i] = i;
        Buffer16[i] = i;
        Buffer32[i] = i;
    }

    printf("\r\nCRC8             Result : 0x%02x\r\n", CRC_POLY_Calculate(CRC8, Buffer08, 100));
    printf("\r\nCRC8_ITU         Result : 0x%02x\r\n", CRC_POLY_Calculate(CRC8_ITU, Buffer08, 100));
    printf("\r\nCRC8_ROHC        Result : 0x%02x\r\n", CRC_POLY_Calculate(CRC8_ROHC, Buffer08, 100));
    printf("\r\nCRC8_MAXIM       Result : 0x%02x\r\n", CRC_POLY_Calculate(CRC8_MAXIM, Buffer08, 100));

    printf("\r\nCRC16            Result : 0x%04x\r\n", CRC_POLY_Calculate(CRC16, Buffer16, 100));
    printf("\r\nCRC16_IBM        Result : 0x%04x\r\n", CRC_POLY_Calculate(CRC16_IBM, Buffer16, 100));
    printf("\r\nCRC16_ARC        Result : 0x%04x\r\n", CRC_POLY_Calculate(CRC16_ARC, Buffer16, 100));
    printf("\r\nCRC16_LHA        Result : 0x%04x\r\n", CRC_POLY_Calculate(CRC16_LHA, Buffer16, 100));
    printf("\r\nCRC16_MAXIM      Result : 0x%04x\r\n", CRC_POLY_Calculate(CRC16_MAXIM, Buffer16, 100));
    printf("\r\nCRC16_USB        Result : 0x%04x\r\n", CRC_POLY_Calculate(CRC16_USB, Buffer16, 100));
    printf("\r\nCRC16_MODBUS     Result : 0x%04x\r\n", CRC_POLY_Calculate(CRC16_MODBUS, Buffer16, 100));
    printf("\r\nCRC16_CCITT      Result : 0x%04x\r\n", CRC_POLY_Calculate(CRC16_CCITT, Buffer16, 100));
    printf("\r\nCRC16_CCITT_TRUE Result : 0x%04x\r\n", CRC_POLY_Calculate(CRC16_CCITT_TRUE, Buffer16, 100));
    printf("\r\nCRC16_KERMIT     Result : 0x%04x\r\n", CRC_POLY_Calculate(CRC16_KERMIT, Buffer16, 100));
    printf("\r\nCRC16_CCITT_FALS Result : 0x%04x\r\n", CRC_POLY_Calculate(CRC16_CCITT_FALSE, Buffer16, 100));
    printf("\r\nCRC16_X25        Result : 0x%04x\r\n", CRC_POLY_Calculate(CRC16_X25, Buffer16, 100));
    printf("\r\nCRC16_XMODEM     Result : 0x%04x\r\n", CRC_POLY_Calculate(CRC16_XMODEM, Buffer16, 100));
    printf("\r\nCRC16_ZMODEM     Result : 0x%04x\r\n", CRC_POLY_Calculate(CRC16_ZMODEM, Buffer16, 100));
    printf("\r\nCRC16_ACORN      Result : 0x%04x\r\n", CRC_POLY_Calculate(CRC16_ACORN, Buffer16, 100));
    printf("\r\nCRC16_DNP        Result : 0x%04x\r\n", CRC_POLY_Calculate(CRC16_DNP, Buffer16, 100));

    printf("\r\nCRC32            Result : 0x%08x\r\n", CRC_POLY_Calculate(CRC32, Buffer32, 100));
    printf("\r\nCRC32_ADCCP      Result : 0x%08x\r\n", CRC_POLY_Calculate(CRC32_ADCCP, Buffer32, 100));
    printf("\r\nCRC32_MPEG2      Result : 0x%08x\r\n", CRC_POLY_Calculate(CRC32_MPEG2, Buffer32, 100));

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

