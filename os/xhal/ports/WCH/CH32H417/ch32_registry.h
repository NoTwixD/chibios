/*
    ChibiOS - Copyright (C) 2006-2026 Giovanni Di Sirio.

    Licensed under the Apache License, Version 2.0 (the "License");
    you may not use this file except in compliance with the License.
    You may obtain a copy of the License at

        http://www.apache.org/licenses/LICENSE-2.0

    Unless required by applicable law or agreed to in writing, software
    distributed under the License is distributed on an "AS IS" BASIS,
    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
    See the License for the specific language governing permissions and
    limitations under the License.
*/

/**
 * @file    CH32H417/ch32_registry.h
 * @brief   CH32H417 capabilities registry.
 *
 * @addtogroup HAL
 * @{
 */

#ifndef CH32_REGISTRY_H
#define CH32_REGISTRY_H

/*===========================================================================*/
/* Platform capabilities.                                                    */
/*===========================================================================*/

/**
 * @name    CH32H417 capabilities
 * @{
 */
/* Cores attributes, the V3F and the V5F share the peripherals.*/
#define CH32_HAS_DUAL_CORE              TRUE

/* Flash attributes, the part given to the V3F image comes first. It is
   programmed in 256 bytes pages or by half words, and erased in 8kB sectors
   in the devices with two banks. An erased word is not all ones (reference
   manual sections 46.5.3, 46.5.4 and 46.5.6). The driver is for the V3F, its
   use from the V5F is a TODO.*/
#define CH32_FLASH_MEMORY_BASE          0x08000000U
#define CH32_FLASH_SIZE                 (960U * 1024U)
#define CH32_FLASH_SECTOR_SIZE          8192U
#if RISCV_QINGKE_STK_INDEX == 1
#define CH32_HAS_EFL                    FALSE
#else
#define CH32_HAS_EFL                    TRUE
#endif
#define CH32_FLASH_PAGE_SIZE            256U
#define CH32_FLASH_ERASED_WORD          0xE339E339U
#define CH32_FLASH_PROGRAM_SIZE         2U
#define CH32_FLASH_HAS_PAGE_BUFFER      FALSE
#define CH32_HSI_ALWAYS_ON              FALSE

/* Names used by the embedded flash driver.*/
#define FLASH_STATR_WR_BSY              FLASH_STATR_WRBSY
#define FLASH_CTLR_BER32                FLASH_CTLR_BER
#define FLASH_CTLR_MER                  0U      /* No such operation.*/

/* GPIO attributes. Each pad has an alternate function selector in the AFIO
   block and an output speed in a register of its port. The EXTI lines have
   two vectors, of eight lines each.*/
#define CH32_HAS_GPIOA                  TRUE
#define CH32_HAS_GPIOB                  TRUE
#define CH32_HAS_GPIOC                  TRUE
#define CH32_HAS_GPIOD                  TRUE
#define CH32_HAS_GPIOE                  TRUE
#define CH32_HAS_GPIOF                  TRUE
#define CH32_GPIO_HAS_AFR               TRUE
#define CH32_GPIO_AFR_OFFSET            offsetof(AFIO_TypeDef, AFR)
#define CH32_GPIO_HAS_SPEED             TRUE
#define CH32_EXTI_LINES_PER_CR          8U

/* USART attributes.*/
#define CH32_HAS_USART1                 TRUE
#define CH32_USART1_CLOCK               CH32_HCLK
#define CH32_HAS_USART2                 TRUE
#define CH32_USART2_CLOCK               CH32_HCLK
#define CH32_HAS_USART3                 TRUE
#define CH32_USART3_CLOCK               CH32_HCLK
#define CH32_HAS_USART4                 TRUE
#define CH32_USART4_CLOCK               CH32_HCLK
#define CH32_HAS_USART5                 TRUE
#define CH32_USART5_CLOCK               CH32_HCLK
#define CH32_HAS_USART6                 TRUE
#define CH32_USART6_CLOCK               CH32_HCLK
#define CH32_HAS_USART7                 TRUE
#define CH32_USART7_CLOCK               CH32_HCLK
#define CH32_HAS_USART8                 TRUE
#define CH32_USART8_CLOCK               CH32_HCLK
#define CH32_HAS_USART9                 FALSE
#define CH32_HAS_USART10                FALSE

/* DMA attributes. Any peripheral request can trigger any channel.*/
#define CH32_DMA_HAS_EXTEM              FALSE
#define CH32_DMA_HAS_MUX                TRUE
#define CH32_DMA1_NUM_CHANNELS          8
#define CH32_DMA2_NUM_CHANNELS          8

/* TIM attributes. TIM9 to TIM12 have counters of 32 bits.*/
#define CH32_TIM_MAX_CHANNELS           4
#define CH32_HAS_TIM1                   TRUE
#define CH32_TIM1_CLOCK                 CH32_TIMCLK2
#define CH32_TIM1_IS_32BITS             FALSE
#define CH32_TIM1_CHANNELS              4
#define CH32_TIM1_HAS_BDTR              TRUE
#define CH32_HAS_TIM2                   TRUE
#define CH32_TIM2_CLOCK                 CH32_TIMCLK1
#define CH32_TIM2_IS_32BITS             FALSE
#define CH32_TIM2_CHANNELS              4
#define CH32_TIM2_HAS_BDTR              FALSE
#define CH32_HAS_TIM3                   TRUE
#define CH32_TIM3_CLOCK                 CH32_TIMCLK1
#define CH32_TIM3_IS_32BITS             FALSE
#define CH32_TIM3_CHANNELS              4
#define CH32_TIM3_HAS_BDTR              FALSE
#define CH32_HAS_TIM4                   TRUE
#define CH32_TIM4_CLOCK                 CH32_TIMCLK1
#define CH32_TIM4_IS_32BITS             FALSE
#define CH32_TIM4_CHANNELS              4
#define CH32_TIM4_HAS_BDTR              FALSE
#define CH32_HAS_TIM5                   TRUE
#define CH32_TIM5_CLOCK                 CH32_TIMCLK1
#define CH32_TIM5_IS_32BITS             FALSE
#define CH32_TIM5_CHANNELS              4
#define CH32_TIM5_HAS_BDTR              FALSE
#define CH32_HAS_TIM6                   TRUE
#define CH32_TIM6_CLOCK                 CH32_TIMCLK1
#define CH32_TIM6_IS_32BITS             FALSE
#define CH32_TIM6_CHANNELS              0
#define CH32_TIM6_HAS_BDTR              FALSE
#define CH32_HAS_TIM7                   TRUE
#define CH32_TIM7_CLOCK                 CH32_TIMCLK1
#define CH32_TIM7_IS_32BITS             FALSE
#define CH32_TIM7_CHANNELS              0
#define CH32_TIM7_HAS_BDTR              FALSE
#define CH32_HAS_TIM8                   TRUE
#define CH32_TIM8_CLOCK                 CH32_TIMCLK2
#define CH32_TIM8_IS_32BITS             FALSE
#define CH32_TIM8_CHANNELS              4
#define CH32_TIM8_HAS_BDTR              TRUE
#define CH32_HAS_TIM9                   TRUE
#define CH32_TIM9_CLOCK                 CH32_TIMCLK2
#define CH32_TIM9_IS_32BITS             TRUE
#define CH32_TIM9_CHANNELS              4
#define CH32_TIM9_HAS_BDTR              FALSE
#define CH32_HAS_TIM10                  TRUE
#define CH32_TIM10_CLOCK                CH32_TIMCLK2
#define CH32_TIM10_IS_32BITS            TRUE
#define CH32_TIM10_CHANNELS             4
#define CH32_TIM10_HAS_BDTR             FALSE
#define CH32_HAS_TIM11                  TRUE
#define CH32_TIM11_CLOCK                CH32_TIMCLK2
#define CH32_TIM11_IS_32BITS            TRUE
#define CH32_TIM11_CHANNELS             4
#define CH32_TIM11_HAS_BDTR             FALSE
#define CH32_HAS_TIM12                  TRUE
#define CH32_TIM12_CLOCK                CH32_TIMCLK2
#define CH32_TIM12_IS_32BITS            TRUE
#define CH32_TIM12_CHANNELS             4
#define CH32_TIM12_HAS_BDTR             FALSE

/* SPI attributes. The DMA streams given here and below are defaults, any
   stream can be used and xmcuconf.h can define another one. SPI2 and SPI3 are
   also I2S units, a slave cannot synchronize to WS.*/
#define CH32_I2S_HAS_WS_SYNC            FALSE
#define CH32_HAS_SPI1                   TRUE
#define CH32_SPI1_SUPPORTS_I2S          FALSE
#define CH32_SPI1_CLOCK                 CH32_HCLK
#if !defined(CH32_SPI1_RX_DMA_STREAM) || defined(__DOXYGEN__)
#define CH32_SPI1_RX_DMA_STREAM         CH32_DMA_STREAM_ID_REQ(1, 1, 64)
#endif
#if !defined(CH32_SPI1_TX_DMA_STREAM) || defined(__DOXYGEN__)
#define CH32_SPI1_TX_DMA_STREAM         CH32_DMA_STREAM_ID_REQ(1, 2, 63)
#endif
#define CH32_HAS_SPI2                   TRUE
#define CH32_SPI2_SUPPORTS_I2S          TRUE
#define CH32_SPI2_I2S_CLOCK             CH32_I2SCLK
#define CH32_SPI2_CLOCK                 CH32_HCLK
#if !defined(CH32_SPI2_RX_DMA_STREAM) || defined(__DOXYGEN__)
#define CH32_SPI2_RX_DMA_STREAM         CH32_DMA_STREAM_ID_REQ(1, 3, 66)
#endif
#if !defined(CH32_SPI2_TX_DMA_STREAM) || defined(__DOXYGEN__)
#define CH32_SPI2_TX_DMA_STREAM         CH32_DMA_STREAM_ID_REQ(1, 4, 65)
#endif
#define CH32_HAS_SPI3                   TRUE
#define CH32_SPI3_SUPPORTS_I2S          TRUE
#define CH32_SPI3_I2S_CLOCK             CH32_I2SCLK
#define CH32_SPI3_CLOCK                 CH32_HCLK
#if !defined(CH32_SPI3_RX_DMA_STREAM) || defined(__DOXYGEN__)
#define CH32_SPI3_RX_DMA_STREAM         CH32_DMA_STREAM_ID_REQ(2, 1, 68)
#endif
#if !defined(CH32_SPI3_TX_DMA_STREAM) || defined(__DOXYGEN__)
#define CH32_SPI3_TX_DMA_STREAM         CH32_DMA_STREAM_ID_REQ(2, 2, 67)
#endif
#define CH32_HAS_SPI4                   TRUE
#define CH32_SPI4_SUPPORTS_I2S          FALSE
#define CH32_SPI4_CLOCK                 CH32_HCLK
#if !defined(CH32_SPI4_RX_DMA_STREAM) || defined(__DOXYGEN__)
#define CH32_SPI4_RX_DMA_STREAM         CH32_DMA_STREAM_ID_REQ(2, 3, 70)
#endif
#if !defined(CH32_SPI4_TX_DMA_STREAM) || defined(__DOXYGEN__)
#define CH32_SPI4_TX_DMA_STREAM         CH32_DMA_STREAM_ID_REQ(2, 4, 69)
#endif

/* ADC attributes. The sampling times are from 1.5 to 239.5 cycles. The settling
   of the triggers is the safe choice, the need for it has not been measured.*/
#define CH32_ADC_BUS_CLOCK              CH32_PCLK2
#define CH32_ADC_SAMPLING_TYPE          1
#define CH32_ADC_HAS_AUX                TRUE
#define CH32_ADC_HAS_CALIBRATION        TRUE
#define CH32_ADC_HAS_TSVREFE            TRUE
#define CH32_ADC_HAS_CTLR3              FALSE
#define CH32_ADC_TRIGGER_SETTLING       TRUE
#define CH32_HAS_ADC1                   TRUE
#if !defined(CH32_ADC1_DMA_STREAM) || defined(__DOXYGEN__)
#define CH32_ADC1_DMA_STREAM            CH32_DMA_STREAM_ID_REQ(1, 5, 120)
#endif
#define CH32_HAS_ADC2                   TRUE
#if !defined(CH32_ADC2_DMA_STREAM) || defined(__DOXYGEN__)
#define CH32_ADC2_DMA_STREAM            CH32_DMA_STREAM_ID_REQ(1, 6, 121)
#endif

/* DAC attributes.*/
#define CH32_HAS_DAC1_CH1               TRUE
#if !defined(CH32_DAC1_CH1_DMA_STREAM) || defined(__DOXYGEN__)
#define CH32_DAC1_CH1_DMA_STREAM        CH32_DMA_STREAM_ID_REQ(2, 5, 103)
#endif
#define CH32_HAS_DAC1_CH2               TRUE
#if !defined(CH32_DAC1_CH2_DMA_STREAM) || defined(__DOXYGEN__)
#define CH32_DAC1_CH2_DMA_STREAM        CH32_DMA_STREAM_ID_REQ(2, 6, 104)
#endif

/* CAN attributes. The three units share the filter banks, their first ones are
   0, 14 and 28. Measured, not as in the manual: a control bit above CAN3SB is
   of CAN3 and takes the filter of the bank before it, those up to CAN3SB are
   of CAN1 and CAN2 and take the bank of the same number. So CAN3 starts from
   the bank CAN3SB and cannot use the bank 41. The units have 13 banks each.*/
#define CH32_HAS_CAN1                   TRUE
#define CH32_HAS_CAN2                   TRUE
#define CH32_HAS_CAN3                   TRUE
#define CH32_CAN_MAX_TS2                8
#define CH32_CAN_MAX_SJW                4
#define CH32_CAN_MAX_FILTERS            13
#define CH32_CAN_FILTERS_STRIDE         14
#define CH32_CAN_FILTERS_SPLIT          ((28U << CAN_FCTLR_CAN3SB_Pos) |    \
                                         (14U << CAN_FCTLR_CAN2SB_Pos))

/* ECDC attributes. Its bus master reaches the shared SRAM only.*/
#define CH32_HAS_ECDC1                  TRUE
#define CH32_ECDC1_RAM_BASE             0x20100000U
#define CH32_ECDC1_RAM_SIZE             (512U * 1024U)

/* RTC attributes.*/
#define CH32_HAS_RTC                    TRUE
#define CH32_RTC_BUS_CLOCK              CH32_HCLK
#define CH32_RTC_ALARM_EXTI             17

/* SDIO attributes. Part of the pins are powered by VIO18, whose voltage after
   the reset depends on the board and is set in PWR, the cards need 3.3V. All
   the DMA streams are used by defaults of other drivers, this one is shared with
   the second DAC channel.*/
#define CH32_HAS_SDIO                   TRUE
#define CH32_SDIO_CLOCK                 CH32_HCLK
#if !defined(CH32_SDIO_DMA_STREAM) || defined(__DOXYGEN__)
#define CH32_SDIO_DMA_STREAM            CH32_DMA_STREAM_ID_REQ(2, 6, 111)
#endif
#if RISCV_QINGKE_STK_INDEX == 1
#define CH32_SDIO_BUFFERS_ATTR          __attribute__((section(".shared")))
#endif

/* I2C attributes. The default DMA streams of I2C3 and I2C4 are the ones of I2C1
   and I2C2, they have to be changed in order to use the units together.*/
#define CH32_I2C_HAS_RTR                TRUE
#define CH32_I2C_HAS_SMBUS              TRUE
#define CH32_HAS_I2C1                   TRUE
#define CH32_I2C1_BASE                  I2C1_BASE
#define CH32_I2C1_CLOCK                 CH32_PCLK1
#if !defined(CH32_I2C1_RX_DMA_STREAM) || defined(__DOXYGEN__)
#define CH32_I2C1_RX_DMA_STREAM         CH32_DMA_STREAM_ID_REQ(1, 7, 74)
#endif
#if !defined(CH32_I2C1_TX_DMA_STREAM) || defined(__DOXYGEN__)
#define CH32_I2C1_TX_DMA_STREAM         CH32_DMA_STREAM_ID_REQ(1, 8, 73)
#endif
#define CH32_HAS_I2C2                   TRUE
#define CH32_I2C2_BASE                  I2C2_BASE
#define CH32_I2C2_CLOCK                 CH32_PCLK1
#if !defined(CH32_I2C2_RX_DMA_STREAM) || defined(__DOXYGEN__)
#define CH32_I2C2_RX_DMA_STREAM         CH32_DMA_STREAM_ID_REQ(2, 7, 76)
#endif
#if !defined(CH32_I2C2_TX_DMA_STREAM) || defined(__DOXYGEN__)
#define CH32_I2C2_TX_DMA_STREAM         CH32_DMA_STREAM_ID_REQ(2, 8, 75)
#endif
#define CH32_HAS_I2C3                   TRUE
#define CH32_I2C3_BASE                  I2C3_BASE
#define CH32_I2C3_CLOCK                 CH32_PCLK1
#if !defined(CH32_I2C3_RX_DMA_STREAM) || defined(__DOXYGEN__)
#define CH32_I2C3_RX_DMA_STREAM         CH32_DMA_STREAM_ID_REQ(1, 7, 78)
#endif
#if !defined(CH32_I2C3_TX_DMA_STREAM) || defined(__DOXYGEN__)
#define CH32_I2C3_TX_DMA_STREAM         CH32_DMA_STREAM_ID_REQ(1, 8, 77)
#endif
#define CH32_HAS_I2C4                   TRUE
#define CH32_I2C4_BASE                  I2C4_BASE
#define CH32_I2C4_CLOCK                 CH32_PCLK2
#if !defined(CH32_I2C4_RX_DMA_STREAM) || defined(__DOXYGEN__)
#define CH32_I2C4_RX_DMA_STREAM         CH32_DMA_STREAM_ID_REQ(2, 7, 80)
#endif
#if !defined(CH32_I2C4_TX_DMA_STREAM) || defined(__DOXYGEN__)
#define CH32_I2C4_TX_DMA_STREAM         CH32_DMA_STREAM_ID_REQ(2, 8, 79)
#endif

/* IWDG attributes.*/
#define CH32_HAS_IWDG                   TRUE
#define CH32_IWDG_CLOCK                 CH32_LSICLK

/* QSPI attributes. All the DMA streams are used by defaults of other drivers,
   these are shared with ADC2 and the first DAC channel.*/
#define CH32_QSPI_SCK_MAX               75000000U
#define CH32_HAS_QSPI1                  TRUE
#define CH32_QSPI1_CLOCK                CH32_HCLK
#define CH32_QSPI1_MAPPED_BASE          0x90000000U
#if !defined(CH32_QSPI1_DMA_STREAM) || defined(__DOXYGEN__)
#define CH32_QSPI1_DMA_STREAM           CH32_DMA_STREAM_ID_REQ(1, 6, 71)
#endif
#define CH32_HAS_QSPI2                  TRUE
#define CH32_QSPI2_CLOCK                CH32_HCLK
#define CH32_QSPI2_MAPPED_BASE          0x70000000U
#if !defined(CH32_QSPI2_DMA_STREAM) || defined(__DOXYGEN__)
#define CH32_QSPI2_DMA_STREAM           CH32_DMA_STREAM_ID_REQ(2, 5, 72)
#endif

/* RNG attributes.*/
#define CH32_HAS_RNG1                   TRUE

/* USB attributes. The full speed controller, device mode, on PA11 (D-) and
   PA12 (D+).*/
#define CH32_HAS_USBFS                  TRUE
#define USBFS_BASE                      0x40023400U
#define WCH_USBFS_CH5                   FALSE
#define WCH_USBFS_OTG                   TRUE

/* The high speed controller, device mode, on PB8 (D+) and PB9 (D-): these are
   also the debug wires, no debug probe can be connected while it is in use.
   The variables of the V5F are in its private memory, so its buffers go to the
   shared SRAM, where the ones of the V3F already are.*/
#define CH32_HAS_USBHS                  TRUE
#define CH32_USBHS_BASE                 0x40030000U
#define CH32_HAS_USBHS2                 FALSE
#if RISCV_QINGKE_STK_INDEX == 1
#define WCH_USBHS_BUFFERS_ATTR          __attribute__((section(".shared")))
#endif
#define WCH_USBHS_BARRIER()             __asm__ volatile ("fence" : : : "memory")

/* ETH attributes.*/
#define CH32_HAS_ETH                    TRUE
#define CH32_ETH_FACTORY_MAC_ADDRESS    0x1FFFF7E8U
/** @} */

#endif /* CH32_REGISTRY_H */

/** @} */
