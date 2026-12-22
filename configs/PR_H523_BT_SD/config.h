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

// FC-30-BT V1.5, STM32H523RET6 (LQFP64), HSE 8 MHz
// TF card variant of PR_H523_BT: the TF socket shares SPI3 and the PA15 chip select with
// the NOR flash footprint, so only one of them is fitted and each has its own firmware.

#define FC_TARGET_MCU     STM32H523

#define BOARD_NAME PR_H523_BT_SD
#define MANUFACTURER_ID ABCD

#define USE_ACC
#define USE_ACC_SPI_ICM42688P
#define USE_ACC_SPI_LSM6DSV16X

#define USE_GYRO
#define USE_GYRO_SPI_ICM42688P
#define USE_GYRO_SPI_LSM6DSV16X
#define USE_ACCGYRO_LSM6DSV16X
#define USE_ACCGYRO_LSM6DSK320X

#define USE_ACCGYRO_IIM42652
#define USE_ACCGYRO_ICM40608

#define USE_SDCARD
#define USE_SDCARD_SPI
#define USE_BARO
#define USE_BARO_BMP280
#define USE_BARO_DPS310
#define USE_MAG
#define USE_GPS
#define USE_LED_STRIP

#define BEEPER_PIN PA4
#define MOTOR1_PIN PC8
#define MOTOR2_PIN PC9
#define MOTOR3_PIN PA9
#define MOTOR4_PIN PA10
#define MOTOR5_PIN PB14
#define MOTOR6_PIN PB15
#define MOTOR7_PIN PA8
#define MOTOR8_PIN PB0
#define SERVO1_PIN PA6
#define SERVO2_PIN PB1

// H523 LQFP64: pin 62 is VCAP (PB9 on F405/F722/AT32F435), so this board routes
// I2C1_SDA to PB7 and the LED strip to PB6; there is no USART1. PA7 and PB2 are not connected.
#define LED_STRIP_PIN PB6

#define UART2_TX_PIN PA2
#define UART3_TX_PIN PC10
#define UART4_TX_PIN PA0
#define UART5_TX_PIN PC12
// UART6 is RX only (PC7, ESC telemetry on CN9 pin 4). PC6 is the camera control line (CC_MCU).

#define UART2_RX_PIN PA3
#define UART3_RX_PIN PC11
#define UART4_RX_PIN PA1
#define UART5_RX_PIN PD2
#define UART6_RX_PIN PC7

#define USE_I2C_PULLUP

#define I2C1_SCL_PIN PB8
#define I2C1_SDA_PIN PB7

#define LED0_PIN PC5

#define SPI2_SCK_PIN PB13
#define SPI3_SCK_PIN PB3
#define SPI2_SDI_PIN PC2
#define SPI3_SDI_PIN PB4
#define SPI2_SDO_PIN PC3
#define SPI3_SDO_PIN PB5
#define ESCSERIAL_PIN PC7

#define ADC_VBAT_PIN PC1
#define ADC_CURR_PIN PC0

#define SDCARD_SPI_CS_PIN PA15
#define GYRO_1_EXTI_PIN PB12
#define GYRO_1_CS_PIN PA5

#define PINIO1_PIN PC4
#define PINIO1_BOX 40

#define PINIO2_PIN PC13 //CAM Switch
#define PINIO2_BOX 41

#define DEFAULT_DSHOT_BITBANG DSHOT_BITBANG_ON
#define DSHOT_BITBANGED_TIMER_DEFAULT DSHOT_BITBANGED_TIMER_TIM1

// TIMER_PIN_MAP(index, pin, n-th timer option of that pin in timer_stm32h5xx.c, dmaopt)
// H5 dmaopt: 0-7 = GPDMA1 channel 0-7, 8-15 = GPDMA2 channel 0-7.
// GPDMA1 channels 0-3 are used by the DSHOT bitbang pacer (one per motor GPIO port),
// so nothing else may default to them.
//
// PC8  M1      TIM8_CH3      PC9  M2      TIM8_CH4
// PA9  M3      TIM1_CH2      PA10 M4      TIM1_CH3
// PB14 M5      TIM1_CH2N     PB15 M6      TIM1_CH3N
// PA8  M7      TIM1_CH1      PB0  M8      TIM3_CH3
// PA6  SERVO1  TIM3_CH1      PB1  SERVO2  TIM3_CH4
// PB6  LED     TIM4_CH1
#define TIMER_PIN_MAPPING \
    TIMER_PIN_MAP( 0, PC8,  2, -1) \
    TIMER_PIN_MAP( 1, PC9,  2, -1) \
    TIMER_PIN_MAP( 2, PA9,  1, -1) \
    TIMER_PIN_MAP( 3, PA10, 1, -1) \
    TIMER_PIN_MAP( 4, PB14, 1, -1) \
    TIMER_PIN_MAP( 5, PB15, 1, -1) \
    TIMER_PIN_MAP( 6, PA8,  1, -1) \
    TIMER_PIN_MAP( 7, PB0,  2, -1) \
    TIMER_PIN_MAP( 8, PA6,  1, -1) \
    TIMER_PIN_MAP( 9, PB1,  2, -1) \
    TIMER_PIN_MAP(10, PB6,  1,  4)

// GPDMA2 channel 0 / 1
#define ADC1_DMA_OPT 8
#define ADC2_DMA_OPT 9

#define DEFAULT_BLACKBOX_DEVICE     BLACKBOX_DEVICE_SDCARD
#define DEFAULT_DSHOT_BURST DSHOT_DMAR_OFF
#define DEFAULT_CURRENT_METER_SOURCE CURRENT_METER_ADC
#define DEFAULT_VOLTAGE_METER_SOURCE VOLTAGE_METER_ADC
#define DEFAULT_CURRENT_METER_SCALE 250
#define BEEPER_INVERTED
#define SYSTEM_HSE_MHZ 8
#define OSD_CANVAS_SIZE_DEBUG

#define MAG_I2C_INSTANCE (I2CDEV_1)
#define BARO_I2C_INSTANCE (I2CDEV_1)
#define GYRO_1_SPI_INSTANCE SPI2
#define SDCARD_SPI_INSTANCE SPI3
#define GYRO_1_ALIGN CW0_DEG

#define MSP_DISPLAYPORT_UART    SERIAL_PORT_UART4

#define SERIALRX_UART SERIAL_PORT_USART2
#define SERIALRX_PROVIDER SERIALRX_CRSF

#define GPS_UART SERIAL_PORT_UART5
