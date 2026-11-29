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
#include "ParamConfig.h"

TEMP_SENS_LUT_t Temp_Sens_LUT = {
    .step     = 1.0f / (TEMP_SENS_LUT_WIDTH + 1.0f),            // [%], normalized voltage wrt Vcc
    .step_inv = (TEMP_SENS_LUT_WIDTH + 1.0f),                   // [1/%], inverse normalized voltage
    .val      = {
        109.5f, 85.4f, 71.7f, 62.0f, 54.3f, 47.7f, 41.9f, 36.5f,
        31.4f, 26.3f, 21.2f, 16.0f, 10.2f,  3.7f, -4.3f, -16.1f
    } // [degree C]
};

/* Runtime storage for the per-motor ADC scale factors mcu[].adc_scale_ptr points to. */
static MCU_ADC_SCALE_t mcu_adc_scale[MOTOR_CTRL_NO_OF_MOTOR];

/* MCU handler for peripheral configuration*/
MCU_t mcu[MOTOR_CTRL_NO_OF_MOTOR] = {
    [0] = {
        .adc_scale_ptr  = &mcu_adc_scale[0],
        .isr0_cfg       = { ADC0_ISR0_HW, ADC0_ISR0_NUM, &ADC0_ISR0_config },
        .pwm_cfg        = {
            [0] = { PWM_U_HW, PWM_U_NUM, &PWM_U_config },
            [1] = { PWM_V_HW, PWM_V_NUM, &PWM_V_config },
            [2] = { PWM_W_HW, PWM_W_NUM, &PWM_W_config },
        },
        .sync_isr1_cfg  = { SYNC_ISR1_HW, SYNC_ISR1_NUM, &SYNC_ISR1_config },
        .pwm_pin        = {
            [0] = { PWMUL_PORT, PWMUL_NUM, PWMUL_HSIOM },
            [1] = { PWMUH_PORT, PWMUH_NUM, PWMUH_HSIOM },
            [2] = { PWMVL_PORT, PWMVL_NUM, PWMVL_HSIOM },
            [3] = { PWMVH_PORT, PWMVH_NUM, PWMVH_HSIOM },
            [4] = { PWMWL_PORT, PWMWL_NUM, PWMWL_HSIOM },
            [5] = { PWMWH_PORT, PWMWH_NUM, PWMWH_HSIOM },
        },
        .n_fault        = { N_FAULT_HW_PORT, N_FAULT_HW_NUM, HSIOM_SEL_GPIO },
        .dir_btn        = { N_DIR_PUSHBTN_PORT, N_DIR_PUSHBTN_NUM, HSIOM_SEL_GPIO },
        .dir_led        = { DIR_LED_PORT, DIR_LED_NUM, HSIOM_SEL_GPIO },
        .fault_led      = { FAULT_LED_ALL_PORT, FAULT_LED_ALL_NUM, HSIOM_SEL_GPIO },
        .adc_ch_idx     = {
            ADC_SAMP_IU_CHAN_IDX, ADC_SAMP_IW_CHAN_IDX, ADC_SAMP_IW_CHAN_IDX,
            ADC_SAMP_VBUS_CHAN_IDX, ADC_SAMP_VPOT_CHAN_IDX, ADC_SAMP_TEMP_CHAN_IDX
        },
    },
#if (MOTOR_CTRL_MOTOR1_ENABLED)
    [1] = {
        .adc_scale_ptr  = &mcu_adc_scale[1],
        .isr0_cfg       = { ADC0_ISR0_M1_HW, ADC0_ISR0_M1_NUM, &ADC0_ISR0_M1_config },
        .pwm_cfg        = {
            [0] = { PWM_U_M1_HW, PWM_U_M1_NUM, &PWM_U_M1_config },
            [1] = { PWM_V_M1_HW, PWM_V_M1_NUM, &PWM_V_M1_config },
            [2] = { PWM_W_M1_HW, PWM_W_M1_NUM, &PWM_W_M1_config },
        },
        .sync_isr1_cfg  = { SYNC_ISR1_M1_HW, SYNC_ISR1_M1_NUM, &SYNC_ISR1_M1_config },
        .pwm_pin        = {
            [0] = { PWMUL_M1_PORT, PWMUL_M1_NUM, PWMUL_M1_HSIOM },
            [1] = { PWMUH_M1_PORT, PWMUH_M1_NUM, PWMUH_M1_HSIOM },
            [2] = { PWMVL_M1_PORT, PWMVL_M1_NUM, PWMVL_M1_HSIOM },
            [3] = { PWMVH_M1_PORT, PWMVH_M1_NUM, PWMVH_M1_HSIOM },
            [4] = { PWMWL_M1_PORT, PWMWL_M1_NUM, PWMWL_M1_HSIOM },
            [5] = { PWMWH_M1_PORT, PWMWH_M1_NUM, PWMWH_M1_HSIOM },
        },
        .n_fault        = { N_FAULT_HW_M1_PORT, N_FAULT_HW_M1_NUM, HSIOM_SEL_GPIO },
        .dir_btn        = { N_DIR_PUSHBTN_M1_PORT, N_DIR_PUSHBTN_M1_NUM, HSIOM_SEL_GPIO },
        .dir_led        = { DIR_LED_PORT, DIR_LED_NUM, HSIOM_SEL_GPIO },
        .fault_led      = { FAULT_LED_ALL_PORT, FAULT_LED_ALL_NUM, HSIOM_SEL_GPIO },
        .adc_ch_idx     = {
            ADC_SAMP_IU_M1_CHAN_IDX, ADC_SAMP_IW_M1_CHAN_IDX, ADC_SAMP_IW_M1_CHAN_IDX,
            ADC_SAMP_VBUS_CHAN_IDX, ADC_SAMP_VPOT_1_CHAN_IDX, ADC_SAMP_TEMP_CHAN_IDX
        },
    }
#endif
#if (MOTOR_CTRL_MOTOR2_ENABLED)
    , [2] = {
        .adc_scale_ptr  = &mcu_adc_scale[2],
        .isr0_cfg       = { ADC0_ISR0_M2_HW, ADC0_ISR0_M2_NUM, &ADC0_ISR0_M2_config },
        .pwm_cfg        = {
            [0] = { PWM_U_M2_HW, PWM_U_M2_NUM, &PWM_U_M2_config },
            [1] = { PWM_V_M2_HW, PWM_V_M2_NUM, &PWM_V_M2_config },
            [2] = { PWM_W_M2_HW, PWM_W_M2_NUM, &PWM_W_M2_config },
        },
        .sync_isr1_cfg  = { SYNC_ISR1_M2_HW, SYNC_ISR1_M2_NUM, &SYNC_ISR1_M2_config },
        .pwm_pin        = {
            [0] = { PWMUL_M2_PORT, PWMUL_M2_NUM, PWMUL_M2_HSIOM },
            [1] = { PWMUH_M2_PORT, PWMUH_M2_NUM, PWMUH_M2_HSIOM },
            [2] = { PWMVL_M2_PORT, PWMVL_M2_NUM, PWMVL_M2_HSIOM },
            [3] = { PWMVH_M2_PORT, PWMVH_M2_NUM, PWMVH_M2_HSIOM },
            [4] = { PWMWL_M2_PORT, PWMWL_M2_NUM, PWMWL_M2_HSIOM },
            [5] = { PWMWH_M2_PORT, PWMWH_M2_NUM, PWMWH_M2_HSIOM },
        },
        .n_fault        = { N_FAULT_HW_M2_PORT, N_FAULT_HW_M2_NUM, HSIOM_SEL_GPIO },
        .dir_btn        = { N_DIR_PUSHBTN_PORT, N_DIR_PUSHBTN_NUM, HSIOM_SEL_GPIO },
        .dir_led        = { DIR_LED_PORT, DIR_LED_NUM, HSIOM_SEL_GPIO },
        .fault_led      = { FAULT_LED_ALL_PORT, FAULT_LED_ALL_NUM, HSIOM_SEL_GPIO },
        .adc_ch_idx     = {
            ADC_SAMP_IU_M2_CHAN_IDX, ADC_SAMP_IW_M2_CHAN_IDX, ADC_SAMP_IW_M2_CHAN_IDX,
            ADC_SAMP_VBUS_CHAN_IDX, ADC_SAMP_VPOT_CHAN_IDX, ADC_SAMP_TEMP_CHAN_IDX
        },
    }
#endif
#if (MOTOR_CTRL_MOTOR3_ENABLED)
    , [3] = {
        .adc_scale_ptr  = &mcu_adc_scale[3],
        .isr0_cfg        = { ADC0_ISR0_M3_HW, ADC0_ISR0_M3_NUM, &ADC0_ISR0_M3_config },
        .pwm_cfg         = {
            [0] = { PWM_U_M3_HW, PWM_U_M3_NUM, &PWM_U_M3_config },
            [1] = { PWM_V_M3_HW, PWM_V_M3_NUM, &PWM_V_M3_config },
            [2] = { PWM_W_M3_HW, PWM_W_M3_NUM, &PWM_W_M3_config },
        },
        .sync_isr1_cfg   = { SYNC_ISR1_M3_HW, SYNC_ISR1_M3_NUM, &SYNC_ISR1_M3_config },
        .pwm_pin         = {
            [0] = { PWMUL_M3_PORT, PWMUL_M3_NUM, PWMUL_M3_HSIOM },
            [1] = { PWMUH_M3_PORT, PWMUH_M3_NUM, PWMUH_M3_HSIOM },
            [2] = { PWMVL_M3_PORT, PWMVL_M3_NUM, PWMVL_M3_HSIOM },
            [3] = { PWMVH_M3_PORT, PWMVH_M3_NUM, PWMVH_M3_HSIOM },
            [4] = { PWMWL_M3_PORT, PWMWL_M3_NUM, PWMWL_M3_HSIOM },
            [5] = { PWMWH_M3_PORT, PWMWH_M3_NUM, PWMWH_M3_HSIOM },
        },
        .n_fault         = { N_FAULT_HW_M3_PORT, N_FAULT_HW_M3_NUM, HSIOM_SEL_GPIO },
        .dir_btn         = { N_DIR_PUSHBTN_M1_PORT, N_DIR_PUSHBTN_M1_NUM, HSIOM_SEL_GPIO },
        .dir_led         = { DIR_LED_PORT, DIR_LED_NUM, HSIOM_SEL_GPIO },
        .fault_led       = { FAULT_LED_ALL_PORT, FAULT_LED_ALL_NUM, HSIOM_SEL_GPIO },
        .adc_ch_idx      = {
            ADC_SAMP_IU_M3_CHAN_IDX, ADC_SAMP_IW_M3_CHAN_IDX, ADC_SAMP_IW_M3_CHAN_IDX,
            ADC_SAMP_VBUS_CHAN_IDX, ADC_SAMP_VPOT_1_CHAN_IDX, ADC_SAMP_TEMP_CHAN_IDX
        },
    }
#endif
};
