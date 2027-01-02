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

#ifndef BOARD_H
#define BOARD_H

/*===========================================================================*/
/* Driver constants.                                                         */
/*===========================================================================*/

/*
 * Setup for the WCH CH32H417 evaluation board CH32H417QEU6-R0-1v1.
 */

/*
 * Board identifier.
 */
#define BOARD_WCH_CH32H417Q_EVT
#define BOARD_NAME                  "WCH CH32H417Q EVT"

/*
 * Board frequencies, 25MHz and 32.768kHz crystals.
 */
#define CH32_LSECLK                 32768U
#define CH32_HSECLK                 25000000U

/*
 * MCU type, as defined in the hal_lld.h file.
 */
#define CH32H417QE

/*
 * IO pins assignments.
 * The LEDs are lit by a low level and need jumper wires to header P8.
 * USART1 goes to the serial port of the on-board WCH-Link.
 */
#define GPIOB_USART1_TX             6U
#define GPIOB_USART1_RX             7U
#define GPIOB_SWCLK                 8U
#define GPIOB_SWDIO                 9U
#define GPIOE_LED1                  2U
#define GPIOE_LED2                  3U

/*
 * IO lines assignments.
 */
#define LINE_LED1                   PAL_LINE(GPIOE, GPIOE_LED1)
#define LINE_LED2                   PAL_LINE(GPIOE, GPIOE_LED2)

/*
 * I/O ports initial setup, performed by the core that owns the clock tree.
 * The pads not listed here are left as they are after a reset, floating
 * inputs.
 */
#define LINE_USART1_TX              PAL_LINE(GPIOB, GPIOB_USART1_TX)
#define LINE_USART1_RX              PAL_LINE(GPIOB, GPIOB_USART1_RX)

/*===========================================================================*/
/* External declarations.                                                    */
/*===========================================================================*/

#if !defined(_FROM_ASM_)
#ifdef __cplusplus
extern "C" {
#endif
  void boardInit(void);
#ifdef __cplusplus
}
#endif
#endif /* _FROM_ASM_ */

#endif /* BOARD_H */
