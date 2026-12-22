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
 *
 * See the GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public
 * License along with this software.
 *
 * If not, see <http://www.gnu.org/licenses/>.
 */

#pragma once

// MAMBA_F722_V2_2022B：引脚按网表 Netlist_MAMBA_F722_V2_2022B 核对，与官方 MAMBAF722_2022B 一致。
// IMU U1 = SPI1 (PA4 CS / PC4 EXTI)；IMUCLK(PC13) 经 R17(NC) 未连通，不启用 CLKIN。
// 气压计 U12 = SPA06-003 @ I2C1；Flash U2 = PY25Q128 @ SPI3；OSD U25 = CH32V203 (MAX7456 兼容) @ SPI2。
#define FC_TARGET_MCU     STM32F722

#define BOARD_NAME        MAMBAF722_2022B
#define MANUFACTURER_ID   DIAT

#define USE_GYRO
#define USE_ACC
#define USE_GYRO_SPI_MPU6000
#define USE_ACC_SPI_MPU6000
#define USE_GYRO_SPI_ICM42688P
#define USE_ACC_SPI_ICM42688P
#define USE_GYRO_SPI_LSM6DSV16X
#define USE_ACC_SPI_LSM6DSV16X
#define USE_ACCGYRO_LSM6DSV16X
// LSM6DSK320X：低量程通道 ±16g / ±2000dps，不启用 ±320g 高G通道
#define USE_ACCGYRO_LSM6DSK320X
#define USE_ACCGYRO_IIM42652
#define USE_ACCGYRO_ICM40608
#define USE_ACCGYRO_ICM42607

#define USE_BARO
#define USE_BARO_BMP280
#define USE_BARO_DPS310
#define USE_BARO_SPA06_003

#define USE_FLASH
#define USE_FLASH_M25P16
#define USE_FLASH_PY25Q128HA
#define USE_MAX7456

// F722 只有 512KB，common_pre.h 不会自动加 GPS / 灯带（需 ≥1024KB），这里显式打开
#define USE_MAG
#define USE_GPS
#define USE_LED_STRIP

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
#define UART2_TX_PIN         PA2
#define UART3_TX_PIN         PB10
#define UART4_TX_PIN         PA0
#define UART5_TX_PIN         PC12
#define UART6_TX_PIN         PC6
#define UART1_RX_PIN         PB7
#define UART2_RX_PIN         PA3
#define UART3_RX_PIN         PB11
#define UART4_RX_PIN         PA1
#define UART5_RX_PIN         PD2
#define UART6_RX_PIN         PC7
#define I2C1_SCL_PIN         PB8
#define I2C1_SDA_PIN         PB9
#define LED0_PIN             PC15
#define LED1_PIN             PC14
#define SPI1_SCK_PIN         PA5
#define SPI2_SCK_PIN         PB13
#define SPI3_SCK_PIN         PC10
#define SPI1_SDI_PIN         PA6
#define SPI2_SDI_PIN         PB14
#define SPI3_SDI_PIN         PC11
#define SPI1_SDO_PIN         PA7
#define SPI2_SDO_PIN         PB15
#define SPI3_SDO_PIN         PB5
#define ADC_VBAT_PIN         PC1
#define ADC_CURR_PIN         PC3
#define PINIO1_PIN           PC2
#define PINIO2_PIN           PC0
// 12V_EN：只插 USB 时保持关闭（避免 9V/12V 灯被 USB 倒灌点亮），VBAT > 6.00V 且 USER1 未激活时才开启
#define PINIO2_VBAT_ENABLE_THRESHOLD 600
#define FLASH_CS_PIN         PA15
#define MAX7456_SPI_CS_PIN   PB12
#define GYRO_1_EXTI_PIN      PC4
#define GYRO_1_CS_PIN        PA4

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

#define ADC3_DMA_OPT        0

#define MAG_I2C_INSTANCE I2CDEV_1
#define BARO_I2C_INSTANCE I2CDEV_1

#define ADC_INSTANCE ADC3
#define DEFAULT_BLACKBOX_DEVICE     BLACKBOX_DEVICE_FLASH
#define DEFAULT_DSHOT_BURST DSHOT_DMAR_ON
#define DEFAULT_CURRENT_METER_SOURCE CURRENT_METER_ADC
#define DEFAULT_VOLTAGE_METER_SOURCE VOLTAGE_METER_ADC
#define DEFAULT_CURRENT_METER_SCALE 115
#define BEEPER_INVERTED
#define SYSTEM_HSE_MHZ 8
#define MAX7456_SPI_INSTANCE SPI2
#define PINIO1_CONFIG 129
#define PINIO2_CONFIG 129
#define PINIO1_BOX 41 // CAM_SWITCH (PC2) → USER2
#define PINIO2_BOX 40
#define FLASH_SPI_INSTANCE SPI3
#define GYRO_1_SPI_INSTANCE SPI1
#define GYRO_1_ALIGN CW270_DEG
