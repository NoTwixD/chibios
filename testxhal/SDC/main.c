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

#include <string.h>

#include "ch.h"
#include "hal.h"

#include "portab.h"

/*
 * SD card test. The content of the card does not change: the test reads the
 * last blocks of the card, writes them back with the same data and compares.
 * A loss of power during the write can still damage these blocks.
 */

#define SDC_TEST_BLOCK_SIZE                 512U
#define SDC_TEST_BLOCKS                     8U
#define SDC_TEST_SIZE                       (SDC_TEST_BLOCKS *              \
                                             SDC_TEST_BLOCK_SIZE)
#define SDC_TEST_LOOPS                      20U

#define SDC_TEST_PASSED                     0x13579BDFU
#define SDC_TEST_FAILED                     0x2468ACE0U

/* Results, meant to be read using a debugger. The stage is the last check
   done, it is the failed one if the test failed.*/
volatile uint32_t sdc_test_result;
volatile uint32_t sdc_test_stage;
volatile uint32_t sdc_test_blocks;
volatile uint32_t sdc_test_loops;
volatile uint32_t sdc_test_errors;

/* One byte more for the transfers with an unaligned buffer.*/
CC_ALIGN_DATA(4) static uint8_t buf1[SDC_TEST_SIZE];
CC_ALIGN_DATA(4) static uint8_t buf2[SDC_TEST_SIZE + 1U];

/*
 * Reads all the blocks, n of them in each transfer, and compares them with the
 * first copy.
 */
static bool sdc_test_compare(uint32_t first, uint32_t n, uint8_t *buf) {
  uint32_t i;

  sdc_test_stage++;
  memset(buf, 0x55, sizeof buf1);
  for (i = 0U; i < SDC_TEST_BLOCKS; i += n) {
    if (sdcRead(&PORTAB_SDC1, first + i, &buf[i * SDC_TEST_BLOCK_SIZE], n)) {
      return false;
    }
  }

  return memcmp(buf1, buf, sizeof buf1) == 0;
}

/*
 * Writes the first copy back, n blocks in each transfer.
 */
static bool sdc_test_write(uint32_t first, uint32_t n, const uint8_t *buf) {
  uint32_t i;

  sdc_test_stage++;
  for (i = 0U; i < SDC_TEST_BLOCKS; i += n) {
    if (sdcWrite(&PORTAB_SDC1, first + i, &buf[i * SDC_TEST_BLOCK_SIZE], n)) {
      return false;
    }
  }

  return !sdcSync(&PORTAB_SDC1);
}

static bool sdc_test_card(void) {
  hal_blk_info_t info;
  uint32_t first, i;

  sdc_test_stage = 1U;
  if (sdcConnect(&PORTAB_SDC1)) {
    return false;
  }

  sdc_test_stage++;
  if (sdcGetInfo(&PORTAB_SDC1, &info) ||
      (info.blk_size != SDC_TEST_BLOCK_SIZE) ||
      (info.blk_num < SDC_TEST_BLOCKS)) {
    return false;
  }
  sdc_test_blocks = info.blk_num;
  first = info.blk_num - SDC_TEST_BLOCKS;

  sdc_test_stage++;
  if (sdcRead(&PORTAB_SDC1, first, buf1, SDC_TEST_BLOCKS)) {
    return false;
  }

  for (i = 0U; i < SDC_TEST_LOOPS; i++) {
    sdc_test_stage = 3U;

    /* Single and multiple blocks, aligned and not aligned.*/
    if (!sdc_test_compare(first, 1U, buf2) ||
        !sdc_test_compare(first, SDC_TEST_BLOCKS, buf2) ||
        !sdc_test_compare(first, SDC_TEST_BLOCKS, buf2 + 1)) {
      return false;
    }

    /* The last compare left a copy of the data in the unaligned buffer.*/
    if (!sdc_test_write(first, 1U, buf1) ||
        !sdc_test_compare(first, SDC_TEST_BLOCKS, buf2 + 1) ||
        !sdc_test_write(first, SDC_TEST_BLOCKS, buf2 + 1) ||
        !sdc_test_compare(first, SDC_TEST_BLOCKS, buf2)) {
      return false;
    }
    sdc_test_loops++;
  }

  sdc_test_stage++;

  return !sdcDisconnect(&PORTAB_SDC1);
}

static bool sdc_test(void) {
  bool passed;

  if (drvStart(&PORTAB_SDC1, NULL) != HAL_RET_SUCCESS) {
    return false;
  }

  passed = sdc_test_card();
  sdc_test_errors = (uint32_t)sdcGetErrorsX(&PORTAB_SDC1);
  drvStop(&PORTAB_SDC1);

  return passed;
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
  if (sdc_test()) {
    sdc_test_result = SDC_TEST_PASSED;
    period = 500U;
  }
  else {
    sdc_test_result = SDC_TEST_FAILED;
    period = 100U;
  }

  while (true) {
    palToggleLine(PORTAB_LINE_LED1);
    chThdSleepMilliseconds(period);
  }
}
