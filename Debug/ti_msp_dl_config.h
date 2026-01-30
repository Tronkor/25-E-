/*
 * Copyright (c) 2023, Texas Instruments Incorporated - http://www.ti.com
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*
 *  ============ ti_msp_dl_config.h =============
 *  Configured MSPM0 DriverLib module declarations
 *
 *  DO NOT EDIT - This file is generated for the MSPM0G350X
 *  by the SysConfig tool.
 */
#ifndef ti_msp_dl_config_h
#define ti_msp_dl_config_h

#define CONFIG_MSPM0G350X
#define CONFIG_MSPM0G3507

#if defined(__ti_version__) || defined(__TI_COMPILER_VERSION__)
#define SYSCONFIG_WEAK __attribute__((weak))
#elif defined(__IAR_SYSTEMS_ICC__)
#define SYSCONFIG_WEAK __weak
#elif defined(__GNUC__)
#define SYSCONFIG_WEAK __attribute__((weak))
#endif

#include <ti/devices/msp/msp.h>
#include <ti/driverlib/driverlib.h>
#include <ti/driverlib/m0p/dl_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 *  ======== SYSCFG_DL_init ========
 *  Perform all required MSP DL initialization
 *
 *  This function should be called once at a point before any use of
 *  MSP DL.
 */


/* clang-format off */

#define POWER_STARTUP_DELAY                                                (16)



#define CPUCLK_FREQ                                                     80000000



/* Defines for PWM_0 */
#define PWM_0_INST                                                         TIMA1
#define PWM_0_INST_IRQHandler                                   TIMA1_IRQHandler
#define PWM_0_INST_INT_IRQN                                     (TIMA1_INT_IRQn)
#define PWM_0_INST_CLK_FREQ                                             80000000
/* GPIO defines for channel 0 */
#define GPIO_PWM_0_C0_PORT                                                 GPIOB
#define GPIO_PWM_0_C0_PIN                                          DL_GPIO_PIN_4
#define GPIO_PWM_0_C0_IOMUX                                      (IOMUX_PINCM17)
#define GPIO_PWM_0_C0_IOMUX_FUNC                     IOMUX_PINCM17_PF_TIMA1_CCP0
#define GPIO_PWM_0_C0_IDX                                    DL_TIMER_CC_0_INDEX
/* GPIO defines for channel 1 */
#define GPIO_PWM_0_C1_PORT                                                 GPIOB
#define GPIO_PWM_0_C1_PIN                                          DL_GPIO_PIN_1
#define GPIO_PWM_0_C1_IOMUX                                      (IOMUX_PINCM13)
#define GPIO_PWM_0_C1_IOMUX_FUNC                     IOMUX_PINCM13_PF_TIMA1_CCP1
#define GPIO_PWM_0_C1_IDX                                    DL_TIMER_CC_1_INDEX



/* Defines for TIMER_0 */
#define TIMER_0_INST                                                     (TIMG0)
#define TIMER_0_INST_IRQHandler                                 TIMG0_IRQHandler
#define TIMER_0_INST_INT_IRQN                                   (TIMG0_INT_IRQn)
#define TIMER_0_INST_LOAD_VALUE                                         (56249U)
/* Defines for TIMER_1 */
#define TIMER_1_INST                                                     (TIMA0)
#define TIMER_1_INST_IRQHandler                                 TIMA0_IRQHandler
#define TIMER_1_INST_INT_IRQN                                   (TIMA0_INT_IRQn)
#define TIMER_1_INST_LOAD_VALUE                                          (2499U)



/* Defines for UART_Encoder */
#define UART_Encoder_INST                                                  UART0
#define UART_Encoder_INST_FREQUENCY                                     40000000
#define UART_Encoder_INST_IRQHandler                            UART0_IRQHandler
#define UART_Encoder_INST_INT_IRQN                                UART0_INT_IRQn
#define GPIO_UART_Encoder_RX_PORT                                          GPIOA
#define GPIO_UART_Encoder_TX_PORT                                          GPIOA
#define GPIO_UART_Encoder_RX_PIN                                  DL_GPIO_PIN_11
#define GPIO_UART_Encoder_TX_PIN                                  DL_GPIO_PIN_10
#define GPIO_UART_Encoder_IOMUX_RX                               (IOMUX_PINCM22)
#define GPIO_UART_Encoder_IOMUX_TX                               (IOMUX_PINCM21)
#define GPIO_UART_Encoder_IOMUX_RX_FUNC                IOMUX_PINCM22_PF_UART0_RX
#define GPIO_UART_Encoder_IOMUX_TX_FUNC                IOMUX_PINCM21_PF_UART0_TX
#define UART_Encoder_BAUD_RATE                                            (9600)
#define UART_Encoder_IBRD_40_MHZ_9600_BAUD                                 (260)
#define UART_Encoder_FBRD_40_MHZ_9600_BAUD                                  (27)
/* Defines for UART_K230 */
#define UART_K230_INST                                                     UART1
#define UART_K230_INST_FREQUENCY                                        40000000
#define UART_K230_INST_IRQHandler                               UART1_IRQHandler
#define UART_K230_INST_INT_IRQN                                   UART1_INT_IRQn
#define GPIO_UART_K230_RX_PORT                                             GPIOA
#define GPIO_UART_K230_TX_PORT                                             GPIOA
#define GPIO_UART_K230_RX_PIN                                      DL_GPIO_PIN_9
#define GPIO_UART_K230_TX_PIN                                      DL_GPIO_PIN_8
#define GPIO_UART_K230_IOMUX_RX                                  (IOMUX_PINCM20)
#define GPIO_UART_K230_IOMUX_TX                                  (IOMUX_PINCM19)
#define GPIO_UART_K230_IOMUX_RX_FUNC                   IOMUX_PINCM20_PF_UART1_RX
#define GPIO_UART_K230_IOMUX_TX_FUNC                   IOMUX_PINCM19_PF_UART1_TX
#define UART_K230_BAUD_RATE                                             (115200)
#define UART_K230_IBRD_40_MHZ_115200_BAUD                                   (21)
#define UART_K230_FBRD_40_MHZ_115200_BAUD                                   (45)





/* Port definition for Pin Group LASER */
#define LASER_PORT                                                       (GPIOA)

/* Defines for ON: GPIOA.27 with pinCMx 60 on package pin 31 */
#define LASER_ON_PIN                                            (DL_GPIO_PIN_27)
#define LASER_ON_IOMUX                                           (IOMUX_PINCM60)
/* Port definition for Pin Group BELL */
#define BELL_PORT                                                        (GPIOA)

/* Defines for RING: GPIOA.29 with pinCMx 4 on package pin 36 */
#define BELL_RING_PIN                                           (DL_GPIO_PIN_29)
#define BELL_RING_IOMUX                                           (IOMUX_PINCM4)
/* Defines for AIN1: GPIOA.13 with pinCMx 35 on package pin 6 */
#define TB6612_AIN1_PORT                                                 (GPIOA)
#define TB6612_AIN1_PIN                                         (DL_GPIO_PIN_13)
#define TB6612_AIN1_IOMUX                                        (IOMUX_PINCM35)
/* Defines for AIN2: GPIOA.12 with pinCMx 34 on package pin 5 */
#define TB6612_AIN2_PORT                                                 (GPIOA)
#define TB6612_AIN2_PIN                                         (DL_GPIO_PIN_12)
#define TB6612_AIN2_IOMUX                                        (IOMUX_PINCM34)
/* Defines for BIN1: GPIOB.0 with pinCMx 12 on package pin 47 */
#define TB6612_BIN1_PORT                                                 (GPIOB)
#define TB6612_BIN1_PIN                                          (DL_GPIO_PIN_0)
#define TB6612_BIN1_IOMUX                                        (IOMUX_PINCM12)
/* Defines for BIN2: GPIOB.16 with pinCMx 33 on package pin 4 */
#define TB6612_BIN2_PORT                                                 (GPIOB)
#define TB6612_BIN2_PIN                                         (DL_GPIO_PIN_16)
#define TB6612_BIN2_IOMUX                                        (IOMUX_PINCM33)
/* Port definition for Pin Group Encoder1 */
#define Encoder1_PORT                                                    (GPIOA)

/* Defines for E1A: GPIOA.14 with pinCMx 36 on package pin 7 */
// groups represented: ["Encoder2","Encoder1"]
// pins affected: ["E2A","E2B","E1A","E1B"]
#define GPIO_MULTIPLE_GPIOA_INT_IRQN                            (GPIOA_INT_IRQn)
#define GPIO_MULTIPLE_GPIOA_INT_IIDX            (DL_INTERRUPT_GROUP1_IIDX_GPIOA)
#define Encoder1_E1A_IIDX                                   (DL_GPIO_IIDX_DIO14)
#define Encoder1_E1A_PIN                                        (DL_GPIO_PIN_14)
#define Encoder1_E1A_IOMUX                                       (IOMUX_PINCM36)
/* Defines for E1B: GPIOA.16 with pinCMx 38 on package pin 9 */
#define Encoder1_E1B_IIDX                                   (DL_GPIO_IIDX_DIO16)
#define Encoder1_E1B_PIN                                        (DL_GPIO_PIN_16)
#define Encoder1_E1B_IOMUX                                       (IOMUX_PINCM38)
/* Port definition for Pin Group Encoder2 */
#define Encoder2_PORT                                                    (GPIOA)

/* Defines for E2A: GPIOA.7 with pinCMx 14 on package pin 49 */
#define Encoder2_E2A_IIDX                                    (DL_GPIO_IIDX_DIO7)
#define Encoder2_E2A_PIN                                         (DL_GPIO_PIN_7)
#define Encoder2_E2A_IOMUX                                       (IOMUX_PINCM14)
/* Defines for E2B: GPIOA.30 with pinCMx 5 on package pin 37 */
#define Encoder2_E2B_IIDX                                   (DL_GPIO_IIDX_DIO30)
#define Encoder2_E2B_PIN                                        (DL_GPIO_PIN_30)
#define Encoder2_E2B_IOMUX                                        (IOMUX_PINCM5)
/* Port definition for Pin Group KEY */
#define KEY_PORT                                                         (GPIOB)

/* Defines for K0: GPIOB.24 with pinCMx 52 on package pin 23 */
#define KEY_K0_PIN                                              (DL_GPIO_PIN_24)
#define KEY_K0_IOMUX                                             (IOMUX_PINCM52)
/* Defines for Key1: GPIOB.27 with pinCMx 58 on package pin 29 */
#define KEY_Key1_PIN                                            (DL_GPIO_PIN_27)
#define KEY_Key1_IOMUX                                           (IOMUX_PINCM58)
/* Defines for Key2: GPIOB.26 with pinCMx 57 on package pin 28 */
#define KEY_Key2_PIN                                            (DL_GPIO_PIN_26)
#define KEY_Key2_IOMUX                                           (IOMUX_PINCM57)
/* Defines for Key3: GPIOB.23 with pinCMx 51 on package pin 22 */
#define KEY_Key3_PIN                                            (DL_GPIO_PIN_23)
#define KEY_Key3_IOMUX                                           (IOMUX_PINCM51)
/* Defines for Key4: GPIOB.22 with pinCMx 50 on package pin 21 */
#define KEY_Key4_PIN                                            (DL_GPIO_PIN_22)
#define KEY_Key4_IOMUX                                           (IOMUX_PINCM50)
/* Defines for Key5: GPIOB.21 with pinCMx 49 on package pin 20 */
#define KEY_Key5_PIN                                            (DL_GPIO_PIN_21)
#define KEY_Key5_IOMUX                                           (IOMUX_PINCM49)
/* Defines for Key6: GPIOB.14 with pinCMx 31 on package pin 2 */
#define KEY_Key6_PIN                                            (DL_GPIO_PIN_14)
#define KEY_Key6_IOMUX                                           (IOMUX_PINCM31)
/* Defines for Key7: GPIOB.10 with pinCMx 27 on package pin 62 */
#define KEY_Key7_PIN                                            (DL_GPIO_PIN_10)
#define KEY_Key7_IOMUX                                           (IOMUX_PINCM27)
/* Defines for Key8: GPIOB.11 with pinCMx 28 on package pin 63 */
#define KEY_Key8_PIN                                            (DL_GPIO_PIN_11)
#define KEY_Key8_IOMUX                                           (IOMUX_PINCM28)
/* Port definition for Pin Group LED */
#define LED_PORT                                                         (GPIOA)

/* Defines for blue: GPIOA.15 with pinCMx 37 on package pin 8 */
#define LED_blue_PIN                                            (DL_GPIO_PIN_15)
#define LED_blue_IOMUX                                           (IOMUX_PINCM37)
/* Defines for red: GPIOA.22 with pinCMx 47 on package pin 18 */
#define LED_red_PIN                                             (DL_GPIO_PIN_22)
#define LED_red_IOMUX                                            (IOMUX_PINCM47)
/* Port definition for Pin Group Grey_Sensor */
#define Grey_Sensor_PORT                                                 (GPIOB)

/* Defines for P1: GPIOB.2 with pinCMx 15 on package pin 50 */
#define Grey_Sensor_P1_PIN                                       (DL_GPIO_PIN_2)
#define Grey_Sensor_P1_IOMUX                                     (IOMUX_PINCM15)
/* Defines for P2: GPIOB.12 with pinCMx 29 on package pin 64 */
#define Grey_Sensor_P2_PIN                                      (DL_GPIO_PIN_12)
#define Grey_Sensor_P2_IOMUX                                     (IOMUX_PINCM29)
/* Defines for P3: GPIOB.3 with pinCMx 16 on package pin 51 */
#define Grey_Sensor_P3_PIN                                       (DL_GPIO_PIN_3)
#define Grey_Sensor_P3_IOMUX                                     (IOMUX_PINCM16)
/* Defines for P4: GPIOB.13 with pinCMx 30 on package pin 1 */
#define Grey_Sensor_P4_PIN                                      (DL_GPIO_PIN_13)
#define Grey_Sensor_P4_IOMUX                                     (IOMUX_PINCM30)
/* Defines for P5: GPIOB.17 with pinCMx 43 on package pin 14 */
#define Grey_Sensor_P5_PIN                                      (DL_GPIO_PIN_17)
#define Grey_Sensor_P5_IOMUX                                     (IOMUX_PINCM43)
/* Defines for P6: GPIOB.19 with pinCMx 45 on package pin 16 */
#define Grey_Sensor_P6_PIN                                      (DL_GPIO_PIN_19)
#define Grey_Sensor_P6_IOMUX                                     (IOMUX_PINCM45)
/* Defines for P7: GPIOB.20 with pinCMx 48 on package pin 19 */
#define Grey_Sensor_P7_PIN                                      (DL_GPIO_PIN_20)
#define Grey_Sensor_P7_IOMUX                                     (IOMUX_PINCM48)
/* Defines for P8: GPIOB.25 with pinCMx 56 on package pin 27 */
#define Grey_Sensor_P8_PIN                                      (DL_GPIO_PIN_25)
#define Grey_Sensor_P8_IOMUX                                     (IOMUX_PINCM56)
/* Defines for P9: GPIOB.6 with pinCMx 23 on package pin 58 */
#define Grey_Sensor_P9_PIN                                       (DL_GPIO_PIN_6)
#define Grey_Sensor_P9_IOMUX                                     (IOMUX_PINCM23)
/* Defines for P10: GPIOB.7 with pinCMx 24 on package pin 59 */
#define Grey_Sensor_P10_PIN                                      (DL_GPIO_PIN_7)
#define Grey_Sensor_P10_IOMUX                                    (IOMUX_PINCM24)
/* Defines for P11: GPIOB.8 with pinCMx 25 on package pin 60 */
#define Grey_Sensor_P11_PIN                                      (DL_GPIO_PIN_8)
#define Grey_Sensor_P11_IOMUX                                    (IOMUX_PINCM25)
/* Defines for P12: GPIOB.9 with pinCMx 26 on package pin 61 */
#define Grey_Sensor_P12_PIN                                      (DL_GPIO_PIN_9)
#define Grey_Sensor_P12_IOMUX                                    (IOMUX_PINCM26)
/* Port definition for Pin Group STEP_MOTOR */
#define STEP_MOTOR_PORT                                                  (GPIOA)

/* Defines for motorA: GPIOA.0 with pinCMx 1 on package pin 33 */
#define STEP_MOTOR_motorA_PIN                                    (DL_GPIO_PIN_0)
#define STEP_MOTOR_motorA_IOMUX                                   (IOMUX_PINCM1)
/* Defines for motorB: GPIOA.1 with pinCMx 2 on package pin 34 */
#define STEP_MOTOR_motorB_PIN                                    (DL_GPIO_PIN_1)
#define STEP_MOTOR_motorB_IOMUX                                   (IOMUX_PINCM2)
/* Defines for KEY_UP: GPIOA.2 with pinCMx 7 on package pin 42 */
#define KEY_YT_KEY_UP_PORT                                               (GPIOA)
#define KEY_YT_KEY_UP_PIN                                        (DL_GPIO_PIN_2)
#define KEY_YT_KEY_UP_IOMUX                                       (IOMUX_PINCM7)
/* Defines for KEY_DOWN: GPIOA.26 with pinCMx 59 on package pin 30 */
#define KEY_YT_KEY_DOWN_PORT                                             (GPIOA)
#define KEY_YT_KEY_DOWN_PIN                                     (DL_GPIO_PIN_26)
#define KEY_YT_KEY_DOWN_IOMUX                                    (IOMUX_PINCM59)
/* Defines for KEY_LEFT: GPIOB.18 with pinCMx 44 on package pin 15 */
#define KEY_YT_KEY_LEFT_PORT                                             (GPIOB)
#define KEY_YT_KEY_LEFT_PIN                                     (DL_GPIO_PIN_18)
#define KEY_YT_KEY_LEFT_IOMUX                                    (IOMUX_PINCM44)
/* Defines for KEY_RIGHT: GPIOA.17 with pinCMx 39 on package pin 10 */
#define KEY_YT_KEY_RIGHT_PORT                                            (GPIOA)
#define KEY_YT_KEY_RIGHT_PIN                                    (DL_GPIO_PIN_17)
#define KEY_YT_KEY_RIGHT_IOMUX                                   (IOMUX_PINCM39)
/* Defines for ADJUST: GPIOA.18 with pinCMx 40 on package pin 11 */
#define KEY_YT_ADJUST_PORT                                               (GPIOA)
#define KEY_YT_ADJUST_PIN                                       (DL_GPIO_PIN_18)
#define KEY_YT_ADJUST_IOMUX                                      (IOMUX_PINCM40)
/* Port definition for Pin Group DIR */
#define DIR_PORT                                                         (GPIOA)

/* Defines for A: GPIOA.28 with pinCMx 3 on package pin 35 */
#define DIR_A_PIN                                               (DL_GPIO_PIN_28)
#define DIR_A_IOMUX                                               (IOMUX_PINCM3)
/* Defines for B: GPIOA.31 with pinCMx 6 on package pin 39 */
#define DIR_B_PIN                                               (DL_GPIO_PIN_31)
#define DIR_B_IOMUX                                               (IOMUX_PINCM6)
/* Port definition for Pin Group EN */
#define EN_PORT                                                          (GPIOB)

/* Defines for MA: GPIOB.15 with pinCMx 32 on package pin 3 */
#define EN_MA_PIN                                               (DL_GPIO_PIN_15)
#define EN_MA_IOMUX                                              (IOMUX_PINCM32)
/* Defines for MB: GPIOB.5 with pinCMx 18 on package pin 53 */
#define EN_MB_PIN                                                (DL_GPIO_PIN_5)
#define EN_MB_IOMUX                                              (IOMUX_PINCM18)

/* clang-format on */

void SYSCFG_DL_init(void);
void SYSCFG_DL_initPower(void);
void SYSCFG_DL_GPIO_init(void);
void SYSCFG_DL_SYSCTL_init(void);
void SYSCFG_DL_PWM_0_init(void);
void SYSCFG_DL_TIMER_0_init(void);
void SYSCFG_DL_TIMER_1_init(void);
void SYSCFG_DL_UART_Encoder_init(void);
void SYSCFG_DL_UART_K230_init(void);


bool SYSCFG_DL_saveConfiguration(void);
bool SYSCFG_DL_restoreConfiguration(void);

#ifdef __cplusplus
}
#endif

#endif /* ti_msp_dl_config_h */
