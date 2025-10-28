/***********************************************************************************************************************
    @file    mindpwm_pwm_output.c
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
#define _MINDPWM_PWM_OUTPUT_C_

/* Files include */
#include <stdio.h>
#include "platform.h"
#include "mindpwm_pwm_output.h"

/**
  * @addtogroup MM32F5370_LibSamples
  * @{
  */

/**
  * @addtogroup MindPWM
  * @{
  */

/**
  * @addtogroup MindPWM_PWM_Output
  * @{
  */

/* Private typedef ****************************************************************************************************/

/* Private define *****************************************************************************************************/

/* Private macro ******************************************************************************************************/
#define APP_DEFAULT_PWM_FREQUENCE (505.0f)
/*!< PWM pulse width, value should be between 0 to 100 */
#define APP_PWM_DUTYCYCLE_PERCENT (63.5f)

/* Private variables **************************************************************************************************/

/* Private functions **************************************************************************************************/

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
static void PWM_Init3PhPWM(void)
{
    RCC_ClocksTypeDef RCC_Clocks;
        
    uint16_t deadTimeVal = 0;
    pwm_signal_param_t pwmSignal[2];
    uint32_t pwmSourceClockInHz;
    float pwmFrequencyInHz = APP_DEFAULT_PWM_FREQUENCE;
    
    RCC_GetClocksFreq(&RCC_Clocks);
    pwmSourceClockInHz = RCC_Clocks.PCLK2_Frequency;

    pwmSignal[0].pwmChannel       = PWM_PwmA;
    pwmSignal[0].level            = PWM_HighTrue;
    pwmSignal[0].dutyCyclePercent = APP_PWM_DUTYCYCLE_PERCENT; 
    pwmSignal[0].deadtimeValue    = deadTimeVal;
    pwmSignal[0].faultState       = PWM_PwmFaultState0;
    pwmSignal[0].pwmchannelenable = true;

    pwmSignal[1].pwmChannel = PWM_PwmB;
    pwmSignal[1].level      = PWM_HighTrue;
    /* Dutycycle field of PWM B does not matter as we are running in PWM A complementary mode */
    pwmSignal[1].dutyCyclePercent = APP_PWM_DUTYCYCLE_PERCENT;
    pwmSignal[1].deadtimeValue    = deadTimeVal;
    pwmSignal[1].faultState       = PWM_PwmFaultState0;
    pwmSignal[1].pwmchannelenable = true;

    /*********** PWMA_SM0 - phase A, configuration, setup 2 channel as an example ************/
    PWM_SetupPwm(MindPWM, PWM_Module_0, pwmSignal, 2, PWM_UpwardCenterAligned, pwmFrequencyInHz, pwmSourceClockInHz);

    /*********** PWMA_SM1 - phase B configuration, setup PWM A channel only ************/
    PWM_SetupPwm(MindPWM, PWM_Module_1, pwmSignal, 2, PWM_UpwardCenterAligned, pwmFrequencyInHz, pwmSourceClockInHz/8);

    /*********** PWMA_SM2 - phase C configuration, setup PWM A channel only ************/
    PWM_SetupPwm(MindPWM, PWM_Module_2, pwmSignal, 2, PWM_UpwardCenterAligned, pwmFrequencyInHz, pwmSourceClockInHz/8);
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void MindPWM_Configure(void)
{
    PWM_InitTypeDef        PWM_InitStructure;
    GPIO_InitTypeDef       GPIO_InitStructure;    
    
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOA | RCC_AHBPeriph_GPIOC, ENABLE);	
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_MDPWM, ENABLE);
    
    GPIO_PinAFConfig(GPIOC, GPIO_PinSource6, GPIO_AF_11);  //MDPWM_CHA1
    GPIO_InitStructure.GPIO_Pin  =  GPIO_Pin_6;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_High;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOC, &GPIO_InitStructure);
    
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource1, GPIO_AF_17);  //MDPWM_CHB1       
    GPIO_InitStructure.GPIO_Pin  =  GPIO_Pin_1;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_High;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    GPIO_PinAFConfig(GPIOC, GPIO_PinSource8, GPIO_AF_11);  //MDPWM_CHA2       
    GPIO_InitStructure.GPIO_Pin  =  GPIO_Pin_8;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_High;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOC, &GPIO_InitStructure);
    
    GPIO_PinAFConfig(GPIOC, GPIO_PinSource9, GPIO_AF_11);  //MDPWM_CHB2       
    GPIO_InitStructure.GPIO_Pin  =  GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_High;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOC, &GPIO_InitStructure);    
        
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource8, GPIO_AF_11);  //MDPWM_CHA3       
    GPIO_InitStructure.GPIO_Pin  =  GPIO_Pin_8;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_High;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource9, GPIO_AF_11);  //MDPWM_CHB3       
    GPIO_InitStructure.GPIO_Pin  =  GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_High;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    /*
     * PWM_InitStructure.enableDebugMode = false;
     * PWM_InitStructure.reloadSelect = PWM_LocalReload;
     * PWM_InitStructure.clockSource = PWM_BusClock;
     * PWM_InitStructure.prescale = PWM_Prescale_Divide_1;
     * PWM_InitStructure.initializationControl = PWM_Initialize_LocalSync;
     * PWM_InitStructure.forceTrigger = kPWM_Force_Local;
     * PWM_InitStructure.reloadFrequency = kPWM_LoadEveryOportunity;
     * PWM_InitStructure.reloadLogic = PWM_ReloadImmediate;
     * PWM_InitStructure.pairOperation = PWM_Independent;
     */
    PWM_GetDefaultConfig(&PWM_InitStructure); 
    PWM_InitStructure.prescale        = PWM_Prescale_Divide_8;
    PWM_InitStructure.reloadLogic     = PWM_ReloadPwmFullCycle;
    PWM_InitStructure.pairOperation   = PWM_ComplementaryPwmA;
    PWM_InitStructure.enableDebugMode = true;

    /* Initialize submodule 0 */
    if (PWM_Init(MindPWM, PWM_Module_0, &PWM_InitStructure) == 1)
    {
        printf("PWM submodule 0 initialization failed\n");
    }

    /* Initialize submodule 1, make it use same counter clock as submodule 0. */
    PWM_InitStructure.clockSource           = PWM_Submodule0Clock;
    PWM_InitStructure.prescale              = PWM_Prescale_Divide_1;
    PWM_InitStructure.initializationControl = PWM_Initialize_MasterSync;
    if (PWM_Init(MindPWM, PWM_Module_1, &PWM_InitStructure) == 1)
    {
        printf("PWM submodule 1 initialization failed\n");
    }
    
    /* Initialize submodule 2 the same way as submodule 1 */
    if (PWM_Init(MindPWM, PWM_Module_2, &PWM_InitStructure) == 1)
    {
        printf("PWM submodule 2 initialization failed\n");
    }

    /* Call the init function with demo configuration */
    PWM_Init3PhPWM();

    /* Set the load okay bit for all submodules to load registers from their buffer */
    PWM_SetPwmLdok(MindPWM, PWM_Control_Module_0 | PWM_Control_Module_1 | PWM_Control_Module_2, true);

    /* Start the PWM generation from Submodules 0, 1 and 2 */
    PWM_StartTimer(MindPWM, PWM_Control_Module_0 | PWM_Control_Module_1 | PWM_Control_Module_2);
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void FaultConfigure(void)
{
    PWM_Fault_InitTypeDef  PWM_Fault_InitStructure;
    GPIO_InitTypeDef       GPIO_InitStructure;    
    
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_GPIOA, ENABLE);	
    
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource10, GPIO_AF_22);  //MDPWM_FLT11
    GPIO_InitStructure.GPIO_Pin  =  GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_High;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    /*
     *   config->faultClearingMode = PWM_Automatic;
     *   config->faultLevel = false;
     *   config->enableCombinationalPath = true;
     *   config->recoverMode = PWM_NoRecovery;
     */
    
    PWM_FaultDefaultConfig(&PWM_Fault_InitStructure);
    PWM_Fault_InitStructure.recoverMode = PWM_RecoverFullCycle;

    /* Sets up the PWM fault protection */
    PWM_SetupFaults(MindPWM, PWM_Module_0, PWM_PwmA, PWM_Fault_11, &PWM_Fault_InitStructure);
    PWM_SetupFaults(MindPWM, PWM_Module_1, PWM_PwmB, PWM_Fault_11, &PWM_Fault_InitStructure);
    PWM_SetupFaults(MindPWM, PWM_Module_2, PWM_PwmA, PWM_Fault_11, &PWM_Fault_InitStructure);
    PWM_SetupFaults(MindPWM, PWM_Module_2, PWM_PwmB, PWM_Fault_11, &PWM_Fault_InitStructure);

    printf("\r\nConnected PA10 and PC13, press KEY1 to brak PWM.");
}    

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void MindPWM_PWM_Output_Sample(void)
{   
    printf("\r\nTest %s", __FUNCTION__);

    MindPWM_Configure();

    FaultConfigure();
    
    while (1U)
    {
        PLATFORM_DelayMS(50);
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

