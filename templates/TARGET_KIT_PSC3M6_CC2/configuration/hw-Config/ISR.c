/*******************************************************************************
* (c) 2021-2026, Infineon Technologies AG, or an affiliate of Infineon
* Technologies AG. All rights reserved.
* This software, associated documentation and materials ("Software") is
* owned by Infineon Technologies AG or one of its affiliates ("Infineon")
* and is protected by and subject to worldwide patent protection, worldwide
* copyright laws, and international treaty provisions. Therefore, you may use
* this Software only as provided in the license agreement accompanying the
* software package from which you obtained this Software. If no license
* agreement applies, then any use, reproduction, modification, translation, or
* compilation of this Software is prohibited without the express written
* permission of Infineon.
*
* Disclaimer: UNLESS OTHERWISE EXPRESSLY AGREED WITH INFINEON, THIS SOFTWARE
* IS PROVIDED AS-IS, WITH NO WARRANTY OF ANY KIND, EXPRESS OR IMPLIED,
* INCLUDING, BUT NOT LIMITED TO, ALL WARRANTIES OF NON-INFRINGEMENT OF
* THIRD-PARTY RIGHTS AND IMPLIED WARRANTIES SUCH AS WARRANTIES OF FITNESS FOR A
* SPECIFIC USE/PURPOSE OR MERCHANTABILITY.
* Infineon reserves the right to make changes to the Software without notice.
* You are responsible for properly designing, programming, and testing the
* functionality and safety of your intended application of the Software, as
* well as complying with any legal requirements related to its use. Infineon
* does not guarantee that the Software will be free from intrusion, data theft
* or loss, or other breaches ("Security Breaches"), and Infineon shall have
* no liability arising out of any Security Breaches. Unless otherwise
* explicitly approved by Infineon, the Software may not be used in any
* application where a failure of the Product or any consequences of the use
* thereof can reasonably be expected to result in personal injury.
*******************************************************************************/
#include "MCU.h"
#include "HardwareIface.h"

/* ISR0: fast control loop */
static inline void ADC1_ISR0_RunISR()
{
    /* Clear interrupt */
    Cy_HPPASS_SAR_Result_ClearInterrupt(CY_HPPASS_INTR_SAR_RESULT_GROUP_0);
    //Cy_GPIO_Set(TEST_1_PORT, TEST_1_PIN);    
    MCU_RunISR0(MOTOR_CTRL_ID_MOTOR0);                                                /*Execute control loop*/
    //Cy_GPIO_Clr(TEST_1_PORT, TEST_1_PIN);
}

/* ISR1: slow control loop */
static inline void SYNC_ISR1_RunISR()
{    
    // Clear ISR1 interrupt
    Cy_TCPWM_ClearInterrupt(SYNC_ISR1_HW, SYNC_ISR1_NUM, CY_TCPWM_INT_ON_CC0);
    //Cy_GPIO_Set(TEST_2_PORT, TEST_2_PIN);
    MCU_RunISR1(MOTOR_CTRL_ID_MOTOR0);
    //Cy_GPIO_Clr(TEST_2_PORT, TEST_2_PIN);  
}

#if (MOTOR_CTRL_MOTOR1_ENABLED)
static inline void ADC1_ISR0_M1_RunISR()
{
  Cy_HPPASS_SAR_Result_ClearInterrupt(CY_HPPASS_INTR_SAR_RESULT_GROUP_1);
  MCU_RunISR0(MOTOR_CTRL_ID_MOTOR1);
}

static inline void SYNC_ISR1_M1_RunISR()
{
  Cy_TCPWM_ClearInterrupt(SYNC_ISR1_M1_HW, SYNC_ISR1_M1_NUM, CY_TCPWM_INT_ON_CC0);
  MCU_RunISR1(MOTOR_CTRL_ID_MOTOR1);
}
#endif

#if (MOTOR_CTRL_MOTOR2_ENABLED)
static inline void ADC1_ISR0_M2_RunISR()
{
  Cy_HPPASS_SAR_Result_ClearInterrupt(CY_HPPASS_INTR_SAR_RESULT_GROUP_2);
  MCU_RunISR0(MOTOR_CTRL_ID_MOTOR2);
}

static inline void SYNC_ISR1_M2_RunISR()
{
  Cy_TCPWM_ClearInterrupt(SYNC_ISR1_M2_HW, SYNC_ISR1_M2_NUM, CY_TCPWM_INT_ON_CC0);
  MCU_RunISR1(MOTOR_CTRL_ID_MOTOR2);
}
#endif

#if (MOTOR_CTRL_MOTOR3_ENABLED)
static inline void ADC1_ISR0_M3_RunISR()
{
  Cy_HPPASS_SAR_Result_ClearInterrupt(CY_HPPASS_INTR_SAR_RESULT_GROUP_3);
  MCU_RunISR0(MOTOR_CTRL_ID_MOTOR3);
}

static inline void SYNC_ISR1_M3_RunISR()
{
  Cy_TCPWM_ClearInterrupt(SYNC_ISR1_M3_HW, SYNC_ISR1_M3_NUM, CY_TCPWM_INT_ON_CC0);
  MCU_RunISR1(MOTOR_CTRL_ID_MOTOR3);
}
#endif



/* Interrupt Configurations */
void MCU_InitInterrupts(uint8_t motor_id)
{
  if(motor_id == MOTOR_CTRL_ID_MOTOR0) 
  {
    // Interrupt callbacks and priorities (higher value = lower urgency)
    // ISR1
    cy_stc_sysint_t ISR1_cfg = {.intrSrc = SYNC_ISR1_IRQ, .intrPriority = 5};
    Cy_SysInt_Init(&ISR1_cfg, SYNC_ISR1_RunISR);

    // ISR0
    /* The interrupt configuration structure of ADC group 0 done */
    cy_stc_sysint_t ISR0_cfg = {.intrSrc = pass_interrupt_sar_entry_done_0_IRQn,.intrPriority = 1U};
    Cy_SysInt_Init(&ISR0_cfg, ADC1_ISR0_RunISR);
    Cy_HPPASS_SAR_Result_SetInterruptMask(CY_HPPASS_INTR_SAR_RESULT_GROUP_0);

    // NVIC connections
    mcu[motor_id].interrupt.nvic_adc0_isr0 = ISR0_cfg.intrSrc;
    mcu[motor_id].interrupt.nvic_sync_isr1 = ISR1_cfg.intrSrc;

    NVIC_ClearPendingIRQ(mcu[motor_id].interrupt.nvic_adc0_isr0);
    NVIC_ClearPendingIRQ(mcu[motor_id].interrupt.nvic_sync_isr1);
  }
#if (MOTOR_CTRL_MOTOR1_ENABLED)
  else if(motor_id == MOTOR_CTRL_ID_MOTOR1)
  {
    cy_stc_sysint_t ISR1_cfg_m1 = {.intrSrc = SYNC_ISR1_M1_IRQ, .intrPriority = 5};
    Cy_SysInt_Init(&ISR1_cfg_m1, SYNC_ISR1_M1_RunISR);

    cy_stc_sysint_t ISR0_cfg_m1 = {.intrSrc = pass_interrupt_sar_entry_done_1_IRQn, .intrPriority = 1U};
    Cy_SysInt_Init(&ISR0_cfg_m1, ADC1_ISR0_M1_RunISR);
    Cy_HPPASS_SAR_Result_SetInterruptMask(CY_HPPASS_INTR_SAR_RESULT_GROUP_1 |
                                          Cy_HPPASS_SAR_Result_GetInterruptMask());

    mcu[motor_id].interrupt.nvic_adc0_isr0 = ISR0_cfg_m1.intrSrc;
    mcu[motor_id].interrupt.nvic_sync_isr1 = ISR1_cfg_m1.intrSrc;

    NVIC_ClearPendingIRQ(mcu[motor_id].interrupt.nvic_adc0_isr0);
    NVIC_ClearPendingIRQ(mcu[motor_id].interrupt.nvic_sync_isr1);
  }
#endif

#if (MOTOR_CTRL_MOTOR2_ENABLED)
  else if(motor_id == MOTOR_CTRL_ID_MOTOR2)
  {
    cy_stc_sysint_t ISR1_cfg_m2 = {.intrSrc = SYNC_ISR1_M2_IRQ, .intrPriority = 5};
    Cy_SysInt_Init(&ISR1_cfg_m2, SYNC_ISR1_M2_RunISR);

    cy_stc_sysint_t ISR0_cfg_m2 = {.intrSrc = pass_interrupt_sar_entry_done_2_IRQn, .intrPriority = 1U};
    Cy_SysInt_Init(&ISR0_cfg_m2, ADC1_ISR0_M2_RunISR);
    Cy_HPPASS_SAR_Result_SetInterruptMask(CY_HPPASS_INTR_SAR_RESULT_GROUP_2 |
                                          Cy_HPPASS_SAR_Result_GetInterruptMask());

    mcu[motor_id].interrupt.nvic_adc0_isr0 = ISR0_cfg_m2.intrSrc;
    mcu[motor_id].interrupt.nvic_sync_isr1 = ISR1_cfg_m2.intrSrc;

    NVIC_ClearPendingIRQ(mcu[motor_id].interrupt.nvic_adc0_isr0);
    NVIC_ClearPendingIRQ(mcu[motor_id].interrupt.nvic_sync_isr1);
  }
#endif

#if (MOTOR_CTRL_MOTOR3_ENABLED)
  else if(motor_id == MOTOR_CTRL_ID_MOTOR3)
  {
    cy_stc_sysint_t ISR1_cfg_m3 = {.intrSrc = SYNC_ISR1_M3_IRQ, .intrPriority = 5};
    Cy_SysInt_Init(&ISR1_cfg_m3, SYNC_ISR1_M3_RunISR);

    cy_stc_sysint_t ISR0_cfg_m3 = {.intrSrc = pass_interrupt_sar_entry_done_3_IRQn, .intrPriority = 1U};
    Cy_SysInt_Init(&ISR0_cfg_m3, ADC1_ISR0_M3_RunISR);
    Cy_HPPASS_SAR_Result_SetInterruptMask(CY_HPPASS_INTR_SAR_RESULT_GROUP_3 |
                                          Cy_HPPASS_SAR_Result_GetInterruptMask());

    mcu[motor_id].interrupt.nvic_adc0_isr0 = ISR0_cfg_m3.intrSrc;
    mcu[motor_id].interrupt.nvic_sync_isr1 = ISR1_cfg_m3.intrSrc;

    NVIC_ClearPendingIRQ(mcu[motor_id].interrupt.nvic_adc0_isr0);
    NVIC_ClearPendingIRQ(mcu[motor_id].interrupt.nvic_sync_isr1);
  }
#endif

  
}
