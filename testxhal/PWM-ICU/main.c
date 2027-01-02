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

#include "ch.h"
#include "hal.h"

#include "portab.h"

/*
 * PWM and ICU test, the PWM output has to be connected to the ICU input. The
 * ICU measures pulses of several widths and two periods, with both the input
 * polarities, then it has to report an overflow when the signal stops. Both
 * the timers count at 1MHz, the values are in microseconds.
 */

#define TIM_TEST_PASSED                     0x13579BDFU
#define TIM_TEST_FAILED                     0x2468ACE0U

/* Results, meant to be read using a debugger. The stage is the last check
   done, it is the failed one if the test failed.*/
volatile uint32_t tim_test_result;
volatile uint32_t tim_test_stage;
volatile uint32_t tim_test_width;
volatile uint32_t tim_test_period;

static volatile uint32_t pwm_periods, pwm_matches;
static volatile uint32_t icu_widths, icu_periods, icu_overflows;

static void pwm_cb(void *ip) {
  pwm_events_t events = pwmGetAndClearEventsX(ip, PWM_EVENT_ALL);

  if ((events & PWM_EVENT_PERIOD) != 0U) {
    pwm_periods++;
  }
  if ((events & PWM_EVENT_CHANNEL(PORTAB_PWM1_CHANNEL)) != 0U) {
    pwm_matches++;
  }
}

static void icu_cb(void *ip) {
  icu_events_t events = icuGetAndClearEventsX(ip, ICU_EVENT_ALL);

  if ((events & ICU_EVENT_WIDTH) != 0U) {
    icu_widths++;
  }
  if ((events & ICU_EVENT_PERIOD) != 0U) {
    icu_periods++;
  }
  if ((events & ICU_EVENT_OVERFLOW) != 0U) {
    icu_overflows++;
  }
}

/* One count of difference is allowed, the timers are not synchronized.*/
static bool is_near(uint32_t a, uint32_t b) {

  return (a + 1U >= b) && (a <= b + 1U);
}

static bool check_signal(uint32_t width, uint32_t period) {

  /* More than two of the longest periods for the new values.*/
  chThdSleepMilliseconds(10);
  tim_test_stage++;
  tim_test_width  = (uint32_t)icuGetWidthX(&PORTAB_ICU1);
  tim_test_period = (uint32_t)icuGetPeriodX(&PORTAB_ICU1);

  return is_near(tim_test_width, width) && is_near(tim_test_period, period);
}

static bool tim_test_polarity(const hal_icu_config_t *icucfgp, bool inverted) {
  static const pwmcnt_t widths[] = {250U, 1U, 999U, 600U};
  uint32_t period = (uint32_t)portab_pwmcfg1.period;
  unsigned i;

  pwm_periods   = 0U;
  pwm_matches   = 0U;
  icu_widths    = 0U;
  icu_periods   = 0U;
  icu_overflows = 0U;

  tim_test_stage++;
  if ((drvStart(&PORTAB_PWM1, &portab_pwmcfg1) != HAL_RET_SUCCESS) ||
      (drvStart(&PORTAB_ICU1, icucfgp) != HAL_RET_SUCCESS)) {
    return false;
  }
  drvSetCallbackX(&PORTAB_PWM1, pwm_cb);
  drvSetCallbackX(&PORTAB_ICU1, icu_cb);
  pwmEnableChannel(&PORTAB_PWM1, PORTAB_PWM1_CHANNEL, widths[0]);
  icuStartCapture(&PORTAB_ICU1);

  for (i = 0U; i < sizeof widths / sizeof widths[0]; i++) {
    uint32_t width = (uint32_t)widths[i];

    pwmEnableChannel(&PORTAB_PWM1, PORTAB_PWM1_CHANNEL, widths[i]);
    if (!check_signal(inverted ? period - width : width, period)) {
      return false;
    }
  }

  /* The width stays at the last value when the period changes.*/
  period *= 2U;
  pwmChangePeriod(&PORTAB_PWM1, (pwmcnt_t)period);
  if (!check_signal(inverted ? period - 600U : 600U, period)) {
    return false;
  }

  /* All the events must be there, the overflow only without a signal.*/
  tim_test_stage++;
  if ((pwm_periods < 20U) || (pwm_matches < 20U) || (icu_widths < 20U) ||
      (icu_periods < 20U) || (icu_overflows != 0U)) {
    return false;
  }

  tim_test_stage++;
  pwmDisableChannel(&PORTAB_PWM1, PORTAB_PWM1_CHANNEL);
  chThdSleepMilliseconds(100);
  if (icu_overflows == 0U) {
    return false;
  }

  icuStopCapture(&PORTAB_ICU1);
  drvStop(&PORTAB_ICU1);
  drvStop(&PORTAB_PWM1);

  return true;
}

static bool tim_test(void) {

  return tim_test_polarity(&portab_icucfg1, false) &&
         tim_test_polarity(&portab_icucfg2, true);
}

/*
 * Application entry point.
 */
int main(void) {
  unsigned period;

  /*
   * System initializations.
   * - HAL initialization, this also initializes the configured device drivers
   *   and performs the board-specific initializations.
   * - Kernel initialization, the main() function becomes a thread and the
   *   RTOS is active.
   */
  halInit();
  chSysInit();

  /*
   * Board-dependent setup code.
   */
  portab_setup();

  /*
   * The LED is on while the test runs, then it blinks slowly if the test
   * passed and fast if it failed.
   */
  palWriteLine(PORTAB_LINE_LED1, PORTAB_LED_ON);
  if (tim_test()) {
    tim_test_result = TIM_TEST_PASSED;
    period = 500U;
  }
  else {
    tim_test_result = TIM_TEST_FAILED;
    period = 100U;
  }

  while (true) {
    palToggleLine(PORTAB_LINE_LED1);
    chThdSleepMilliseconds(period);
  }
}
