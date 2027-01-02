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
 * Ethernet test on a live network with a DHCP server. The test broadcasts a
 * DHCP discover and waits for an offer, this covers the link, both the
 * directions of the driver and the threads synchronization. The offer is not
 * requested, so nothing is left configured on the server.
 */

/* Frames sent before giving up and time given to the server for each one.*/
#define ETH_TEST_ATTEMPTS                   5U
#define ETH_TEST_OFFER_TIME                 TIME_MS2I(3000)

#define ETH_TEST_PASSED                     0x13579BDFU
#define ETH_TEST_FAILED                     0x2468ACE0U

/* Offsets in the frames, an IPv4 header without options is assumed.*/
#define ETH_HDR_SOURCE                      6U
#define ETH_HDR_TYPE                        12U
#define IP_HDR                              14U
#define UDP_HDR                             34U
#define DHCP_HDR                            42U
#define DHCP_XID                            (DHCP_HDR + 4U)
#define DHCP_FLAGS                          (DHCP_HDR + 10U)
#define DHCP_YIADDR                         (DHCP_HDR + 16U)
#define DHCP_CHADDR                         (DHCP_HDR + 28U)
#define DHCP_OPTIONS                        (DHCP_HDR + 236U)

/* Size of a discover, the minimum size of a BOOTP message is 300 bytes.*/
#define DISCOVER_SIZE                       (DHCP_HDR + 300U)

/* Results, meant to be read using a debugger.*/
volatile uint32_t eth_test_result;
volatile uint32_t eth_test_sent;
volatile uint32_t eth_test_received;
volatile uint32_t eth_test_address;

static uint8_t txframe[DISCOVER_SIZE];
static uint8_t rxframe[1536];

static const uint8_t xid[4] = {0x43U, 0x48U, 0x07U, 0x01U};

static void put16(uint8_t *p, uint32_t value) {

  p[0] = (uint8_t)(value >> 8);
  p[1] = (uint8_t)value;
}

static void prepare_discover(const uint8_t *mac) {
  static const uint8_t options[] = {
    0x63U, 0x82U, 0x53U, 0x63U,             /* Magic cookie.                */
    53U, 1U, 1U,                            /* Message type, discover.      */
    255U                                    /* End.                         */
  };
  uint32_t sum;
  unsigned i;

  memset(txframe, 0, sizeof txframe);

  /* Ethernet header, broadcast.*/
  memset(txframe, 0xFF, 6U);
  memcpy(&txframe[ETH_HDR_SOURCE], mac, 6U);
  put16(&txframe[ETH_HDR_TYPE], 0x0800U);

  /* IPv4 header, from 0.0.0.0 to 255.255.255.255.*/
  txframe[IP_HDR] = 0x45U;
  put16(&txframe[IP_HDR + 2U], DISCOVER_SIZE - IP_HDR);
  txframe[IP_HDR + 8U] = 64U;
  txframe[IP_HDR + 9U] = 17U;
  memset(&txframe[IP_HDR + 16U], 0xFF, 4U);
  sum = 0U;
  for (i = IP_HDR; i < UDP_HDR; i += 2U) {
    sum += ((uint32_t)txframe[i] << 8) | txframe[i + 1U];
  }
  sum = (sum & 0xFFFFU) + (sum >> 16);
  put16(&txframe[IP_HDR + 10U], ~sum);

  /* UDP header, the checksum is optional and is left to zero.*/
  put16(&txframe[UDP_HDR], 68U);
  put16(&txframe[UDP_HDR + 2U], 67U);
  put16(&txframe[UDP_HDR + 4U], DISCOVER_SIZE - UDP_HDR);

  /* DHCP message, the answer is requested as a broadcast.*/
  txframe[DHCP_HDR]      = 1U;
  txframe[DHCP_HDR + 1U] = 1U;
  txframe[DHCP_HDR + 2U] = 6U;
  memcpy(&txframe[DHCP_XID], xid, sizeof xid);
  txframe[DHCP_FLAGS]    = 0x80U;
  memcpy(&txframe[DHCP_CHADDR], mac, 6U);
  memcpy(&txframe[DHCP_OPTIONS], options, sizeof options);
}

static bool is_offer(const uint8_t *fp, size_t n, const uint8_t *mac) {

  return (n > DHCP_OPTIONS) &&
         (fp[ETH_HDR_TYPE] == 0x08U) && (fp[ETH_HDR_TYPE + 1U] == 0x00U) &&
         (fp[IP_HDR] == 0x45U) && (fp[IP_HDR + 9U] == 17U) &&
         (fp[UDP_HDR + 2U] == 0U) && (fp[UDP_HDR + 3U] == 68U) &&
         (fp[DHCP_HDR] == 2U) &&
         (memcmp(&fp[DHCP_XID], xid, sizeof xid) == 0) &&
         (memcmp(&fp[DHCP_CHADDR], mac, 6U) == 0);
}

static bool send_discover(void) {
  eth_transmit_handle_t txh;
  size_t n;

  txh = ethWaitTransmitHandle(&PORTAB_ETH1, TIME_MS2I(500));
  if (txh == (eth_transmit_handle_t)0U) {
    return false;
  }
  n = ethWriteTransmitHandleX(&PORTAB_ETH1, txh, txframe, sizeof txframe);
  if (ethReleaseTransmitHandleX(&PORTAB_ETH1, txh) || (n != sizeof txframe)) {
    return false;
  }
  eth_test_sent++;

  return true;
}

static bool wait_offer(const uint8_t *mac) {
  systime_t start = chVTGetSystemTime();

  while (chVTTimeElapsedSinceX(start) < ETH_TEST_OFFER_TIME) {
    eth_receive_handle_t rxh;
    size_t n;

    rxh = ethWaitReceiveHandle(&PORTAB_ETH1, TIME_MS2I(100));
    if (rxh == (eth_receive_handle_t)0U) {
      continue;
    }
    n = ethReadReceiveHandleX(&PORTAB_ETH1, rxh, rxframe, sizeof rxframe);
    (void)ethReleaseReceiveHandleX(&PORTAB_ETH1, rxh);
    eth_test_received++;

    if (is_offer(rxframe, n, mac)) {
      const uint8_t *ap = &rxframe[DHCP_YIADDR];

      eth_test_address = ((uint32_t)ap[0] << 24) | ((uint32_t)ap[1] << 16) |
                         ((uint32_t)ap[2] << 8)  | (uint32_t)ap[3];
      return true;
    }
  }

  return false;
}

static bool eth_test(void) {
  unsigned i;

  if (drvStart(&PORTAB_ETH1, &portab_ethcfg) != HAL_RET_SUCCESS) {
    return false;
  }

  /* The cable can be connected at any time.*/
  while (!ethPollLinkStatusX(&PORTAB_ETH1)) {
    chThdSleepMilliseconds(100);
  }

  prepare_discover(portab_ethcfg.mac_address);
  for (i = 0U; i < ETH_TEST_ATTEMPTS; i++) {
    if (!send_discover()) {
      return false;
    }
    if (wait_offer(portab_ethcfg.mac_address)) {
      return true;
    }
  }

  return false;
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
  if (eth_test()) {
    eth_test_result = ETH_TEST_PASSED;
    period = 500U;
  }
  else {
    eth_test_result = ETH_TEST_FAILED;
    period = 100U;
  }
  drvStop(&PORTAB_ETH1);

  while (true) {
    palToggleLine(PORTAB_LINE_LED1);
    chThdSleepMilliseconds(period);
  }
}
