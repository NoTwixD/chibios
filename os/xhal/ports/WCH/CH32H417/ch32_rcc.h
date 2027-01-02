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
 * @file    CH32H417/ch32_rcc.h
 * @brief   RCC helper driver header.
 * @note    The registers with the bits of several peripherals are shared by
 *          the two cores, and none of them has set and clear registers. They
 *          are only modified through @p ch32SharedModify(), which holds a
 *          hardware semaphore for the time of the access.
 *
 * @addtogroup CH32H417_RCC
 * @{
 */

#ifndef CH32_RCC_H
#define CH32_RCC_H

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver macros.                                                            */
/*===========================================================================*/

/**
 * @name    Generic RCC operations
 * @note    The low power parameter is ignored, the device has no separate
 *          enables for the low power modes.
 * @{
 */
#define rccEnableHB1(mask, lp) {                                            \
  ch32SharedModify(&RCC->HB1PCENR, 0U, (mask));                             \
  (void)(lp);                                                               \
}
#define rccDisableHB1(mask) {                                               \
  ch32SharedModify(&RCC->HB1PCENR, (mask), 0U);                             \
}
#define rccResetHB1(mask) {                                                 \
  ch32SharedModify(&RCC->HB1PRSTR, 0U, (mask));                             \
  ch32SharedModify(&RCC->HB1PRSTR, (mask), 0U);                             \
}
#define rccEnableHB2(mask, lp) {                                            \
  ch32SharedModify(&RCC->HB2PCENR, 0U, (mask));                             \
  (void)(lp);                                                               \
}
#define rccDisableHB2(mask) {                                               \
  ch32SharedModify(&RCC->HB2PCENR, (mask), 0U);                             \
}
#define rccResetHB2(mask) {                                                 \
  ch32SharedModify(&RCC->HB2PRSTR, 0U, (mask));                             \
  ch32SharedModify(&RCC->HB2PRSTR, (mask), 0U);                             \
}
#define rccEnableHB(mask, lp) {                                             \
  ch32SharedModify(&RCC->HBPCENR, 0U, (mask));                              \
  (void)(lp);                                                               \
}
#define rccDisableHB(mask) {                                                \
  ch32SharedModify(&RCC->HBPCENR, (mask), 0U);                              \
}
#define rccResetHB(mask) {                                                  \
  ch32SharedModify(&RCC->HBRSTR, 0U, (mask));                               \
  ch32SharedModify(&RCC->HBRSTR, (mask), 0U);                               \
}
/** @} */

/**
 * @name    GPIO and AFIO specific RCC operations
 * @{
 */
#define rccEnableGPIO(lp)                                                   \
  rccEnableHB2(RCC_HB2PCENR_AFIOEN | RCC_HB2PCENR_IOPAEN |                  \
               RCC_HB2PCENR_IOPBEN | RCC_HB2PCENR_IOPCEN |                  \
               RCC_HB2PCENR_IOPDEN | RCC_HB2PCENR_IOPEEN |                  \
               RCC_HB2PCENR_IOPFEN, lp)
/** @} */

/**
 * @name    Peripherals specific RCC operations
 * @{
 */
#define rccEnableTIM2(lp) rccEnableHB1(RCC_HB1PCENR_TIM2EN, lp)
#define rccDisableTIM2() rccDisableHB1(RCC_HB1PCENR_TIM2EN)
#define rccResetTIM2() rccResetHB1(RCC_HB1PRSTR_TIM2RST)
#define rccEnableTIM3(lp) rccEnableHB1(RCC_HB1PCENR_TIM3EN, lp)
#define rccDisableTIM3() rccDisableHB1(RCC_HB1PCENR_TIM3EN)
#define rccResetTIM3() rccResetHB1(RCC_HB1PRSTR_TIM3RST)
#define rccEnableTIM4(lp) rccEnableHB1(RCC_HB1PCENR_TIM4EN, lp)
#define rccDisableTIM4() rccDisableHB1(RCC_HB1PCENR_TIM4EN)
#define rccResetTIM4() rccResetHB1(RCC_HB1PRSTR_TIM4RST)
#define rccEnableTIM5(lp) rccEnableHB1(RCC_HB1PCENR_TIM5EN, lp)
#define rccDisableTIM5() rccDisableHB1(RCC_HB1PCENR_TIM5EN)
#define rccResetTIM5() rccResetHB1(RCC_HB1PRSTR_TIM5RST)
#define rccEnableTIM6(lp) rccEnableHB1(RCC_HB1PCENR_TIM6EN, lp)
#define rccDisableTIM6() rccDisableHB1(RCC_HB1PCENR_TIM6EN)
#define rccResetTIM6() rccResetHB1(RCC_HB1PRSTR_TIM6RST)
#define rccEnableTIM7(lp) rccEnableHB1(RCC_HB1PCENR_TIM7EN, lp)
#define rccDisableTIM7() rccDisableHB1(RCC_HB1PCENR_TIM7EN)
#define rccResetTIM7() rccResetHB1(RCC_HB1PRSTR_TIM7RST)
#define rccEnableUSART6(lp) rccEnableHB1(RCC_HB1PCENR_USART6EN, lp)
#define rccDisableUSART6() rccDisableHB1(RCC_HB1PCENR_USART6EN)
#define rccResetUSART6() rccResetHB1(RCC_HB1PRSTR_USART6RST)
#define rccEnableUSART7(lp) rccEnableHB1(RCC_HB1PCENR_USART7EN, lp)
#define rccDisableUSART7() rccDisableHB1(RCC_HB1PCENR_USART7EN)
#define rccResetUSART7() rccResetHB1(RCC_HB1PRSTR_USART7RST)
#define rccEnableUSART8(lp) rccEnableHB1(RCC_HB1PCENR_USART8EN, lp)
#define rccDisableUSART8() rccDisableHB1(RCC_HB1PCENR_USART8EN)
#define rccResetUSART8() rccResetHB1(RCC_HB1PRSTR_USART8RST)
#define rccEnableLPTIM1(lp) rccEnableHB1(RCC_HB1PCENR_LPTIM1EN, lp)
#define rccDisableLPTIM1() rccDisableHB1(RCC_HB1PCENR_LPTIM1EN)
#define rccResetLPTIM1() rccResetHB1(RCC_HB1PRSTR_LPTIM1RST)
#define rccEnableLPTIM2(lp) rccEnableHB1(RCC_HB1PCENR_LPTIM2EN, lp)
#define rccDisableLPTIM2() rccDisableHB1(RCC_HB1PCENR_LPTIM2EN)
#define rccResetLPTIM2() rccResetHB1(RCC_HB1PRSTR_LPTIM2RST)
#define rccEnableWWDG(lp) rccEnableHB1(RCC_HB1PCENR_WWDGEN, lp)
#define rccDisableWWDG() rccDisableHB1(RCC_HB1PCENR_WWDGEN)
#define rccResetWWDG() rccResetHB1(RCC_HB1PRSTR_WWDGRST)
#define rccEnableQSPI1(lp) rccEnableHB1(RCC_HB1PCENR_QSPI1EN, lp)
#define rccDisableQSPI1() rccDisableHB1(RCC_HB1PCENR_QSPI1EN)
#define rccResetQSPI1() rccResetHB1(RCC_HB1PRSTR_QSPI1RST)
#define rccEnableQSPI2(lp) rccEnableHB1(RCC_HB1PCENR_QSPI2EN, lp)
#define rccDisableQSPI2() rccDisableHB1(RCC_HB1PCENR_QSPI2EN)
#define rccResetQSPI2() rccResetHB1(RCC_HB1PRSTR_QSPI2RST)
#define rccEnableSPI2(lp) rccEnableHB1(RCC_HB1PCENR_SPI2EN, lp)
#define rccDisableSPI2() rccDisableHB1(RCC_HB1PCENR_SPI2EN)
#define rccResetSPI2() rccResetHB1(RCC_HB1PRSTR_SPI2RST)
#define rccEnableSPI3(lp) rccEnableHB1(RCC_HB1PCENR_SPI3EN, lp)
#define rccDisableSPI3() rccDisableHB1(RCC_HB1PCENR_SPI3EN)
#define rccResetSPI3() rccResetHB1(RCC_HB1PRSTR_SPI3RST)
#define rccEnableSPI4(lp) rccEnableHB1(RCC_HB1PCENR_SPI4EN, lp)
#define rccDisableSPI4() rccDisableHB1(RCC_HB1PCENR_SPI4EN)
#define rccResetSPI4() rccResetHB1(RCC_HB1PRSTR_SPI4RST)
#define rccEnableUSART2(lp) rccEnableHB1(RCC_HB1PCENR_USART2EN, lp)
#define rccDisableUSART2() rccDisableHB1(RCC_HB1PCENR_USART2EN)
#define rccResetUSART2() rccResetHB1(RCC_HB1PRSTR_USART2RST)
#define rccEnableUSART3(lp) rccEnableHB1(RCC_HB1PCENR_USART3EN, lp)
#define rccDisableUSART3() rccDisableHB1(RCC_HB1PCENR_USART3EN)
#define rccResetUSART3() rccResetHB1(RCC_HB1PRSTR_USART3RST)
#define rccEnableUSART4(lp) rccEnableHB1(RCC_HB1PCENR_USART4EN, lp)
#define rccDisableUSART4() rccDisableHB1(RCC_HB1PCENR_USART4EN)
#define rccResetUSART4() rccResetHB1(RCC_HB1PRSTR_USART4RST)
#define rccEnableUSART5(lp) rccEnableHB1(RCC_HB1PCENR_USART5EN, lp)
#define rccDisableUSART5() rccDisableHB1(RCC_HB1PCENR_USART5EN)
#define rccResetUSART5() rccResetHB1(RCC_HB1PRSTR_USART5RST)
#define rccEnableI2C1(lp) rccEnableHB1(RCC_HB1PCENR_I2C1EN, lp)
#define rccDisableI2C1() rccDisableHB1(RCC_HB1PCENR_I2C1EN)
#define rccResetI2C1() rccResetHB1(RCC_HB1PRSTR_I2C1RST)
#define rccEnableI2C2(lp) rccEnableHB1(RCC_HB1PCENR_I2C2EN, lp)
#define rccDisableI2C2() rccDisableHB1(RCC_HB1PCENR_I2C2EN)
#define rccResetI2C2() rccResetHB1(RCC_HB1PRSTR_I2C2RST)
#define rccEnableCAN3(lp) rccEnableHB1(RCC_HB1PCENR_CAN3EN, lp)
#define rccDisableCAN3() rccDisableHB1(RCC_HB1PCENR_CAN3EN)
#define rccResetCAN3() rccResetHB1(RCC_HB1PRSTR_CAN3RST)
#define rccEnableCAN1(lp) rccEnableHB1(RCC_HB1PCENR_CAN1EN, lp)
#define rccDisableCAN1() rccDisableHB1(RCC_HB1PCENR_CAN1EN)
#define rccResetCAN1() rccResetHB1(RCC_HB1PRSTR_CAN1RST)
#define rccEnableCAN2(lp) rccEnableHB1(RCC_HB1PCENR_CAN2EN, lp)
#define rccDisableCAN2() rccDisableHB1(RCC_HB1PCENR_CAN2EN)
#define rccResetCAN2() rccResetHB1(RCC_HB1PRSTR_CAN2RST)
#define rccEnableBKP(lp) rccEnableHB1(RCC_HB1PCENR_BKPEN, lp)
#define rccDisableBKP() rccDisableHB1(RCC_HB1PCENR_BKPEN)
#define rccResetBKP() rccResetHB1(RCC_HB1PRSTR_BKPRST)
#define rccEnablePWR(lp) rccEnableHB1(RCC_HB1PCENR_PWREN, lp)
#define rccDisablePWR() rccDisableHB1(RCC_HB1PCENR_PWREN)
#define rccResetPWR() rccResetHB1(RCC_HB1PRSTR_PWRRST)
#define rccEnableDAC(lp) rccEnableHB1(RCC_HB1PCENR_DACEN, lp)
#define rccDisableDAC() rccDisableHB1(RCC_HB1PCENR_DACEN)
#define rccResetDAC() rccResetHB1(RCC_HB1PRSTR_DACRST)
#define rccEnableI2C3(lp) rccEnableHB1(RCC_HB1PCENR_I2C3EN, lp)
#define rccDisableI2C3() rccDisableHB1(RCC_HB1PCENR_I2C3EN)
#define rccResetI2C3() rccResetHB1(RCC_HB1PRSTR_I2C3RST)
#define rccEnableSWPMI(lp) rccEnableHB1(RCC_HB1PCENR_SWPMIEN, lp)
#define rccDisableSWPMI() rccDisableHB1(RCC_HB1PCENR_SWPMIEN)
#define rccEnableHSADC(lp) rccEnableHB2(RCC_HB2PCENR_HSADCEN, lp)
#define rccDisableHSADC() rccDisableHB2(RCC_HB2PCENR_HSADCEN)
#define rccResetHSADC() rccResetHB2(RCC_HB2PRSTR_HSADCRST)
#define rccEnableADC1(lp) rccEnableHB2(RCC_HB2PCENR_ADC1EN, lp)
#define rccDisableADC1() rccDisableHB2(RCC_HB2PCENR_ADC1EN)
#define rccResetADC1() rccResetHB2(RCC_HB2PRSTR_ADC1RST)
#define rccEnableADC2(lp) rccEnableHB2(RCC_HB2PCENR_ADC2EN, lp)
#define rccDisableADC2() rccDisableHB2(RCC_HB2PCENR_ADC2EN)
#define rccResetADC2() rccResetHB2(RCC_HB2PRSTR_ADC2RST)
#define rccEnableTIM1(lp) rccEnableHB2(RCC_HB2PCENR_TIM1EN, lp)
#define rccDisableTIM1() rccDisableHB2(RCC_HB2PCENR_TIM1EN)
#define rccResetTIM1() rccResetHB2(RCC_HB2PRSTR_TIM1RST)
#define rccEnableSPI1(lp) rccEnableHB2(RCC_HB2PCENR_SPI1EN, lp)
#define rccDisableSPI1() rccDisableHB2(RCC_HB2PCENR_SPI1EN)
#define rccResetSPI1() rccResetHB2(RCC_HB2PRSTR_SPI1RST)
#define rccEnableTIM8(lp) rccEnableHB2(RCC_HB2PCENR_TIM8EN, lp)
#define rccDisableTIM8() rccDisableHB2(RCC_HB2PCENR_TIM8EN)
#define rccResetTIM8() rccResetHB2(RCC_HB2PRSTR_TIM8RST)
#define rccEnableUSART1(lp) rccEnableHB2(RCC_HB2PCENR_USART1EN, lp)
#define rccDisableUSART1() rccDisableHB2(RCC_HB2PCENR_USART1EN)
#define rccResetUSART1() rccResetHB2(RCC_HB2PRSTR_USART1RST)
#define rccEnableI2C4(lp) rccEnableHB2(RCC_HB2PCENR_I2C4EN, lp)
#define rccDisableI2C4() rccDisableHB2(RCC_HB2PCENR_I2C4EN)
#define rccResetI2C4() rccResetHB2(RCC_HB2PRSTR_I2C4RST)
#define rccEnableSAI(lp) rccEnableHB2(RCC_HB2PCENR_SAIEN, lp)
#define rccDisableSAI() rccDisableHB2(RCC_HB2PCENR_SAIEN)
#define rccResetSAI() rccResetHB2(RCC_HB2PRSTR_SAIRST)
#define rccEnableSDIO(lp) rccEnableHB2(RCC_HB2PCENR_SDIOEN, lp)
#define rccDisableSDIO() rccDisableHB2(RCC_HB2PCENR_SDIOEN)
#define rccResetSDIO() rccResetHB2(RCC_HB2PRSTR_SDIORST)
#define rccEnableTIM9(lp) rccEnableHB2(RCC_HB2PCENR_TIM9EN, lp)
#define rccDisableTIM9() rccDisableHB2(RCC_HB2PCENR_TIM9EN)
#define rccResetTIM9() rccResetHB2(RCC_HB2PRSTR_TIM9RST)
#define rccEnableTIM10(lp) rccEnableHB2(RCC_HB2PCENR_TIM10EN, lp)
#define rccDisableTIM10() rccDisableHB2(RCC_HB2PCENR_TIM10EN)
#define rccResetTIM10() rccResetHB2(RCC_HB2PRSTR_TIM10RST)
#define rccEnableTIM11(lp) rccEnableHB2(RCC_HB2PCENR_TIM11EN, lp)
#define rccDisableTIM11() rccDisableHB2(RCC_HB2PCENR_TIM11EN)
#define rccResetTIM11() rccResetHB2(RCC_HB2PRSTR_TIM11RST)
#define rccEnableTIM12(lp) rccEnableHB2(RCC_HB2PCENR_TIM12EN, lp)
#define rccDisableTIM12() rccDisableHB2(RCC_HB2PCENR_TIM12EN)
#define rccResetTIM12() rccResetHB2(RCC_HB2PRSTR_TIM12RST)
#define rccEnableOPCM(lp) rccEnableHB2(RCC_HB2PCENR_OPCMEN, lp)
#define rccDisableOPCM() rccDisableHB2(RCC_HB2PCENR_OPCMEN)
#define rccResetOPCM() rccResetHB2(RCC_HB2PRSTR_OPCMRST)
#define rccEnableDFSDM(lp) rccEnableHB2(RCC_HB2PCENR_DFSDMEN, lp)
#define rccDisableDFSDM() rccDisableHB2(RCC_HB2PCENR_DFSDMEN)
#define rccResetDFSDM() rccResetHB2(RCC_HB2PRSTR_DFSDMRST)
#define rccEnableECDC(lp) rccEnableHB2(RCC_HB2PCENR_ECDCEN, lp)
#define rccDisableECDC() rccDisableHB2(RCC_HB2PCENR_ECDCEN)
#define rccResetECDC() rccResetHB2(RCC_HB2PRSTR_ECDCRST)
#define rccEnableGPHA(lp) rccEnableHB2(RCC_HB2PCENR_GPHAEN, lp)
#define rccDisableGPHA() rccDisableHB2(RCC_HB2PCENR_GPHAEN)
#define rccResetGPHA() rccResetHB2(RCC_HB2PRSTR_GPHARST)
#define rccEnableLTDC(lp) rccEnableHB2(RCC_HB2PCENR_LTDCEN, lp)
#define rccDisableLTDC() rccDisableHB2(RCC_HB2PCENR_LTDCEN)
#define rccResetLTDC() rccResetHB2(RCC_HB2PRSTR_LTDCRST)
#define rccEnableI3C(lp) rccEnableHB2(RCC_HB2PCENR_I3CEN, lp)
#define rccDisableI3C() rccDisableHB2(RCC_HB2PCENR_I3CEN)
#define rccResetI3C() rccResetHB2(RCC_HB2PRSTR_I3CRST)
#define rccEnableDMA1(lp) rccEnableHB(RCC_HBPCENR_DMA1EN, lp)
#define rccDisableDMA1() rccDisableHB(RCC_HBPCENR_DMA1EN)
#define rccResetDMA1() rccResetHB(RCC_HBRSTR_DMA1RST)
#define rccEnableDMA2(lp) rccEnableHB(RCC_HBPCENR_DMA2EN, lp)
#define rccDisableDMA2() rccDisableHB(RCC_HBPCENR_DMA2EN)
#define rccResetDMA2() rccResetHB(RCC_HBRSTR_DMA2RST)
#define rccEnableCRC(lp) rccEnableHB(RCC_HBPCENR_CRCEN, lp)
#define rccDisableCRC() rccDisableHB(RCC_HBPCENR_CRCEN)
#define rccEnableFMC(lp) rccEnableHB(RCC_HBPCENR_FMCEN, lp)
#define rccDisableFMC() rccDisableHB(RCC_HBPCENR_FMCEN)
#define rccResetFMC() rccResetHB(RCC_HBRSTR_FMCRST)
#define rccEnableRNG(lp) rccEnableHB(RCC_HBPCENR_RNGEN, lp)
#define rccDisableRNG() rccDisableHB(RCC_HBPCENR_RNGEN)
#define rccResetRNG() rccResetHB(RCC_HBRSTR_RNGRST)
#define rccEnableSDMMC(lp) rccEnableHB(RCC_HBPCENR_SDMMCEN, lp)
#define rccDisableSDMMC() rccDisableHB(RCC_HBPCENR_SDMMCEN)
#define rccResetSDMMC() rccResetHB(RCC_HBRSTR_SDMMCRST)
#define rccEnableUSBHS(lp) rccEnableHB(RCC_HBPCENR_USBHSEN, lp)
#define rccDisableUSBHS() rccDisableHB(RCC_HBPCENR_USBHSEN)
#define rccResetUSBHS() rccResetHB(RCC_HBRSTR_USBHSRST)
#define rccEnableUSBSS(lp) rccEnableHB(RCC_HBPCENR_USBSSEN, lp)
#define rccDisableUSBSS() rccDisableHB(RCC_HBPCENR_USBSSEN)
#define rccResetUSBSS() rccResetHB(RCC_HBRSTR_USBSSRST)
#define rccEnableDVP(lp) rccEnableHB(RCC_HBPCENR_DVPEN, lp)
#define rccDisableDVP() rccDisableHB(RCC_HBPCENR_DVPEN)
#define rccResetDVP() rccResetHB(RCC_HBRSTR_DVPRST)
#define rccEnableETHMAC(lp) rccEnableHB(RCC_HBPCENR_ETHMACEN, lp)
#define rccDisableETHMAC() rccDisableHB(RCC_HBPCENR_ETHMACEN)
#define rccResetETHMAC() rccResetHB(RCC_HBRSTR_ETHMACRST)
#define rccEnableUSBFS(lp) rccEnableHB(RCC_HBPCENR_OTGFSEN, lp)
#define rccDisableUSBFS() rccDisableHB(RCC_HBPCENR_OTGFSEN)
#define rccResetUSBFS() rccResetHB(RCC_HBRSTR_OTGFSRST)
#define rccEnableUHSIF(lp) rccEnableHB(RCC_HBPCENR_UHSIFEN, lp)
#define rccDisableUHSIF() rccDisableHB(RCC_HBPCENR_UHSIFEN)
#define rccResetUHSIF() rccResetHB(RCC_HBRSTR_UHSIFRST)
#define rccEnableUSBPD(lp) rccEnableHB(RCC_HBPCENR_USBPDEN, lp)
#define rccDisableUSBPD() rccDisableHB(RCC_HBPCENR_USBPDEN)
#define rccResetUSBPD() rccResetHB(RCC_HBRSTR_USBPDRST)
#define rccEnableSERDES(lp) rccEnableHB(RCC_HBPCENR_SERDESEN, lp)
#define rccDisableSERDES() rccDisableHB(RCC_HBPCENR_SERDESEN)
#define rccResetSERDES() rccResetHB(RCC_HBRSTR_SERDESRST)
#define rccEnablePIOC(lp) rccEnableHB(RCC_HBPCENR_PIOCEN, lp)
#define rccDisablePIOC() rccDisableHB(RCC_HBPCENR_PIOCEN)
#define rccResetPIOC() rccResetHB(RCC_HBRSTR_PIOCRST)

/* Names used by the shared drivers.*/
#define rccEnableETH(lp) rccEnableETHMAC(lp)
#define rccDisableETH() rccDisableETHMAC()
#define rccResetETH() rccResetETHMAC()
#define rccEnableDAC1(lp) rccEnableDAC(lp)
#define rccDisableDAC1() rccDisableDAC()
#define rccResetDAC1() rccResetDAC()
#define rccEnableRNG1(lp) rccEnableRNG(lp)
#define rccDisableRNG1() rccDisableRNG()
#define rccResetRNG1() rccResetRNG()
/** @} */

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#ifdef __cplusplus
extern "C" {
#endif
  void ch32SharedModify(volatile uint32_t *regp, uint32_t clear, uint32_t set);
#ifdef __cplusplus
}
#endif

#endif /* CH32_RCC_H */

/** @} */
