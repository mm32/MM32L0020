/***********************************************************************************************************************
    @file    lptim_timebase.c
    @author  FAE Team
    @date    22-Mar-2023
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
#define _LPTIM_TIMEBASE_C_

/* Files include */
#include <stdio.h>
#include "platform.h"
#include "lptim_timebase.h"

/**
  * @addtogroup MM32L0020_LibSamples
  * @{
  */

/**
  * @addtogroup LPTIM
  * @{
  */

/**
  * @addtogroup LPTIM_TimeBase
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
    NVIC_InitTypeDef            NVIC_InitStruct;
    RCC_ClocksTypeDef           RCC_Clocks;
    LPTIM_TimeBaseInit_TypeDef  LPTIM_TimeBaseStruct;

    RCC_GetClocksFreq(&RCC_Clocks);

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_LPTIM, ENABLE);

    LPTIM_TimeBaseStructInit(&LPTIM_TimeBaseStruct);
    LPTIM_TimeBaseStruct.ClockSource    = LPTIM_CLK_LSI;
    LPTIM_TimeBaseStruct.CountMode      = LPTIM_CNT_Continuous;
    LPTIM_TimeBaseStruct.WorkMode       = LPTIM_MODE_NormalWave;
    LPTIM_TimeBaseStruct.Waveform       = LPTIM_Waveform_CycleSquare;
    LPTIM_TimeBaseStruct.Polarity       = LPTIM_Positive_Wave;
    LPTIM_TimeBaseStruct.ClockDivision  = LPTIM_CLK_DIV1;

     if (LPTIM_CLK_LSI == LPTIM_TimeBaseStruct.ClockSource)
    {
        RCC_LSICmd(ENABLE);

        while (RESET == RCC_GetFlagStatus(RCC_FLAG_LSIRDY))
        {
            __NOP();
        }

        LPTIM_SetCompare(LPTIM1, (LSI_VALUE / 1000) / 2 - 1);
        LPTIM_SetTarget(LPTIM1, (LSI_VALUE / 1000) - 1);
    }
    else
    {
        LPTIM_SetCompare(LPTIM1, (RCC_Clocks.PCLK1_Frequency / 1000) / 2 - 1);
        LPTIM_SetTarget(LPTIM1, (RCC_Clocks.PCLK1_Frequency / 1000) - 1);
    }

    LPTIM_TimeBaseInit(LPTIM1, &LPTIM_TimeBaseStruct);

    LPTIM_ITConfig(LPTIM1, LPTIM_IT_OVIE, ENABLE);

    NVIC_InitStruct.NVIC_IRQChannel = LPTIMER_IRQn;
    NVIC_InitStruct.NVIC_IRQChannelPriority = 0x01;
    NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStruct);

    LPTIM_Cmd(LPTIM1, ENABLE);
}

/***********************************************************************************************************************
  * @brief
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void LPTIM_TimeBase_Sample(void)
{
    uint32_t Count = 0;

    printf("\r\nTest %s", __FUNCTION__);

    LPTIM1_InterruptFlag = 0;

    LPTIM_Configure();

    while (1)
    {
        if (1 == LPTIM1_InterruptFlag)
        {
            LPTIM1_InterruptFlag = 0;

            Count++;

            if (0 == (Count % 100))
            {
                PLATFORM_LED_Toggle(LED1);
            }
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

