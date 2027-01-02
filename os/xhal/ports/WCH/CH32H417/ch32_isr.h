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
 * @file    CH32H417/ch32_isr.h
 * @brief   CH32H417 ISR handler header.
 * @note    The numbers below 32 are private to each core. The enable and
 *          the priority of the others are shared: an interrupt is served by
 *          the core whose driver has enabled it, a peripheral must be used
 *          by one core only.
 *
 * @addtogroup CH32H417_ISR
 * @{
 */

#ifndef CH32_ISR_H
#define CH32_ISR_H

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/**
 * @name    ISR names and numbers
 * @{
 */
#define CH32_IPC_CH0_HANDLER            Vector40
#define CH32_IPC_CH0_NUMBER             16U
#define CH32_IPC_CH1_HANDLER            Vector44
#define CH32_IPC_CH1_NUMBER             17U
#define CH32_IPC_CH2_HANDLER            Vector48
#define CH32_IPC_CH2_NUMBER             18U
#define CH32_IPC_CH3_HANDLER            Vector4C
#define CH32_IPC_CH3_NUMBER             19U
#define CH32_HSEM_HANDLER               Vector70
#define CH32_HSEM_NUMBER                28U
#define CH32_WWDG_HANDLER               Vector80
#define CH32_WWDG_NUMBER                32U
#define CH32_EXTI8_15_HANDLER           Vector84
#define CH32_EXTI8_15_NUMBER            33U
#define CH32_FLASH_HANDLER              Vector88
#define CH32_FLASH_NUMBER               34U
#define CH32_RCC_HANDLER                Vector8C
#define CH32_RCC_NUMBER                 35U
#define CH32_EXTI0_7_HANDLER            Vector90
#define CH32_EXTI0_7_NUMBER             36U
#define CH32_SPI1_HANDLER               Vector94
#define CH32_SPI1_NUMBER                37U
#define CH32_DMA1_CH2_HANDLER           Vector98
#define CH32_DMA1_CH2_NUMBER            38U
#define CH32_DMA1_CH3_HANDLER           Vector9C
#define CH32_DMA1_CH3_NUMBER            39U
#define CH32_DMA1_CH4_HANDLER           VectorA0
#define CH32_DMA1_CH4_NUMBER            40U
#define CH32_DMA1_CH5_HANDLER           VectorA4
#define CH32_DMA1_CH5_NUMBER            41U
#define CH32_DMA1_CH6_HANDLER           VectorA8
#define CH32_DMA1_CH6_NUMBER            42U
#define CH32_DMA1_CH7_HANDLER           VectorAC
#define CH32_DMA1_CH7_NUMBER            43U
#define CH32_DMA1_CH8_HANDLER           VectorB0
#define CH32_DMA1_CH8_NUMBER            44U
#define CH32_USART2_HANDLER             VectorB4
#define CH32_USART2_NUMBER              45U
#define CH32_I2C1_EVENT_HANDLER         VectorB8
#define CH32_I2C1_EVENT_NUMBER          46U
#define CH32_I2C1_ERROR_HANDLER         VectorBC
#define CH32_I2C1_ERROR_NUMBER          47U
#define CH32_USART1_HANDLER             VectorC0
#define CH32_USART1_NUMBER              48U
#define CH32_SPI2_HANDLER               VectorC4
#define CH32_SPI2_NUMBER                49U
#define CH32_SPI3_HANDLER               VectorC8
#define CH32_SPI3_NUMBER                50U
#define CH32_SPI4_HANDLER               VectorCC
#define CH32_SPI4_NUMBER                51U
#define CH32_I2C2_EVENT_HANDLER         VectorD0
#define CH32_I2C2_EVENT_NUMBER          52U
#define CH32_I2C2_ERROR_HANDLER         VectorD4
#define CH32_I2C2_ERROR_NUMBER          53U
#define CH32_USBPD_HANDLER              VectorD8
#define CH32_USBPD_NUMBER               54U
#define CH32_USBPD_WKUP_HANDLER         VectorDC
#define CH32_USBPD_WKUP_NUMBER          55U
#define CH32_USBHS_HANDLER              VectorE0
#define CH32_USBHS_NUMBER               56U
#define CH32_DMA1_CH1_HANDLER           VectorE4
#define CH32_DMA1_CH1_NUMBER            57U
#define CH32_CAN1_SCE_HANDLER           VectorE8
#define CH32_CAN1_SCE_NUMBER            58U
#define CH32_CAN1_TX_HANDLER            VectorEC
#define CH32_CAN1_TX_NUMBER             59U
#define CH32_CAN1_RX0_HANDLER           VectorF0
#define CH32_CAN1_RX0_NUMBER            60U
#define CH32_CAN1_RX1_HANDLER           VectorF4
#define CH32_CAN1_RX1_NUMBER            61U
#define CH32_USBSS_HANDLER              VectorF8
#define CH32_USBSS_NUMBER               62U
#define CH32_USBSS_LINK_HANDLER         VectorFC
#define CH32_USBSS_LINK_NUMBER          63U
#define CH32_USBHS_WKUP_HANDLER         Vector100
#define CH32_USBHS_WKUP_NUMBER          64U
#define CH32_USBSS_WKUP_HANDLER         Vector104
#define CH32_USBSS_WKUP_NUMBER          65U
#define CH32_RTC_ALARM_HANDLER          Vector108
#define CH32_RTC_ALARM_NUMBER           66U
#define CH32_USBFS_HANDLER              Vector10C
#define CH32_USBFS_NUMBER               67U
#define CH32_USBFS_WKUP_HANDLER         Vector110
#define CH32_USBFS_WKUP_NUMBER          68U
#define CH32_ADC1_2_HANDLER             Vector114
#define CH32_ADC1_2_NUMBER              69U
#define CH32_TIM1_BRK_HANDLER           Vector118
#define CH32_TIM1_BRK_NUMBER            70U
#define CH32_TIM1_UP_HANDLER            Vector11C
#define CH32_TIM1_UP_NUMBER             71U
#define CH32_TIM1_TRGCO_HANDLER         Vector120
#define CH32_TIM1_TRGCO_NUMBER          72U
#define CH32_TIM1_CC_HANDLER            Vector124
#define CH32_TIM1_CC_NUMBER             73U
#define CH32_TIM2_HANDLER               Vector128
#define CH32_TIM2_NUMBER                74U
#define CH32_TIM3_HANDLER               Vector12C
#define CH32_TIM3_NUMBER                75U
#define CH32_TIM4_HANDLER               Vector130
#define CH32_TIM4_NUMBER                76U
#define CH32_TIM5_HANDLER               Vector134
#define CH32_TIM5_NUMBER                77U
#define CH32_I2C3_EVENT_HANDLER         Vector138
#define CH32_I2C3_EVENT_NUMBER          78U
#define CH32_I2C3_ERROR_HANDLER         Vector13C
#define CH32_I2C3_ERROR_NUMBER          79U
#define CH32_I2C4_EVENT_HANDLER         Vector140
#define CH32_I2C4_EVENT_NUMBER          80U
#define CH32_I2C4_ERROR_HANDLER         Vector144
#define CH32_I2C4_ERROR_NUMBER          81U
#define CH32_QSPI1_HANDLER              Vector148
#define CH32_QSPI1_NUMBER               82U
#define CH32_SERDES_HANDLER             Vector14C
#define CH32_SERDES_NUMBER              83U
#define CH32_USART3_HANDLER             Vector150
#define CH32_USART3_NUMBER              84U
#define CH32_USART4_HANDLER             Vector154
#define CH32_USART4_NUMBER              85U
#define CH32_TIM8_BRK_HANDLER           Vector158
#define CH32_TIM8_BRK_NUMBER            86U
#define CH32_TIM8_UP_HANDLER            Vector15C
#define CH32_TIM8_UP_NUMBER             87U
#define CH32_TIM8_TRGCO_HANDLER         Vector160
#define CH32_TIM8_TRGCO_NUMBER          88U
#define CH32_TIM8_CC_HANDLER            Vector164
#define CH32_TIM8_CC_NUMBER             89U
#define CH32_TIM9_HANDLER               Vector168
#define CH32_TIM9_NUMBER                90U
#define CH32_TIM10_HANDLER              Vector16C
#define CH32_TIM10_NUMBER               91U
#define CH32_TIM11_HANDLER              Vector170
#define CH32_TIM11_NUMBER               92U
#define CH32_TIM12_HANDLER              Vector174
#define CH32_TIM12_NUMBER               93U
#define CH32_FMC_HANDLER                Vector178
#define CH32_FMC_NUMBER                 94U
#define CH32_SDMMC_HANDLER              Vector17C
#define CH32_SDMMC_NUMBER               95U
#define CH32_LPTIM1_HANDLER             Vector180
#define CH32_LPTIM1_NUMBER              96U
#define CH32_LPTIM2_HANDLER             Vector184
#define CH32_LPTIM2_NUMBER              97U
#define CH32_USART5_HANDLER             Vector188
#define CH32_USART5_NUMBER              98U
#define CH32_USART6_HANDLER             Vector18C
#define CH32_USART6_NUMBER              99U
#define CH32_TIM6_HANDLER               Vector190
#define CH32_TIM6_NUMBER                100U
#define CH32_TIM7_HANDLER               Vector194
#define CH32_TIM7_NUMBER                101U
#define CH32_DMA2_CH1_HANDLER           Vector198
#define CH32_DMA2_CH1_NUMBER            102U
#define CH32_DMA2_CH2_HANDLER           Vector19C
#define CH32_DMA2_CH2_NUMBER            103U
#define CH32_DMA2_CH3_HANDLER           Vector1A0
#define CH32_DMA2_CH3_NUMBER            104U
#define CH32_DMA2_CH4_HANDLER           Vector1A4
#define CH32_DMA2_CH4_NUMBER            105U
#define CH32_DMA2_CH5_HANDLER           Vector1A8
#define CH32_DMA2_CH5_NUMBER            106U
#define CH32_DMA2_CH6_HANDLER           Vector1AC
#define CH32_DMA2_CH6_NUMBER            107U
#define CH32_DMA2_CH7_HANDLER           Vector1B0
#define CH32_DMA2_CH7_NUMBER            108U
#define CH32_DMA2_CH8_HANDLER           Vector1B4
#define CH32_DMA2_CH8_NUMBER            109U
#define CH32_ETH_HANDLER                Vector1B8
#define CH32_ETH_NUMBER                 110U
#define CH32_ETH_WKUP_HANDLER           Vector1BC
#define CH32_ETH_WKUP_NUMBER            111U
#define CH32_CAN2_SCE_HANDLER           Vector1C0
#define CH32_CAN2_SCE_NUMBER            112U
#define CH32_CAN2_TX_HANDLER            Vector1C4
#define CH32_CAN2_TX_NUMBER             113U
#define CH32_CAN2_RX0_HANDLER           Vector1C8
#define CH32_CAN2_RX0_NUMBER            114U
#define CH32_CAN2_RX1_HANDLER           Vector1CC
#define CH32_CAN2_RX1_NUMBER            115U
#define CH32_USART7_HANDLER             Vector1D0
#define CH32_USART7_NUMBER              116U
#define CH32_USART8_HANDLER             Vector1D4
#define CH32_USART8_NUMBER              117U
#define CH32_I3C_EVENT_HANDLER          Vector1D8
#define CH32_I3C_EVENT_NUMBER           118U
#define CH32_I3C_ERROR_HANDLER          Vector1DC
#define CH32_I3C_ERROR_NUMBER           119U
#define CH32_DVP_HANDLER                Vector1E0
#define CH32_DVP_NUMBER                 120U
#define CH32_ECDC_HANDLER               Vector1E4
#define CH32_ECDC_NUMBER                121U
#define CH32_PIOC_HANDLER               Vector1E8
#define CH32_PIOC_NUMBER                122U
#define CH32_SAI_HANDLER                Vector1EC
#define CH32_SAI_NUMBER                 123U
#define CH32_LTDC_HANDLER               Vector1F0
#define CH32_LTDC_NUMBER                124U
#define CH32_GPHA_HANDLER               Vector1F4
#define CH32_GPHA_NUMBER                125U
#define CH32_DFSDM0_HANDLER             Vector1FC
#define CH32_DFSDM0_NUMBER              127U
#define CH32_DFSDM1_HANDLER             Vector200
#define CH32_DFSDM1_NUMBER              128U
#define CH32_SWPMI_HANDLER              Vector20C
#define CH32_SWPMI_NUMBER               131U
#define CH32_QSPI2_HANDLER              Vector218
#define CH32_QSPI2_NUMBER               134U
#define CH32_SWPMI_WKUP_HANDLER         Vector21C
#define CH32_SWPMI_WKUP_NUMBER          135U
#define CH32_CAN3_SCE_HANDLER           Vector220
#define CH32_CAN3_SCE_NUMBER            136U
#define CH32_CAN3_TX_HANDLER            Vector224
#define CH32_CAN3_TX_NUMBER             137U
#define CH32_CAN3_RX0_HANDLER           Vector228
#define CH32_CAN3_RX0_NUMBER            138U
#define CH32_CAN3_RX1_HANDLER           Vector22C
#define CH32_CAN3_RX1_NUMBER            139U
#define CH32_LPTIM2_WKUP_HANDLER        Vector230
#define CH32_LPTIM2_WKUP_NUMBER         140U
#define CH32_LPTIM1_WKUP_HANDLER        Vector234
#define CH32_LPTIM1_WKUP_NUMBER         141U
#define CH32_I3C_WKUP_HANDLER           Vector238
#define CH32_I3C_WKUP_NUMBER            142U
#define CH32_RTC_HANDLER                Vector23C
#define CH32_RTC_NUMBER                 143U
#define CH32_HSADC_HANDLER              Vector240
#define CH32_HSADC_NUMBER               144U
#define CH32_UHSIF_HANDLER              Vector244
#define CH32_UHSIF_NUMBER               145U
#define CH32_RNG_HANDLER                Vector248
#define CH32_RNG_NUMBER                 146U
#define CH32_SDIO_HANDLER               Vector24C
#define CH32_SDIO_NUMBER                147U
#define CH32_USART_WKUP_HANDLER         Vector250
#define CH32_USART_WKUP_NUMBER          148U
/** @} */

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#ifdef __cplusplus
extern "C" {
#endif
  void irqInit(void);
  void irqDeinit(void);
#ifdef __cplusplus
}
#endif

#endif /* CH32_ISR_H */

/** @} */
