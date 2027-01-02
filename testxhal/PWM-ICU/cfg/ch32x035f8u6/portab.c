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

/* A period of 1ms, channel 1 only.*/
const hal_pwm_config_t portab_pwmcfg1 = {
  .frequency                   = 1000000U,
  .period                      = 1000U,
  .enabled_events              = PWM_EVENT_PERIOD | PWM_EVENT_CHANNEL(0),
  .channels                    = {
    {PWM_OUTPUT_ACTIVE_HIGH},
    {PWM_OUTPUT_DISABLED},
    {PWM_OUTPUT_DISABLED},
    {PWM_OUTPUT_DISABLED}
  },
  .ctlr2                       = 0U,
  .bdtr                        = 0U,
  .dmaintenr                   = 0U
};

/* The width is the time at high level.*/
const hal_icu_config_t portab_icucfg1 = {
  .mode                        = ICU_INPUT_ACTIVE_HIGH,
  .frequency                   = 1000000U,
  .enabled_events              = ICU_EVENT_ALL,
  .channel                     = ICU_CHANNEL_1,
  .dmaintenr                   = 0U,
  .atrlr                       = 0U
};

/* The width is the time at low level.*/
const hal_icu_config_t portab_icucfg2 = {
  .mode                        = ICU_INPUT_ACTIVE_LOW,
  .frequency                   = 1000000U,
  .enabled_events              = ICU_EVENT_ALL,
  .channel                     = ICU_CHANNEL_1,
  .dmaintenr                   = 0U,
  .atrlr                       = 0U
};

void portab_setup(void) {

  palSetLine(PORTAB_LINE_LED1);
  palSetLineMode(PORTAB_LINE_LED1, PAL_MODE_OUTPUT_PUSHPULL);

  palSetPadMode(GPIOA, 0U, PAL_MODE_ALTERNATE_PUSHPULL);    /* TIM2 CH1.    */
  palSetPadMode(GPIOA, 6U, PAL_MODE_INPUT_PULLDOWN);        /* TIM3 CH1.    */
}
