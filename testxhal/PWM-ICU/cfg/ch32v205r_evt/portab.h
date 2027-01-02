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

#ifndef PORTAB_H
#define PORTAB_H

/* The LED line of the board file. On the EVT board the LEDs are on a header
   and have to be wired to it.*/
#define PORTAB_LINE_LED1                    LINE_LED1
#define PORTAB_LED_OFF                      PAL_HIGH
#define PORTAB_LED_ON                       PAL_LOW

/* TIM1 channel 1 on PA8 has to be connected to TIM3 channel 1 on PA6.*/
#define PORTAB_PWM1                         PWMD1
#define PORTAB_PWM1_CHANNEL                 0U
#define PORTAB_ICU1                         ICUD3

#ifdef __cplusplus
extern "C" {
#endif
  extern const hal_pwm_config_t portab_pwmcfg1;
  extern const hal_icu_config_t portab_icucfg1;
  extern const hal_icu_config_t portab_icucfg2;
  void portab_setup(void);
#ifdef __cplusplus
}
#endif

#endif /* PORTAB_H */
