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
 * I2C master test with any device that has a register pointer, for example an
 * EEPROM like the 24C02 or a sensor. The bus needs pull-up resistors. The test
 * looks for the devices by reading one byte from each address, this also
 * covers the missing acknowledge of the free addresses. Then, many times, it
 * sets the pointer of the first device to zero and reads 16 bytes with a
 * repeated start. The data must always be the same, so these registers should
 * not change by themselves. No data is written to the device.
 */

/* Addresses that are not reserved by the specification.*/
#define I2C_TEST_FIRST_ADDRESS              0x08U
#define I2C_TEST_LAST_ADDRESS               0x77U

#define I2C_TEST_SIZE                       16U
#define I2C_TEST_LOOPS                      100U
#define I2C_TEST_TIMEOUT                    TIME_MS2I(100)

#define I2C_TEST_PASSED                     0x13579BDFU
#define I2C_TEST_FAILED                     0x2468ACE0U

/* Results, meant to be read using a debugger. The stage is 1 for the start of
   the driver, 2 for the search, 3 if no device was found, 4 for the
   transfers.*/
volatile uint32_t i2c_test_result;
volatile uint32_t i2c_test_stage;
volatile uint32_t i2c_test_devices;
volatile uint32_t i2c_test_address;
volatile uint32_t i2c_test_loops;
volatile msg_t    i2c_test_msg;
volatile uint32_t i2c_test_errors;

static uint8_t rxbuf1[I2C_TEST_SIZE];
static uint8_t rxbuf2[I2C_TEST_SIZE];

/*
 * Reads from a device, after writing the register pointer if txbuf is not
 * NULL. The STOP condition of the previous transfer can still be on the bus,
 * the transfer is tried again in this case.
 */
static msg_t i2c_test_read(i2caddr_t address, const uint8_t *txbuf,
                           uint8_t *rxbuf, size_t n) {
  unsigned retries = 20U;
  msg_t msg;

  do {
    if (txbuf != NULL) {
      msg = i2cMasterTransmitTimeout(&PORTAB_I2C1, address, txbuf, 1U,
                                     rxbuf, n, I2C_TEST_TIMEOUT);
    }
    else {
      msg = i2cMasterReceiveTimeout(&PORTAB_I2C1, address, rxbuf, n,
                                    I2C_TEST_TIMEOUT);
    }
    if (msg != HAL_RET_HW_BUSY) {
      break;
    }
    chThdSleepMilliseconds(1);
  } while (--retries > 0U);
  i2c_test_msg    = msg;
  i2c_test_errors = (uint32_t)i2cGetErrorsX(&PORTAB_I2C1);

  return msg;
}

static bool i2c_test(void) {
  static const uint8_t pointer[1] = {0U};
  i2caddr_t address;
  uint32_t i;

  i2c_test_stage = 1U;
  if (drvStart(&PORTAB_I2C1, &portab_i2ccfg) != HAL_RET_SUCCESS) {
    return false;
  }

  /* A free address must give an acknowledge failure and nothing else.*/
  i2c_test_stage = 2U;
  for (address = I2C_TEST_FIRST_ADDRESS; address <= I2C_TEST_LAST_ADDRESS;
       address++) {
    if (i2c_test_read(address, NULL, rxbuf1, 1U) == MSG_OK) {
      if (i2c_test_devices == 0U) {
        i2c_test_address = (uint32_t)address;
      }
      i2c_test_devices++;
    }
    else if ((i2c_test_msg != MSG_RESET) ||
             (i2c_test_errors != I2C_ACK_FAILURE)) {
      return false;
    }
  }

  i2c_test_stage = 3U;
  if (i2c_test_devices == 0U) {
    return false;
  }

  i2c_test_stage = 4U;
  address = (i2caddr_t)i2c_test_address;
  if (i2c_test_read(address, pointer, rxbuf1, sizeof rxbuf1) != MSG_OK) {
    return false;
  }
  for (i = 0U; i < I2C_TEST_LOOPS; i++) {
    memset(rxbuf2, (int)i, sizeof rxbuf2);
    if ((i2c_test_read(address, pointer, rxbuf2, sizeof rxbuf2) != MSG_OK) ||
        (memcmp(rxbuf1, rxbuf2, sizeof rxbuf1) != 0)) {
      return false;
    }
    i2c_test_loops++;
  }
  drvStop(&PORTAB_I2C1);

  return true;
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
  if (i2c_test()) {
    i2c_test_result = I2C_TEST_PASSED;
    period = 500U;
  }
  else {
    i2c_test_result = I2C_TEST_FAILED;
    period = 100U;
  }

  while (true) {
    palToggleLine(PORTAB_LINE_LED1);
    chThdSleepMilliseconds(period);
  }
}
