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
 * @file    CH32H417/hal_lld.c
 * @brief   CH32H417 HAL subsystem low level driver source.
 *
 * @addtogroup HAL
 * @{
 */

#include "hal.h"

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/**
 * @brief   Time allowed to a system clock switch, in microseconds.
 */
#define CH32_SYSCLK_SWITCH_TIME             1000U

/**
 * @brief   All the PLLs, any of them can be the source of the system clock.
 */
#define CH32_PLLS_ON                        (RCC_CTLR_PLLON |               \
                                             RCC_CTLR_USBHS_PLLON |         \
                                             RCC_CTLR_USBSS_PLLON |         \
                                             RCC_CTLR_ETH_PLLON |           \
                                             RCC_CTLR_SERDES_PLLON)
#define CH32_PLLS_RDY                       (RCC_CTLR_PLLRDY |              \
                                             RCC_CTLR_USBHS_PLLRDY |        \
                                             RCC_CTLR_USBSS_PLLRDY |        \
                                             RCC_CTLR_ETH_PLLRDY |          \
                                             RCC_CTLR_SERDES_PLLRDY)

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

/**
 * @brief   Timeout, in microseconds, of a wait performed while the system
 *          runs from the HSI during the clock setup.
 * @details The HAL converts timeouts using the final frequency of the
 *          counter, which in that phase is clocked by the HSI through the
 *          final bus prescaler. The wait is longer than asked when the
 *          final system clock is faster than the HSI, which is harmless,
 *          and is stretched here when it is slower.
 */
#if (CH32_SYSCLK >= CH32_HSICLK) || defined(__DOXYGEN__)
#define CH32_SETUP_TIME(us)                 (us)
#else
#define CH32_SETUP_TIME(us)                                                 \
  ((us) * ((CH32_HSICLK + CH32_SYSCLK - 1U) / CH32_SYSCLK))
#endif

/**
 * @brief   Timeout, in microseconds, of a wait performed before the final
 *          bus prescaler is installed.
 * @details The clock tree is whatever the previous program left, a
 *          bootloader for example: the counter can run at up to the
 *          maximum HB frequency. The wait is stretched for that case, it
 *          is longer than asked in the others.
 */
#define CH32_ENTRY_TIME(us)                                                 \
  ((us) * ((CH32_HCLK_MAX + CH32_HCLK - 1U) / CH32_HCLK))

/* The longest wait, counted at the final HCLK, must stay within the half
   range of the timeout counter.*/
#if ((CH32_HCLK + 999999U) / 1000000U) *                                    \
    CH32_ENTRY_TIME(CH32_CFG_OSCILLATORS_STARTUP_TIME) > 0x7FFFFFFFU
#error "CH32_CFG_OSCILLATORS_STARTUP_TIME too large for this HCLK"
#endif
#if ((CH32_HCLK + 999999U) / 1000000U) * CH32_CFG_LSE_STARTUP_TIME >        \
    0x7FFFFFFFU
#error "CH32_CFG_LSE_STARTUP_TIME too large for this HCLK"
#endif

#if (CH32_NO_INIT == FALSE) || defined(__DOXYGEN__)
/**
 * @brief   Configures the clock tree as specified in @p xmcuconf.h.
 * @note    The other core must not be running from the flash or using a
 *          peripheral. The simplest way is to do this on the V3F before it
 *          wakes the V5F, whose image then has @p CH32_NO_INIT set.
 *
 * @return              The operation result.
 * @retval false        if the clock tree has been configured.
 * @retval true         if an oscillator, the PLL, the flash divider or
 *                      the clock switch did not respond, the clock tree
 *                      is left as it is at that point and the caller halts
 *                      the system.
 */
static bool hal_lld_clock_configure(void) {

  /* The HSI is always on and the system runs from it while the rest of
     the clock tree is stopped and set up again. A reset made by a debug
     probe can leave the PLL running.*/
  RCC->CTLR |= RCC_CTLR_HSION;
  if (halRegWaitAllSet32X(&RCC->CTLR, RCC_CTLR_HSIRDY,
                          CH32_ENTRY_TIME(CH32_CFG_OSCILLATORS_STARTUP_TIME),
                          NULL)) {
    return true;
  }
  RCC->CFGR0 = (RCC->CFGR0 & ~RCC_CFGR0_SW_Msk) | CH32_SW_HSI;
  if (halRegWaitMatch32X(&RCC->CFGR0, RCC_CFGR0_SWS_Msk,
                         CH32_SW_HSI << RCC_CFGR0_SWS_Pos,
                         CH32_ENTRY_TIME(CH32_SYSCLK_SWITCH_TIME), NULL)) {
    return true;
  }
  RCC->PLLCFGR &= ~RCC_PLLCFGR_SYSPLL_GATE;
  RCC->CTLR    &= ~(CH32_PLLS_ON | RCC_CTLR_CSSON);
  if (halRegWaitAllClear32X(&RCC->CTLR, CH32_PLLS_RDY,
                            CH32_ENTRY_TIME(CH32_CFG_OSCILLATORS_STARTUP_TIME),
                            NULL)) {
    return true;
  }
  RCC->CTLR &= ~RCC_CTLR_HSEON;
  if (halRegWaitAllClear32X(&RCC->CTLR, RCC_CTLR_HSERDY,
                            CH32_ENTRY_TIME(CH32_CFG_OSCILLATORS_STARTUP_TIME),
                            NULL)) {
    return true;
  }

  /* Prescalers, set while running at the lowest frequency.*/
  RCC->CFGR0 = (RCC->CFGR0 & ~(RCC_CFGR0_HPRE_Msk  | RCC_CFGR0_FPRE_Msk |
                               RCC_CFGR0_PPRE2_Msk | RCC_CFGR0_ADCPRE_Msk)) |
               CH32_HPRE | CH32_FPRE;

#if CH32_HSE_ENABLED == TRUE
  /* HSE activation, the bypass setting can only change while it is off.*/
#if defined(CH32_HSE_BYPASS)
  RCC->CTLR |= RCC_CTLR_HSEBYP;
#else
  RCC->CTLR &= ~RCC_CTLR_HSEBYP;
#endif
  RCC->CTLR |= RCC_CTLR_HSEON;
  if (halRegWaitAllSet32X(&RCC->CTLR, RCC_CTLR_HSERDY,
                          CH32_SETUP_TIME(CH32_CFG_OSCILLATORS_STARTUP_TIME),
                          NULL)) {
    return true;
  }
#endif

#if CH32_ACTIVATE_PLL == TRUE
  /* PLL setup and activation, the gate towards the system clock switch is
     still closed.*/
  RCC->PLLCFGR = (RCC->PLLCFGR & ~(RCC_PLLCFGR_SYSPLL_SEL_Msk |
                                   RCC_PLLCFGR_PLL_SRC_DIV_Msk |
                                   RCC_PLLCFGR_PLLSRC_Msk |
                                   RCC_PLLCFGR_PLLMUL_Msk)) |
                 CH32_PLLDIV | CH32_PLLSRC | CH32_PLLMUL;
  RCC->CTLR   |= RCC_CTLR_PLLON;
  if (halRegWaitAllSet32X(&RCC->CTLR, RCC_CTLR_PLLRDY,
                          CH32_SETUP_TIME(CH32_CFG_OSCILLATORS_STARTUP_TIME),
                          NULL)) {
    return true;
  }
#endif /* CH32_ACTIVATE_PLL == TRUE */

  /* Flash divider for the final frequency, then the switch.*/
  FLASH->ACTLR = (FLASH->ACTLR & ~FLASH_ACTLR_SCK_CFG_Msk) | CH32_FLASHBITS;
  if ((FLASH->ACTLR & FLASH_ACTLR_SCK_CFG_Msk) != CH32_FLASHBITS) {
    return true;
  }
#if CH32_SW != CH32_SW_HSI
#if CH32_ACTIVATE_PLL == TRUE
  RCC->PLLCFGR |= RCC_PLLCFGR_SYSPLL_GATE;
#endif
  RCC->CFGR0 |= CH32_SW;
  if (halRegWaitMatch32X(&RCC->CFGR0, RCC_CFGR0_SWS_Msk,
                         CH32_SW << RCC_CFGR0_SWS_Pos,
                         CH32_SETUP_TIME(CH32_SYSCLK_SWITCH_TIME), NULL)) {
    return true;
  }
#endif

  return false;
}

/**
 * @brief   Starts the low speed clocks and selects the RTC one.
 * @details The access to the backup domain is left open if it is used.
 *
 * @return              The operation result.
 * @retval false        if the operation succeeded.
 * @retval true         if a timeout occurred.
 */
static bool hal_lld_low_speed_clocks_configure(void) {

#if CH32_LSI_ENABLED == TRUE
  RCC->RSTSCKR |= RCC_RSTSCKR_LSION;
  if (halRegWaitAllSet32X(&RCC->RSTSCKR, RCC_RSTSCKR_LSIRDY,
                          CH32_CFG_OSCILLATORS_STARTUP_TIME, NULL)) {
    return true;
  }
#endif

#if (CH32_LSE_ENABLED == TRUE) || (CH32_RTCSEL != CH32_RTCSEL_NOCLOCK)
  rccEnablePWR(true);
  rccEnableBKP(true);
  PWR->CTLR |= PWR_CTLR_DBP;

#if CH32_RTCSEL != CH32_RTCSEL_NOCLOCK
  /* The clock source can only be changed by a reset of the domain.*/
  if (((RCC->BDCTLR & RCC_BDCTLR_RTCSEL_Msk) != CH32_RTCSEL) &&
      ((RCC->BDCTLR & RCC_BDCTLR_RTCSEL_Msk) != CH32_RTCSEL_NOCLOCK)) {
    RCC->BDCTLR = RCC_BDCTLR_BDRST;
    RCC->BDCTLR = 0U;
  }
#endif

#if CH32_LSE_ENABLED == TRUE
  if ((RCC->BDCTLR & RCC_BDCTLR_LSEON) == 0U) {
#if defined(CH32_LSE_BYPASS)
    RCC->BDCTLR |= RCC_BDCTLR_LSEBYP;
#endif
    RCC->BDCTLR |= RCC_BDCTLR_LSEON;
  }
  if (halRegWaitAllSet32X(&RCC->BDCTLR, RCC_BDCTLR_LSERDY,
                          CH32_CFG_LSE_STARTUP_TIME, NULL)) {
    return true;
  }
#endif

#if CH32_RTCSEL != CH32_RTCSEL_NOCLOCK
  /* No effect if already selected.*/
  RCC->BDCTLR |= CH32_RTCSEL;
#endif
#endif

  return false;
}
#endif /* CH32_NO_INIT == FALSE */

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Low level HAL driver initialization.
 *
 * @notapi
 */
void hal_lld_init(void) {

  /* The interrupt controller is not initialized here, the start-up code
     of the port does it. The V5F leaves alone the interrupts shared with
     the V3F.*/

  /* IRQ subsystem initialization.*/
  irqInit();

#if defined(CH32_DMA_REQUIRED)
  /* DMA subsystem initialization.*/
  dmaInit();
#endif
}

/**
 * @brief   CH32H417 clocks initialization.
 * @note    All the involved constants come from the file @p board.h and
 *          from @p xmcuconf.h.
 * @note    This function should be invoked just after the system reset,
 *          usually from @p __early_init(). It runs before the kernel is
 *          initialized, a failure ends in @p halSftFail().
 *
 * @special
 */
void ch32_clock_init(void) {

  /* The SysTick of this core is started free running on the HB clock, it is
     the timeouts counter of the HAL from now on and the kernel port adopts
     it as its realtime counter.*/
  QINGKE_STK(QINGKE_STK_CTLR) = 0U;
  QINGKE_STK_CLEAR_CNTIF();
  QINGKE_STK(QINGKE_STK_CMP)  = 0xFFFFFFFFU;
  QINGKE_STK(QINGKE_STK_CNT)  = 0U;
  QINGKE_STK(QINGKE_STK_CTLR) = QINGKE_STK_CTLR_STE | QINGKE_STK_CTLR_STCLK;

#if CH32_NO_INIT == FALSE
  halSftFailOnError(hal_lld_clock_configure(), "clkinit");
  halSftFailOnError(hal_lld_low_speed_clocks_configure(), "lsclkinit");
#endif
}

/**
 * @brief   Changes some bits of a register used by both the cores.
 * @details The interrupts are masked and a hardware semaphore is held for
 *          the time of the read-modify-write. The other core waits for as
 *          long, its interrupts masked too.
 * @note    It can be called from any context, including before the
 *          initialization of the kernel.
 *
 * @param[in] regp      pointer to the register
 * @param[in] clear     bits to be cleared
 * @param[in] set       bits to be set, after the others have been cleared
 *
 * @special
 */
void ch32SharedModify(volatile uint32_t *regp, uint32_t clear, uint32_t set) {

  hsemSharedModify(regp, clear, set);
}

/**
 * @brief   Starts the PLL of the Ethernet unit.
 * @details The PLL multiplies the HSE clock by 20, the PHY requires an HSE
 *          clock of 25MHz.
 * @note    The Ethernet driver is the only user of this PLL.
 *
 * @return              The operation status.
 * @retval false        if the PLL is stable.
 * @retval true         if the HSE is not active or the PLL did not start.
 *
 * @api
 */
bool ch32_eth_pll_enable(void) {
  if ((RCC->CTLR & RCC_CTLR_HSERDY) == 0U) {
    return true;
  }

  ch32SharedModify(&RCC->CTLR, 0U, RCC_CTLR_ETH_PLLON);

  if (halRegWaitAllSet32X(&RCC->CTLR, RCC_CTLR_ETH_PLLRDY,
                          CH32_CFG_OSCILLATORS_STARTUP_TIME, NULL)) {
    ch32_eth_pll_disable();
    return true;
  }

  return false;
}

/**
 * @brief   Stops the PLL of the Ethernet unit.
 *
 * @api
 */
void ch32_eth_pll_disable(void) {
  ch32SharedModify(&RCC->CTLR, RCC_CTLR_ETH_PLLON, 0U);
}

/**
 * @brief   Starts the 480MHz PLL of the USB units.
 * @details The reference is the HSE clock, of 20, 24, 25 or 32MHz. Nothing is
 *          done if the PLL is already on.
 * @note    The PLL can have several users, it is never stopped.
 *
 * @return              The operation status.
 * @retval false        if the PLL is stable.
 * @retval true         if the HSE is not active, has another frequency or the
 *                      PLL did not start.
 *
 * @api
 */
bool ch32_usb_pll_enable(void) {
#if (CH32_HSE_ENABLED == TRUE) && (CH32_USBHSPLL_AVAILABLE == TRUE)
  const uint32_t refsel = CH32_HSECLK == 25000000U ? 0U :
                          CH32_HSECLK == 20000000U ? 1U :
                          CH32_HSECLK == 24000000U ? 2U : 3U;

  if ((RCC->CTLR & RCC_CTLR_HSERDY) == 0U) {
    return true;
  }
  if ((RCC->CTLR & RCC_CTLR_USBHS_PLLON) == 0U) {
    /* Source zero is the HSE.*/
    ch32SharedModify(&RCC->PLLCFGR2,
                     RCC_PLLCFGR2_USBHSPLLSRC_Msk |
                     RCC_PLLCFGR2_USBHSPLL_REFSEL_Msk |
                     RCC_PLLCFGR2_USBHSPLL_IN_DIV_Msk,
                     refsel << RCC_PLLCFGR2_USBHSPLL_REFSEL_Pos);
    ch32SharedModify(&RCC->CTLR, 0U, RCC_CTLR_USBHS_PLLON);
  }

  return halRegWaitAllSet32X(&RCC->CTLR, RCC_CTLR_USBHS_PLLRDY,
                             CH32_CFG_OSCILLATORS_STARTUP_TIME, NULL);
#else
  return true;
#endif
}

/**
 * @brief   Starts the 48MHz clock of the USBFS unit, from the 480MHz PLL.
 *
 * @return              The operation status.
 * @retval false        if the clock is stable.
 * @retval true         if the PLL did not start.
 *
 * @api
 */
bool ch32_usbfs_clock_enable(void) {

  if (ch32_usb_pll_enable()) {
    return true;
  }

  /* Division by 10.*/
  ch32SharedModify(&RCC->CFGR2, RCC_CFGR2_USBFSDIV_Msk,
                   RCC_CFGR2_USBFSSRC | (7U << RCC_CFGR2_USBFSDIV_Pos));

  return false;
}

/**
 * @brief   Starts the clocks of the USBHS unit: the 480MHz PLL and the clock
 *          of its PHY interface.
 *
 * @return              The operation status.
 * @retval false        if the PLL is stable.
 * @retval true         if the PLL did not start.
 *
 * @api
 */
bool ch32_usbhs_pll_enable(void) {

  if (ch32_usb_pll_enable()) {
    return true;
  }
  ch32SharedModify(&RCC->CFGR0, 0U, RCC_CFGR0_UTMION);

  return false;
}

/**
 * @brief   Stops the clock of the PHY interface of the USBHS unit.
 * @note    The PLL is left on, it can have other users.
 *
 * @api
 */
void ch32_usbhs_pll_disable(void) {

  ch32SharedModify(&RCC->CFGR0, RCC_CFGR0_UTMION, 0U);
}

/**
 * @brief   Selects SYSCLK as the clock of an I2S unit.
 *
 * @param[in] unit      I2S unit number, 2 or 3
 * @return              The operation status.
 * @retval false        always, SYSCLK is already running.
 *
 * @special
 */
bool ch32_i2s_clock_enable(unsigned unit) {

  ch32SharedModify(&RCC->CFGR2,
                   (unit == 2U) ? RCC_CFGR2_I2S2SRC : RCC_CFGR2_I2S3SRC, 0U);

  return false;
}

/**
 * @brief   Releases the clock of an I2S unit.
 * @note    Nothing to do, SYSCLK is never stopped.
 *
 * @param[in] unit      I2S unit number, 2 or 3
 *
 * @special
 */
void ch32_i2s_clock_disable(unsigned unit) {

  (void)unit;
}

/** @} */
