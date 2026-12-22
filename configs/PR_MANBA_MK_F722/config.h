/*
 * This file is part of Betaflight.
 *
 * Betaflight is free software. You can redistribute this software
 * and/or modify this software under the terms of the GNU General
 * Public License as published by the Free Software Foundation,
 * either version 3 of the License, or (at your option) any later
 * version.
 *
 * Betaflight is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details.
 */

#pragma once

// PR_MANBA_MK_F722 — STM32F722RET6 (LQFP64, U11)，引脚以 Netlist_MANBA_MK_F722.tel 为准，
// 按 F722 LQFP64 引脚表解读（无 PC5：U11.25=PB0 … U11.29=PB11，U11.30=VCAP1）。
// 与官方 MAMBAF722_2022B 对比：电机/串口/SPI/I2C/ADC/蜂鸣器/LED_STRIP 完全一致；差异：
//   - 陀螺仪支持多型号（同 PR_F722-BT_v1.8 公版）
//   - 闪存 PY28Q128HA（PY25Q128 驱动）、气压计 SPA06-003（DPS310 驱动 SPL07/SPA06 分支）
//   - LED_GYRO(PC14) 改为陀螺仪状态灯；PC2 未连接，无 PINIO1
//   - U25 CH32V203 在 SPI2 上模拟 MAX7456；UART4 接板载 CH591 蓝牙 (MOD1)

#define FC_TARGET_MCU     STM32F7X2

#define BOARD_NAME        PR_MANBA_MK_F722
#define MANUFACTURER_ID   DIAT

#define USE_ACC
#define USE_ACC_SPI_ICM42688P
#define USE_ACC_SPI_LSM6DSV16X

#define USE_GYRO
#define USE_GYRO_SPI_ICM42688P
#define USE_GYRO_SPI_LSM6DSV16X
#define USE_ACCGYRO_LSM6DSV16X
// LSM6DSK320X：低量程通道 ±16g / ±2000dps，不启用 ±320g 高G通道
#define USE_ACCGYRO_LSM6DSK320X

#define USE_ACCGYRO_IIM42652
#define USE_ACCGYRO_ICM40608

#define USE_BARO
#define USE_BARO_DPS310    // SPA06-003 (U12, I2C1)
#define USE_MAG
#define USE_GPS
#define USE_I2C_PULLUP

#define USE_FLASH
#define USE_FLASH_PY25Q128HA   // U2 PY28Q128HA, SPI3

#define USE_OSD_SD
#define USE_MAX7456
#define DEFAULT_OSD_DISPLAYPORT_DEVICE OSD_DISPLAYPORT_DEVICE_MAX7456

#define USE_LED_STRIP
#define USE_PINIO

#define BEEPER_PIN           PB2

#define MOTOR1_PIN           PC8
#define MOTOR2_PIN           PC9
#define MOTOR3_PIN           PA8
#define MOTOR4_PIN           PA9
#define MOTOR5_PIN           PB0
#define MOTOR6_PIN           PB1
#define MOTOR7_PIN           PA10
#define MOTOR8_PIN           PB4

#define LED_STRIP_PIN        PB3

#define UART1_TX_PIN         PB6
#define UART1_RX_PIN         PB7
#define UART2_TX_PIN         PA2
#define UART2_RX_PIN         PA3
#define UART3_TX_PIN         PB10
#define UART3_RX_PIN         PB11
#define UART4_TX_PIN         PA0     // -> CH591 BT_U1RX
#define UART4_RX_PIN         PA1     // <- CH591 BT_U1TX
#define UART5_TX_PIN         PC12
#define UART5_RX_PIN         PD2
#define UART6_TX_PIN         PC6
#define UART6_RX_PIN         PC7     // 同时接 ESC 插座 CN7/CN9 第 7 脚 (遥测)

#define I2C1_SCL_PIN         PB8
#define I2C1_SDA_PIN         PB9

// 网表：LED0(U10 橙) -> PC15，LED_GYRO(U7 蓝) -> PC14，均为低有效
#define LED0_PIN             PC15
#define GYRO_LED_PIN         PC14
#define GYRO_LED_BLINK

#define SPI1_SCK_PIN         PA5
#define SPI1_SDI_PIN         PA6
#define SPI1_SDO_PIN         PA7
#define SPI2_SCK_PIN         PB13
#define SPI2_SDI_PIN         PB14
#define SPI2_SDO_PIN         PB15
#define SPI3_SCK_PIN         PC10
#define SPI3_SDI_PIN         PC11
#define SPI3_SDO_PIN         PB5

#define ADC_VBAT_PIN         PC1
#define ADC_CURR_PIN         PC3

// 12V_EN (PC0, R11 上拉)：USB 单独供电时保持关闭，VBAT > 6.00V 且 USER1 未激活时开启
#define PINIO2_PIN           PC0
#define PINIO2_VBAT_ENABLE_THRESHOLD 600
#define PINIO2_CONFIG        129
#define PINIO2_BOX           40

#define FLASH_CS_PIN         PA15
#define MAX7456_SPI_CS_PIN   PB12
#define GYRO_1_CS_PIN        PA4
#define GYRO_1_EXTI_PIN      PC4
// IMUCLK 接 PC13，F722 上 PC13 无定时器复用，不能启用 USE_GYRO_CLKIN

#define TIMER_PIN_MAPPING \
    TIMER_PIN_MAP( 0, PB9 , 2, -1) \
    TIMER_PIN_MAP( 1, PC8 , 2,  0) \
    TIMER_PIN_MAP( 2, PC9 , 2,  0) \
    TIMER_PIN_MAP( 3, PA8 , 1,  0) \
    TIMER_PIN_MAP( 4, PA9 , 1,  0) \
    TIMER_PIN_MAP( 5, PB8 , 1,  0) \
    TIMER_PIN_MAP( 6, PB3 , 1,  0) \
    TIMER_PIN_MAP( 7, PB0 , 2,  0) \
    TIMER_PIN_MAP( 8, PB1 , 2,  0) \
    TIMER_PIN_MAP( 9, PA10, 1,  0) \
    TIMER_PIN_MAP(10, PB4 , 1,  0)

#define ADC3_DMA_OPT         0
#define ADC_INSTANCE         ADC3

#define MAG_I2C_INSTANCE     I2CDEV_1
#define BARO_I2C_INSTANCE    I2CDEV_1
#define MAX7456_SPI_INSTANCE SPI2
#define FLASH_SPI_INSTANCE   SPI3
#define GYRO_1_SPI_INSTANCE  SPI1
#define GYRO_1_ALIGN         CW270_DEG   // 沿用官方 MAMBAF722_2022B

#define DEFAULT_BLACKBOX_DEVICE       BLACKBOX_DEVICE_FLASH
#define DEFAULT_DSHOT_BURST           DSHOT_DMAR_ON
#define DEFAULT_CURRENT_METER_SOURCE  CURRENT_METER_ADC
#define DEFAULT_VOLTAGE_METER_SOURCE  VOLTAGE_METER_ADC
#define DEFAULT_VOLTAGE_METER_SCALE   110   // R39=10k / R40=1k
#define DEFAULT_CURRENT_METER_SCALE   115   // 电流计在电调侧，沿用官方值

#define BEEPER_INVERTED
#define SYSTEM_HSE_MHZ                8

#define MSP_UART             SERIAL_PORT_UART4   // 板载 CH591 蓝牙
