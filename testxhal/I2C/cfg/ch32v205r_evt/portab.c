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

/* Standard mode, all the devices support it.*/
const hal_i2c_config_t portab_i2ccfg = {
  .clock_speed                 = 100000U,
  .flags                       = 0U
};

void portab_setup(void) {

  palSetPadMode(GPIOB, 8U,
                PAL_MODE_ALTERNATE_OPENDRAIN(7U));          /* I2C1 SCL.    */
  palSetPadMode(GPIOB, 9U,
                PAL_MODE_ALTERNATE_OPENDRAIN(7U));          /* I2C1 SDA.    */
}
