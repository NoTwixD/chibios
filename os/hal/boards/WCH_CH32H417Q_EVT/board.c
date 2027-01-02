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

#include "hal.h"

/*===========================================================================*/
/* Driver local definitions.                                                 */
/*===========================================================================*/

/*===========================================================================*/
/* Driver exported variables.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local variables and types.                                         */
/*===========================================================================*/

/*===========================================================================*/
/* Driver local functions.                                                   */
/*===========================================================================*/

#if (CH32_NO_INIT == FALSE) || defined(__DOXYGEN__)
/**
 * @brief   Initial setup of the pads used by the board.
 * @note    Done by the image that sets the clocks, for both the cores.
 */
static void ch32_gpio_init(void) {

  /* Enabling GPIO-related clocks.*/
  rccEnableGPIO(true);

  palSetLine(LINE_LED1);
  palSetLine(LINE_LED2);
  palSetLineMode(LINE_LED1, PAL_MODE_OUTPUT_PUSHPULL);
  palSetLineMode(LINE_LED2, PAL_MODE_OUTPUT_PUSHPULL);
  palSetLineMode(LINE_USART1_TX, PAL_MODE_ALTERNATE(7U));
  palSetLineMode(LINE_USART1_RX, PAL_MODE_INPUT_PULLUP |
                                 PAL_CH32_ALTERNATE(7U));
}
#endif

/*===========================================================================*/
/* Driver interrupt handlers.                                                */
/*===========================================================================*/

/*===========================================================================*/
/* Driver exported functions.                                                */
/*===========================================================================*/

/**
 * @brief   Early initialization code.
 * @details GPIO ports and system clocks are initialized before everything
 *          else.
 * @note    Called before the DATA and BSS segments are initialized.
 */
void __early_init(void) {

  /* A core started again alone could still hold some semaphores, the changes of
     the shared registers need one of them.*/
  hsemReleaseAllX();

#if CH32_NO_INIT == FALSE
  ch32_gpio_init();
#endif
  ch32_clock_init();
}

/**
 * @brief   Board-specific initialization code.
 * @note    You can add your board-specific code here.
 */
void boardInit(void) {

}
