/***********************************************************************************************************************
    @file    mm32l0020_it.c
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
#define _MM32L0020_IT_C_

/* Files include */
#include "platform.h"
#include "lpuart_interrupt.h"
#include "mm32l0020_it.h"

/**
  * @addtogroup MM32L0020_LibSamples
  * @{
  */

/**
  * @addtogroup LPUART
  * @{
  */

/**
  * @addtogroup LPUART_Interrupt
  * @{
  */

/* Private typedef ****************************************************************************************************/

/* Private define *****************************************************************************************************/

/* Private macro ******************************************************************************************************/

/* Private variables **************************************************************************************************/

/* Private functions **************************************************************************************************/

/***********************************************************************************************************************
  * @brief  This function handles NMI exception
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void NMI_Handler(void)
{
}

/***********************************************************************************************************************
  * @brief  This function handles Hard Fault exception
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void HardFault_Handler(void)
{
    /* Go to infinite loop when Hard Fault exception occurs */
    while (1)
    {
    }
}

/***********************************************************************************************************************
  * @brief  This function handles SVCall exception
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void SVC_Handler(void)
{
}

/***********************************************************************************************************************
  * @brief  This function handles PendSVC exception
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void PendSV_Handler(void)
{
}

/***********************************************************************************************************************
  * @brief  This function handles SysTick Handler
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void SysTick_Handler(void)
{
    if (0 != PLATFORM_DelayTick)
    {
        PLATFORM_DelayTick--;
    }
}

/***********************************************************************************************************************
  * @brief  This function handles LPUART Handler
  * @note   none
  * @param  none
  * @retval none
  *********************************************************************************************************************/
void LPUART_IRQHandler(void)
{
    uint8_t RxData = 0;

    if (READ_BIT(LPUART1->LPUCON, LPUART_LPUCON_RXIE))
    {
        if (SET == LPUART_GetITStatus(LPUART1, LPUART_LPUIF_RXIF))
        {
            RxData = LPUART_ReceiveData(LPUART1);

            LPUART_ClearITPendingBit(LPUART1, LPUART_LPUIF_RXIF);

            if (0 == LPUART_RxStruct.CompleteFlag)
            {
                LPUART_RxStruct.Buffer[LPUART_RxStruct.CurrentCount++] = RxData;

                if (LPUART_RxStruct.CurrentCount == LPUART_RxStruct.Length)
                {
                    LPUART_RxStruct.CompleteFlag = 1;

                    LPUART_ITConfig(LPUART1, LPUART_LPUCON_RXIE, DISABLE);
                }
            }
        }
    }

    if (READ_BIT(LPUART1->LPUCON, LPUART_LPUCON_TXIE))
    {
        if (SET == LPUART_GetITStatus(LPUART1, LPUART_LPUIF_TXIF))
        {
            LPUART_ClearITPendingBit(LPUART1, LPUART_LPUIF_TXIF);

            if (0 == LPUART_TxStruct.CompleteFlag)
            {
                LPUART_SendData(LPUART1, LPUART_TxStruct.Buffer[LPUART_TxStruct.CurrentCount++]);

                if (LPUART_TxStruct.CurrentCount == LPUART_TxStruct.Length)
                {
                    LPUART_TxStruct.CompleteFlag = 1;

                    LPUART_ITConfig(LPUART1, LPUART_LPUCON_TXIE, DISABLE);
                }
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

