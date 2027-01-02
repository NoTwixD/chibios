[#ftl]
[#--
    ChibiOS - Copyright (C) 2006-2026 Giovanni Di Sirio.

    This file is part of ChibiOS.

    ChibiOS is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation version 3 of the License.

    ChibiOS is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.
  --]
[@pp.dropOutputFile /]
[#import "/@lib/libutils.ftl" as utils /]
[#import "/@lib/liblicense.ftl" as license /]
[@pp.changeOutputFile name="xmcuconf.h" /]
/*
[@license.EmitLicenseAsText /]
*/

/*
 * CH32H417 drivers configuration.
 * The following settings override the default settings present in
 * the various device driver implementation headers.
 * Note that the settings for each driver only have effect if the whole
 * driver is enabled in xhalconf.h.
 *
 * IRQ priorities:
 * 15...0       Lowest...Highest.
 */

#ifndef XMCUCONF_H
#define XMCUCONF_H

#define __CH32H417_XMCUCONF__

/*
 * HAL driver system settings.
 */
#define CH32_NO_INIT                        ${doc.CH32_NO_INIT!"FALSE"}
#define CH32_HSE_ENABLED                    ${doc.CH32_HSE_ENABLED!"TRUE"}
#define CH32_LSI_ENABLED                    ${doc.CH32_LSI_ENABLED!"TRUE"}
#define CH32_LSE_ENABLED                    ${doc.CH32_LSE_ENABLED!"FALSE"}
#define CH32_SW                             ${doc.CH32_SW!"CH32_SW_PLL"}
#define CH32_PLLSRC                         ${doc.CH32_PLLSRC!"CH32_PLLSRC_HSE"}
#define CH32_PLLDIV_VALUE                   ${doc.CH32_PLLDIV_VALUE!"1"}
#define CH32_PLLMULX2_VALUE                 ${doc.CH32_PLLMULX2_VALUE!"32"}
#define CH32_HPRE                           ${doc.CH32_HPRE!"CH32_HPRE_DIV1"}
#define CH32_FPRE                           ${doc.CH32_FPRE!"CH32_FPRE_DIV4"}
#define CH32_RTCSEL                         ${doc.CH32_RTCSEL!"CH32_RTCSEL_NOCLOCK"}
#define CH32_CFG_OSCILLATORS_STARTUP_TIME   ${doc.CH32_CFG_OSCILLATORS_STARTUP_TIME!"20000U"}
#define CH32_CFG_LSE_STARTUP_TIME           ${doc.CH32_CFG_LSE_STARTUP_TIME!"5000000U"}

/*
 * IRQ system settings.
 */
#define CH32_IRQ_EXTI0_7_PRIORITY           ${doc.CH32_IRQ_EXTI0_7_PRIORITY!"14"}
#define CH32_IRQ_EXTI8_15_PRIORITY          ${doc.CH32_IRQ_EXTI8_15_PRIORITY!"14"}
#define CH32_IRQ_TIM1_UP_PRIORITY           ${doc.CH32_IRQ_TIM1_UP_PRIORITY!"14"}
#define CH32_IRQ_TIM1_CC_PRIORITY           ${doc.CH32_IRQ_TIM1_CC_PRIORITY!"14"}
#define CH32_IRQ_TIM2_PRIORITY              ${doc.CH32_IRQ_TIM2_PRIORITY!"14"}
#define CH32_IRQ_TIM3_PRIORITY              ${doc.CH32_IRQ_TIM3_PRIORITY!"14"}
#define CH32_IRQ_TIM4_PRIORITY              ${doc.CH32_IRQ_TIM4_PRIORITY!"14"}
#define CH32_IRQ_TIM5_PRIORITY              ${doc.CH32_IRQ_TIM5_PRIORITY!"14"}
#define CH32_IRQ_TIM6_PRIORITY              ${doc.CH32_IRQ_TIM6_PRIORITY!"14"}
#define CH32_IRQ_TIM7_PRIORITY              ${doc.CH32_IRQ_TIM7_PRIORITY!"14"}
#define CH32_IRQ_TIM8_UP_PRIORITY           ${doc.CH32_IRQ_TIM8_UP_PRIORITY!"14"}
#define CH32_IRQ_TIM8_CC_PRIORITY           ${doc.CH32_IRQ_TIM8_CC_PRIORITY!"14"}
#define CH32_IRQ_TIM9_PRIORITY              ${doc.CH32_IRQ_TIM9_PRIORITY!"14"}
#define CH32_IRQ_TIM10_PRIORITY             ${doc.CH32_IRQ_TIM10_PRIORITY!"14"}
#define CH32_IRQ_TIM11_PRIORITY             ${doc.CH32_IRQ_TIM11_PRIORITY!"14"}
#define CH32_IRQ_TIM12_PRIORITY             ${doc.CH32_IRQ_TIM12_PRIORITY!"14"}
#define CH32_IRQ_SPI1_PRIORITY              ${doc.CH32_IRQ_SPI1_PRIORITY!"14"}
#define CH32_IRQ_SPI2_PRIORITY              ${doc.CH32_IRQ_SPI2_PRIORITY!"14"}
#define CH32_IRQ_SPI3_PRIORITY              ${doc.CH32_IRQ_SPI3_PRIORITY!"14"}
#define CH32_IRQ_SPI4_PRIORITY              ${doc.CH32_IRQ_SPI4_PRIORITY!"14"}
#define CH32_IRQ_ADC1_2_PRIORITY            ${doc.CH32_IRQ_ADC1_2_PRIORITY!"14"}
#define CH32_IRQ_DAC1_PRIORITY              ${doc.CH32_IRQ_DAC1_PRIORITY!"14"}
#define CH32_IRQ_CAN1_PRIORITY              ${doc.CH32_IRQ_CAN1_PRIORITY!"14"}
#define CH32_IRQ_CAN2_PRIORITY              ${doc.CH32_IRQ_CAN2_PRIORITY!"14"}
#define CH32_IRQ_CAN3_PRIORITY              ${doc.CH32_IRQ_CAN3_PRIORITY!"14"}
#define CH32_IRQ_ECDC_PRIORITY              ${doc.CH32_IRQ_ECDC_PRIORITY!"14"}
#define CH32_IRQ_RTC_PRIORITY               ${doc.CH32_IRQ_RTC_PRIORITY!"14"}
#define CH32_IRQ_SDIO_PRIORITY              ${doc.CH32_IRQ_SDIO_PRIORITY!"14"}
#define CH32_IRQ_ETH_PRIORITY               ${doc.CH32_IRQ_ETH_PRIORITY!"14"}
#define CH32_IRQ_QSPI1_PRIORITY             ${doc.CH32_IRQ_QSPI1_PRIORITY!"14"}
#define CH32_IRQ_QSPI2_PRIORITY             ${doc.CH32_IRQ_QSPI2_PRIORITY!"14"}
#define CH32_IRQ_I2C1_PRIORITY              ${doc.CH32_IRQ_I2C1_PRIORITY!"10"}
#define CH32_IRQ_I2C2_PRIORITY              ${doc.CH32_IRQ_I2C2_PRIORITY!"10"}
#define CH32_IRQ_I2C3_PRIORITY              ${doc.CH32_IRQ_I2C3_PRIORITY!"10"}
#define CH32_IRQ_I2C4_PRIORITY              ${doc.CH32_IRQ_I2C4_PRIORITY!"10"}
#define CH32_IRQ_USART1_PRIORITY            ${doc.CH32_IRQ_USART1_PRIORITY!"14"}
#define CH32_IRQ_USART2_PRIORITY            ${doc.CH32_IRQ_USART2_PRIORITY!"14"}
#define CH32_IRQ_USART3_PRIORITY            ${doc.CH32_IRQ_USART3_PRIORITY!"14"}
#define CH32_IRQ_USART4_PRIORITY            ${doc.CH32_IRQ_USART4_PRIORITY!"14"}
#define CH32_IRQ_USART5_PRIORITY            ${doc.CH32_IRQ_USART5_PRIORITY!"14"}
#define CH32_IRQ_USART6_PRIORITY            ${doc.CH32_IRQ_USART6_PRIORITY!"14"}
#define CH32_IRQ_USART7_PRIORITY            ${doc.CH32_IRQ_USART7_PRIORITY!"14"}
#define CH32_IRQ_USART8_PRIORITY            ${doc.CH32_IRQ_USART8_PRIORITY!"14"}
#define CH32_IRQ_USART9_PRIORITY            ${doc.CH32_IRQ_USART9_PRIORITY!"14"}
#define CH32_IRQ_USART10_PRIORITY           ${doc.CH32_IRQ_USART10_PRIORITY!"14"}
#define CH32_IRQ_USBFS_PRIORITY             ${doc.CH32_IRQ_USBFS_PRIORITY!"14"}
#define CH32_IRQ_USBHS_PRIORITY             ${doc.CH32_IRQ_USBHS_PRIORITY!"13"}
#define CH32_HSEM_IRQ_PRIORITY              ${doc.CH32_HSEM_IRQ_PRIORITY!"14"}
#define CH32_IPC_IRQ_PRIORITY               ${doc.CH32_IPC_IRQ_PRIORITY!"14"}

/*
 * ADC driver system settings.
 */
#define CH32_ADC_USE_ADC1                   ${doc.CH32_ADC_USE_ADC1!"FALSE"}
#define CH32_ADC_USE_ADC2                   ${doc.CH32_ADC_USE_ADC2!"FALSE"}
#define CH32_ADC_ADCPRE                     ${doc.CH32_ADC_ADCPRE!"CH32_ADC_ADCPRE_DIV8"}
#define CH32_ADC_ADC1_DMA_PRIORITY          ${doc.CH32_ADC_ADC1_DMA_PRIORITY!"2"}
#define CH32_ADC_ADC2_DMA_PRIORITY          ${doc.CH32_ADC_ADC2_DMA_PRIORITY!"2"}
#define CH32_ADC1_DMA_STREAM                ${doc.CH32_ADC1_DMA_STREAM!"CH32_DMA_STREAM_ID_REQ(1, 5, 120)"}
#define CH32_ADC2_DMA_STREAM                ${doc.CH32_ADC2_DMA_STREAM!"CH32_DMA_STREAM_ID_REQ(1, 6, 121)"}

/*
 * CAN driver system settings.
 */
#define CH32_CAN_REPORT_ALL_ERRORS          ${doc.CH32_CAN_REPORT_ALL_ERRORS!"FALSE"}
#define CH32_CAN_USE_CAN1                   ${doc.CH32_CAN_USE_CAN1!"FALSE"}
#define CH32_CAN_USE_CAN2                   ${doc.CH32_CAN_USE_CAN2!"FALSE"}
#define CH32_CAN_USE_CAN3                   ${doc.CH32_CAN_USE_CAN3!"FALSE"}

/*
 * CRY driver system settings.
 */
#define CH32_CRY_USE_ECDC1                  ${doc.CH32_CRY_USE_ECDC1!"FALSE"}
#define CH32_CRY_ECDC_DMA_THRESHOLD         ${doc.CH32_CRY_ECDC_DMA_THRESHOLD!"64"}
#define CH32_CRY_ECDC_IRQ_THRESHOLD         ${doc.CH32_CRY_ECDC_IRQ_THRESHOLD!"1024"}

/*
 * DAC driver system settings.
 */
#define CH32_DAC_DUAL_MODE                  ${doc.CH32_DAC_DUAL_MODE!"FALSE"}
#define CH32_DAC_USE_DAC1_CH1               ${doc.CH32_DAC_USE_DAC1_CH1!"FALSE"}
#define CH32_DAC_USE_DAC1_CH2               ${doc.CH32_DAC_USE_DAC1_CH2!"FALSE"}
#define CH32_DAC_DAC1_CH1_DMA_PRIORITY      ${doc.CH32_DAC_DAC1_CH1_DMA_PRIORITY!"2"}
#define CH32_DAC_DAC1_CH2_DMA_PRIORITY      ${doc.CH32_DAC_DAC1_CH2_DMA_PRIORITY!"2"}
#define CH32_DAC1_CH1_DMA_STREAM            ${doc.CH32_DAC1_CH1_DMA_STREAM!"CH32_DMA_STREAM_ID_REQ(2, 5, 103)"}
#define CH32_DAC1_CH2_DMA_STREAM            ${doc.CH32_DAC1_CH2_DMA_STREAM!"CH32_DMA_STREAM_ID_REQ(2, 6, 104)"}

/*
 * EFL driver system settings, for the V3F only.
 */
#define CH32_EFL_REWRITABLE                 ${doc.CH32_EFL_REWRITABLE!"FALSE"}
#define CH32_EFL_PROGRAM_TIMEOUT_US         ${doc.CH32_EFL_PROGRAM_TIMEOUT_US!"25000U"}
#define CH32_EFL_ERASE_TIMEOUT_US           ${doc.CH32_EFL_ERASE_TIMEOUT_US!"75000U"}
#define CH32_EFL_USE_PAGE_PROGRAM           ${doc.CH32_EFL_USE_PAGE_PROGRAM!"FALSE"}

/*
 * ETH driver system settings.
 */
#define CH32_ETH_TRANSMIT_BUFFERS           ${doc.CH32_ETH_TRANSMIT_BUFFERS!"2"}
#define CH32_ETH_RECEIVE_BUFFERS            ${doc.CH32_ETH_RECEIVE_BUFFERS!"4"}
#define CH32_ETH_BUFFERS_SIZE               ${doc.CH32_ETH_BUFFERS_SIZE!"1524"}
#define CH32_ETH_IP_CHECKSUM_OFFLOAD        ${doc.CH32_ETH_IP_CHECKSUM_OFFLOAD!"0"}
#define CH32_ETH_ETH1_DEFAULT_MAC_ADDRESS   ${doc.CH32_ETH_ETH1_DEFAULT_MAC_ADDRESS!"{0xAA, 0x55, 0x13, 0x37, 0x01, 0x10}"}
#define CH32_ETH_PHY_LINK_TYPE              ${doc.CH32_ETH_PHY_LINK_TYPE!"MAC_LINK_DYNAMIC"}

/*
 * GPT driver system settings.
 */
#define CH32_GPT_USE_TIM1                   ${doc.CH32_GPT_USE_TIM1!"FALSE"}
#define CH32_GPT_USE_TIM2                   ${doc.CH32_GPT_USE_TIM2!"FALSE"}
#define CH32_GPT_USE_TIM3                   ${doc.CH32_GPT_USE_TIM3!"FALSE"}
#define CH32_GPT_USE_TIM4                   ${doc.CH32_GPT_USE_TIM4!"FALSE"}
#define CH32_GPT_USE_TIM5                   ${doc.CH32_GPT_USE_TIM5!"FALSE"}
#define CH32_GPT_USE_TIM6                   ${doc.CH32_GPT_USE_TIM6!"FALSE"}
#define CH32_GPT_USE_TIM7                   ${doc.CH32_GPT_USE_TIM7!"FALSE"}
#define CH32_GPT_USE_TIM8                   ${doc.CH32_GPT_USE_TIM8!"FALSE"}
#define CH32_GPT_USE_TIM9                   ${doc.CH32_GPT_USE_TIM9!"FALSE"}
#define CH32_GPT_USE_TIM10                  ${doc.CH32_GPT_USE_TIM10!"FALSE"}
#define CH32_GPT_USE_TIM11                  ${doc.CH32_GPT_USE_TIM11!"FALSE"}
#define CH32_GPT_USE_TIM12                  ${doc.CH32_GPT_USE_TIM12!"FALSE"}

/*
 * I2C driver system settings.
 */
#define CH32_I2C_USE_I2C1                   ${doc.CH32_I2C_USE_I2C1!"FALSE"}
#define CH32_I2C_USE_I2C2                   ${doc.CH32_I2C_USE_I2C2!"FALSE"}
#define CH32_I2C_USE_I2C3                   ${doc.CH32_I2C_USE_I2C3!"FALSE"}
#define CH32_I2C_USE_I2C4                   ${doc.CH32_I2C_USE_I2C4!"FALSE"}
#define CH32_I2C_I2C1_DMA_PRIORITY          ${doc.CH32_I2C_I2C1_DMA_PRIORITY!"1"}
#define CH32_I2C_I2C2_DMA_PRIORITY          ${doc.CH32_I2C_I2C2_DMA_PRIORITY!"1"}
#define CH32_I2C_I2C3_DMA_PRIORITY          ${doc.CH32_I2C_I2C3_DMA_PRIORITY!"1"}
#define CH32_I2C_I2C4_DMA_PRIORITY          ${doc.CH32_I2C_I2C4_DMA_PRIORITY!"1"}
#define CH32_I2C1_RX_DMA_STREAM             ${doc.CH32_I2C1_RX_DMA_STREAM!"CH32_DMA_STREAM_ID_REQ(1, 7, 74)"}
#define CH32_I2C1_TX_DMA_STREAM             ${doc.CH32_I2C1_TX_DMA_STREAM!"CH32_DMA_STREAM_ID_REQ(1, 8, 73)"}
#define CH32_I2C2_RX_DMA_STREAM             ${doc.CH32_I2C2_RX_DMA_STREAM!"CH32_DMA_STREAM_ID_REQ(2, 7, 76)"}
#define CH32_I2C2_TX_DMA_STREAM             ${doc.CH32_I2C2_TX_DMA_STREAM!"CH32_DMA_STREAM_ID_REQ(2, 8, 75)"}
#define CH32_I2C3_RX_DMA_STREAM             ${doc.CH32_I2C3_RX_DMA_STREAM!"CH32_DMA_STREAM_ID_REQ(1, 7, 78)"}
#define CH32_I2C3_TX_DMA_STREAM             ${doc.CH32_I2C3_TX_DMA_STREAM!"CH32_DMA_STREAM_ID_REQ(1, 8, 77)"}
#define CH32_I2C4_RX_DMA_STREAM             ${doc.CH32_I2C4_RX_DMA_STREAM!"CH32_DMA_STREAM_ID_REQ(2, 7, 80)"}
#define CH32_I2C4_TX_DMA_STREAM             ${doc.CH32_I2C4_TX_DMA_STREAM!"CH32_DMA_STREAM_ID_REQ(2, 8, 79)"}
#define CH32_I2C_DMA_ERROR_HOOK(i2cp)       ${doc.CH32_I2C_DMA_ERROR_HOOK!"chSysHalt(\"DMA failure\")"}

/*
 * I2S driver system settings.
 */
#define CH32_I2S_USE_SPI2                   ${doc.CH32_I2S_USE_SPI2!"FALSE"}
#define CH32_I2S_USE_SPI3                   ${doc.CH32_I2S_USE_SPI3!"FALSE"}
#define CH32_I2S_SPI2_MODE                  ${doc.CH32_I2S_SPI2_MODE!"(CH32_I2S_MODE_MASTER | CH32_I2S_MODE_RX)"}
#define CH32_I2S_SPI3_MODE                  ${doc.CH32_I2S_SPI3_MODE!"(CH32_I2S_MODE_MASTER | CH32_I2S_MODE_RX)"}
#define CH32_I2S_SPI2_DMA_PRIORITY          ${doc.CH32_I2S_SPI2_DMA_PRIORITY!"1"}
#define CH32_I2S_SPI3_DMA_PRIORITY          ${doc.CH32_I2S_SPI3_DMA_PRIORITY!"1"}
#define CH32_I2S_DMA_ERROR_HOOK(i2sp)       ${doc.CH32_I2S_DMA_ERROR_HOOK!"chSysHalt(\"DMA failure\")"}

/*
 * ICU driver system settings.
 */
#define CH32_ICU_USE_TIM1                   ${doc.CH32_ICU_USE_TIM1!"FALSE"}
#define CH32_ICU_USE_TIM2                   ${doc.CH32_ICU_USE_TIM2!"FALSE"}
#define CH32_ICU_USE_TIM3                   ${doc.CH32_ICU_USE_TIM3!"FALSE"}
#define CH32_ICU_USE_TIM4                   ${doc.CH32_ICU_USE_TIM4!"FALSE"}
#define CH32_ICU_USE_TIM5                   ${doc.CH32_ICU_USE_TIM5!"FALSE"}
#define CH32_ICU_USE_TIM8                   ${doc.CH32_ICU_USE_TIM8!"FALSE"}
#define CH32_ICU_USE_TIM9                   ${doc.CH32_ICU_USE_TIM9!"FALSE"}
#define CH32_ICU_USE_TIM10                  ${doc.CH32_ICU_USE_TIM10!"FALSE"}
#define CH32_ICU_USE_TIM11                  ${doc.CH32_ICU_USE_TIM11!"FALSE"}
#define CH32_ICU_USE_TIM12                  ${doc.CH32_ICU_USE_TIM12!"FALSE"}

/*
 * PAL driver system settings.
 */
#define CH32_PAL_USE_EXTI0_7                ${doc.CH32_PAL_USE_EXTI0_7!"TRUE"}
#define CH32_PAL_USE_EXTI8_15               ${doc.CH32_PAL_USE_EXTI8_15!"TRUE"}

/*
 * PWM driver system settings.
 */
#define CH32_PWM_USE_TIM1                   ${doc.CH32_PWM_USE_TIM1!"FALSE"}
#define CH32_PWM_USE_TIM2                   ${doc.CH32_PWM_USE_TIM2!"FALSE"}
#define CH32_PWM_USE_TIM3                   ${doc.CH32_PWM_USE_TIM3!"FALSE"}
#define CH32_PWM_USE_TIM4                   ${doc.CH32_PWM_USE_TIM4!"FALSE"}
#define CH32_PWM_USE_TIM5                   ${doc.CH32_PWM_USE_TIM5!"FALSE"}
#define CH32_PWM_USE_TIM8                   ${doc.CH32_PWM_USE_TIM8!"FALSE"}
#define CH32_PWM_USE_TIM9                   ${doc.CH32_PWM_USE_TIM9!"FALSE"}
#define CH32_PWM_USE_TIM10                  ${doc.CH32_PWM_USE_TIM10!"FALSE"}
#define CH32_PWM_USE_TIM11                  ${doc.CH32_PWM_USE_TIM11!"FALSE"}
#define CH32_PWM_USE_TIM12                  ${doc.CH32_PWM_USE_TIM12!"FALSE"}

/*
 * ST driver system settings.
 */
#define QINGKE_ST_IRQ_PRIORITY              ${doc.QINGKE_ST_IRQ_PRIORITY!"13"}

/*
 * SDC driver system settings.
 */
#define CH32_SDC_USE_SDIO                   ${doc.CH32_SDC_USE_SDIO!"FALSE"}
#define CH32_SDC_SDIO_UNALIGNED_SUPPORT     ${doc.CH32_SDC_SDIO_UNALIGNED_SUPPORT!"TRUE"}
#define CH32_SDC_SDIO_WRITE_TIMEOUT         ${doc.CH32_SDC_SDIO_WRITE_TIMEOUT!"1000"}
#define CH32_SDC_SDIO_READ_TIMEOUT          ${doc.CH32_SDC_SDIO_READ_TIMEOUT!"1000"}
#define CH32_SDC_SDIO_CLOCK_DELAY           ${doc.CH32_SDC_SDIO_CLOCK_DELAY!"10"}
#define CH32_SDC_SDIO_PWRSAV                ${doc.CH32_SDC_SDIO_PWRSAV!"TRUE"}
#define CH32_SDC_SDIO_NEGEDGE               ${doc.CH32_SDC_SDIO_NEGEDGE!"TRUE"}
#define CH32_SDC_SDIO_DMA_PRIORITY          ${doc.CH32_SDC_SDIO_DMA_PRIORITY!"3"}
#define CH32_SDIO_DMA_STREAM                ${doc.CH32_SDIO_DMA_STREAM!"CH32_DMA_STREAM_ID_REQ(2, 6, 111)"}

/*
 * SIO driver system settings.
 */
#define CH32_SIO_USE_USART1                 ${doc.CH32_SIO_USE_USART1!"TRUE"}
#define CH32_SIO_USE_USART2                 ${doc.CH32_SIO_USE_USART2!"TRUE"}
#define CH32_SIO_USE_USART3                 ${doc.CH32_SIO_USE_USART3!"FALSE"}
#define CH32_SIO_USE_USART4                 ${doc.CH32_SIO_USE_USART4!"FALSE"}
#define CH32_SIO_USE_USART5                 ${doc.CH32_SIO_USE_USART5!"FALSE"}
#define CH32_SIO_USE_USART6                 ${doc.CH32_SIO_USE_USART6!"FALSE"}
#define CH32_SIO_USE_USART7                 ${doc.CH32_SIO_USE_USART7!"FALSE"}
#define CH32_SIO_USE_USART8                 ${doc.CH32_SIO_USE_USART8!"FALSE"}
#define CH32_SIO_USE_USART9                 ${doc.CH32_SIO_USE_USART9!"FALSE"}
#define CH32_SIO_USE_USART10                ${doc.CH32_SIO_USE_USART10!"FALSE"}

/*
 * SPI driver system settings.
 */
#define CH32_SPI_USE_SPI1                   ${doc.CH32_SPI_USE_SPI1!"FALSE"}
#define CH32_SPI_USE_SPI2                   ${doc.CH32_SPI_USE_SPI2!"FALSE"}
#define CH32_SPI_USE_SPI3                   ${doc.CH32_SPI_USE_SPI3!"FALSE"}
#define CH32_SPI_USE_SPI4                   ${doc.CH32_SPI_USE_SPI4!"FALSE"}
#define CH32_SPI_SPI1_DMA_PRIORITY          ${doc.CH32_SPI_SPI1_DMA_PRIORITY!"1"}
#define CH32_SPI_SPI2_DMA_PRIORITY          ${doc.CH32_SPI_SPI2_DMA_PRIORITY!"1"}
#define CH32_SPI_SPI3_DMA_PRIORITY          ${doc.CH32_SPI_SPI3_DMA_PRIORITY!"1"}
#define CH32_SPI_SPI4_DMA_PRIORITY          ${doc.CH32_SPI_SPI4_DMA_PRIORITY!"1"}
#define CH32_SPI1_RX_DMA_STREAM             ${doc.CH32_SPI1_RX_DMA_STREAM!"CH32_DMA_STREAM_ID_REQ(1, 1, 64)"}
#define CH32_SPI1_TX_DMA_STREAM             ${doc.CH32_SPI1_TX_DMA_STREAM!"CH32_DMA_STREAM_ID_REQ(1, 2, 63)"}
#define CH32_SPI2_RX_DMA_STREAM             ${doc.CH32_SPI2_RX_DMA_STREAM!"CH32_DMA_STREAM_ID_REQ(1, 3, 66)"}
#define CH32_SPI2_TX_DMA_STREAM             ${doc.CH32_SPI2_TX_DMA_STREAM!"CH32_DMA_STREAM_ID_REQ(1, 4, 65)"}
#define CH32_SPI3_RX_DMA_STREAM             ${doc.CH32_SPI3_RX_DMA_STREAM!"CH32_DMA_STREAM_ID_REQ(2, 1, 68)"}
#define CH32_SPI3_TX_DMA_STREAM             ${doc.CH32_SPI3_TX_DMA_STREAM!"CH32_DMA_STREAM_ID_REQ(2, 2, 67)"}
#define CH32_SPI4_RX_DMA_STREAM             ${doc.CH32_SPI4_RX_DMA_STREAM!"CH32_DMA_STREAM_ID_REQ(2, 3, 70)"}
#define CH32_SPI4_TX_DMA_STREAM             ${doc.CH32_SPI4_TX_DMA_STREAM!"CH32_DMA_STREAM_ID_REQ(2, 4, 69)"}
#define CH32_SPI_SELECT_MODE                ${doc.CH32_SPI_SELECT_MODE!"CH32_SPI_SELECT_MODE_LINE"}
#define CH32_SPI_DMA_ERROR_HOOK(spip)       ${doc.CH32_SPI_DMA_ERROR_HOOK!"chSysHalt(\"DMA failure\")"}

/*
 * TRNG driver system settings.
 */
#define CH32_TRNG_USE_RNG1                  ${doc.CH32_TRNG_USE_RNG1!"FALSE"}

/*
 * USB driver system settings. The USBFS ones are for the driver USBFSv2, the
 * USBHS ones for USBHSv2, see CH32H417_USB_LLD in platform.mk.
 */
#define CH32_USB_USE_USBFS                  ${doc.CH32_USB_USE_USBFS!"FALSE"}
#define CH32_USB_USBFS_SOF_NOTIFY           ${doc.CH32_USB_USBFS_SOF_NOTIFY!"TRUE"}
#define CH32_USB_USBFS_BUFFERS_SIZE         ${doc.CH32_USB_USBFS_BUFFERS_SIZE!"512U"}
#define CH32_USB_USBFS_WAKEUP_DURATION      ${doc.CH32_USB_USBFS_WAKEUP_DURATION!"8U"}
#define CH32_USB_USE_USBHS                  ${doc.CH32_USB_USE_USBHS!"FALSE"}
#define CH32_USB_USBHS_HIGH_SPEED           ${doc.CH32_USB_USBHS_HIGH_SPEED!"FALSE"}
#define CH32_USB_USBHS_BUFFERS_SIZE         ${doc.CH32_USB_USBHS_BUFFERS_SIZE!"1536U"}
#define CH32_USB_USBHS_SOF_INTERRUPT        ${doc.CH32_USB_USBHS_SOF_INTERRUPT!"TRUE"}
#define CH32_USB_USBHS_NAK_STATISTICS       ${doc.CH32_USB_USBHS_NAK_STATISTICS!"FALSE"}

/*
 * WDG driver system settings.
 */
#define CH32_WDG_USE_IWDG                   ${doc.CH32_WDG_USE_IWDG!"FALSE"}

/*
 * WSPI driver system settings.
 */
#define CH32_WSPI_USE_QSPI1                 ${doc.CH32_WSPI_USE_QSPI1!"FALSE"}
#define CH32_WSPI_USE_QSPI2                 ${doc.CH32_WSPI_USE_QSPI2!"FALSE"}
#define CH32_WSPI_QSPI1_PRESCALER_VALUE     ${doc.CH32_WSPI_QSPI1_PRESCALER_VALUE!"4"}
#define CH32_WSPI_QSPI2_PRESCALER_VALUE     ${doc.CH32_WSPI_QSPI2_PRESCALER_VALUE!"4"}
#define CH32_WSPI_QSPI1_DMA_PRIORITY        ${doc.CH32_WSPI_QSPI1_DMA_PRIORITY!"1"}
#define CH32_WSPI_QSPI2_DMA_PRIORITY        ${doc.CH32_WSPI_QSPI2_DMA_PRIORITY!"1"}
#define CH32_QSPI1_DMA_STREAM               ${doc.CH32_QSPI1_DMA_STREAM!"CH32_DMA_STREAM_ID_REQ(1, 6, 71)"}
#define CH32_QSPI2_DMA_STREAM               ${doc.CH32_QSPI2_DMA_STREAM!"CH32_DMA_STREAM_ID_REQ(2, 5, 72)"}
#define CH32_WSPI_DMA_ERROR_HOOK(wspip)     ${doc.CH32_WSPI_DMA_ERROR_HOOK!"chSysHalt(\"DMA failure\")"}

#endif /* XMCUCONF_H */
