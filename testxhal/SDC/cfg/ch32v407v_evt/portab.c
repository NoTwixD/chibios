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

#include "portab.h"

/* The card has to be inserted before the reset, there is no switch on the
   board.*/
bool sdc_lld_is_card_inserted(hal_sdc_driver_c *sdcp) {

  (void)sdcp;

  return true;
}

bool sdc_lld_is_write_protected(hal_sdc_driver_c *sdcp) {

  (void)sdcp;

  return false;
}

void portab_setup(void) {

  /* CMD and the data lines need external pull-up resistors, the pads have no
     pull-ups as alternate outputs.*/
  palSetPadMode(GPIOC, 8U, PAL_MODE_ALTERNATE_PUSHPULL);    /* SDIO D0.     */
  palSetPadMode(GPIOC, 9U, PAL_MODE_ALTERNATE_PUSHPULL);    /* SDIO D1.     */
  palSetPadMode(GPIOC, 10U, PAL_MODE_ALTERNATE_PUSHPULL);   /* SDIO D2.     */
  palSetPadMode(GPIOC, 11U, PAL_MODE_ALTERNATE_PUSHPULL);   /* SDIO D3.     */
  palSetPadMode(GPIOC, 12U, PAL_MODE_ALTERNATE_PUSHPULL);   /* SDIO CK.     */
  palSetPadMode(GPIOD, 2U, PAL_MODE_ALTERNATE_PUSHPULL);    /* SDIO CMD.    */
}
