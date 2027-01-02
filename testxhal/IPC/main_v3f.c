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

/*
 * CH32H417 test of the communication between the cores, V3F part: NIL. This
 * core starts first, it sets the clocks, prepares the shared memory and starts
 * the V5F, which directs the test.
 */

#include "common.h"

/* Address of the image of the V5F, see CH32H417_V5F.ld.*/
#define V5F_IMAGE                   0x00010000U

struct shared shared __attribute__((section(".ipc")));

static ipcq_end_t rx[3], tx[3];
volatile uint32_t pad_events;
static uint32_t early_state;
static volatile uint32_t stream_request, drain_request, flags_seen;

/* The V5F prints the reason, it can read the flash of this image.*/
void test_halt_hook(const char *reason) {

  shared.halted = reason;
}

static void flags_cb(uint32_t flags) {

  flags_seen |= flags;
}

/* The ADC belongs to this core. The data of this image are in the shared SRAM,
   the DMA can write them.*/
static const adc_conversion_groups_t adcgroups = {
  .grpsnum = 1U,
  .grps = {
    {   /* Temperature sensor and reference.*/
      .num_channels = 2U,
      .samptr1      = (ADC_SMPR_SMP_239P5 << 18) | (ADC_SMPR_SMP_239P5 << 21),
      .aux          = 0U, .wdhtr = 0xFFFU, .wdltr = 0U,
      .rsqr3        = ADC_CHANNEL_SENSOR | (ADC_CHANNEL_VREFINT << 5)
    }
  }
};

/* Mean values: temperature sensor in the upper half, reference in the lower
   one, all ones after an error.*/
static uint32_t adc_read(void) {
  static const hal_adc_config_t adccfg = {.grps = &adcgroups, .tsvrefe = true};
  static adcsample_t samples[32] __attribute__((aligned(32)));
  uint32_t i, sum[2] = {0U, 0U};
  msg_t msg;

  if (drvStart(&ADCD1, &adccfg) != HAL_RET_SUCCESS) {
    return 0xFFFFFFFFU;
  }
  chThdSleepMilliseconds(2);
  msg = adcConvert(&ADCD1, 0U, samples, 16U);
  drvStop(&ADCD1);
  if (msg != MSG_OK) {
    return 0xFFFFFFFFU;
  }
  __asm__ volatile ("fence" : : : "memory");
  for (i = 0U; i < 32U; i++) {
    sum[i & 1U] += samples[i];
  }

  return ((sum[0] / 16U) << 16) | (sum[1] / 16U);
}

/* Changes the variable until the other core stops, the answer is the time by the
   system tick, in microseconds: ticks are lost if the interrupts are masked for
   too long.*/
static uint32_t shared_changes(void) {
  systime_t ticks = chVTGetSystemTimeX();

  while (shared.counter == 0U) {
    hsemSharedModify(&shared.bits, 0U, 1U);
  }
  return chTimeDiffX(ticks, chVTGetSystemTimeX()) *
         (1000000U / CH_CFG_ST_FREQUENCY);
}

/* Starts the communication, then the V5F.*/
static void start(void) {
  uint32_t i;

  hsemInit();
  for (i = 0U; i < 3U; i++) {
    ipcqSenderObjectInit(&tx[i], i, shared.to_v5f[i]);
    ipcqReceiverObjectInit(&rx[i], i, shared.to_v3f[i]);
  }
  ipcStart(FLAGS_CHANNEL, flags_cb);
  ipcqInit();

  QINGKE_PFIC(0x724U) = V5F_IMAGE;              /* WAKEIP1, start address.*/
  __asm__ volatile ("fence iorw, iorw" : : : "memory");
  QINGKE_PFIC(QINGKE_PFIC_SCTLR) |= 1U << 5;    /* SETEVENT.*/
}

/* Answers the commands. It has the highest priority: the others run after it
   has started the communication.*/
static THD_WORKING_AREA(waCommands, 512);
static THD_FUNCTION(Commands, arg) {
  testmsg_t m;

  (void)arg;
  start();
  while (true) {
    (void)ipcqReceiveTimeout(&rx[0], &m, TIME_INFINITE);
    if (m.sum != msg_sum(&m)) {
      m.type = 0U;
    }
    switch (m.type) {
    case MSG_STREAM:
      stream_request = m.data;
      continue;
    case MSG_DRAIN:
      drain_request = 1U;
      continue;
    case MSG_LOCKED:
      count(m.data, true);
      break;
    case MSG_UNLOCKED:
      count(m.data, false);
      break;
    case MSG_FLAGS:
      m.data = flags_seen;
      break;
    case MSG_ADC:
      m.data = adc_read();
      break;
    case MSG_HOLD:
      m.data = (uint32_t)hsemLockTimeout(LOCK_HELD, TIME_S2I(1));
      break;
    case MSG_RELEASE:
      chThdSleepMilliseconds(m.data);
      hsemUnlock(LOCK_HELD);
      break;
    case MSG_STATE:
      m.data = early_state;
      break;
    case MSG_PADS:
      m.data = pad_toggle(PAL_LINE(GPIOA, 6U));
      break;
    case MSG_SHARED:
      m.data = shared_changes();
      break;
    default:
      break;
    }
    msg_make(&m, m.type, m.seq, m.data);
    (void)ipcqSendTimeout(&tx[0], &m, TIME_INFINITE);
  }
}

/* Sends a stream of messages on request and checks the stream of the V5F, in
   turns: several senders, each one in order. A message of type MSG_REPORT asks
   for the result.*/
static THD_WORKING_AREA(waStreams, 512);
static THD_FUNCTION(Streams, arg) {
  uint32_t next[SENDERS] = {0U}, bad = 0U, got = 0U, i = 0U, n = 0U;
  testmsg_t m;

  (void)arg;
  while (true) {
    if (stream_request != 0U) {
      n = stream_request;
      stream_request = 0U;
      i = 0U;
    }
    if (i < n) {
      msg_make(&m, MSG_ECHO, i, i ^ 0x5A5A5A5AU);
      if (ipcqSendTimeout(&tx[1], &m, TIME_IMMEDIATE) == MSG_OK) {
        i++;
      }
    }

    /* It only waits when there is nothing to send.*/
    if (ipcqReceiveTimeout(&rx[1], &m, (i < n) ? TIME_IMMEDIATE :
                                                 TIME_MS2I(1)) != MSG_OK) {
      continue;
    }
    if (m.sum != msg_sum(&m)) {
      bad++;
    }
    else if (m.type == MSG_REPORT) {
      msg_make(&m, MSG_REPORT, got, bad);
      (void)ipcqSendTimeout(&tx[2], &m, TIME_INFINITE);
      got = bad = 0U;
      next[0] = next[1] = 0U;
    }
    else if ((m.data >= SENDERS) || (m.seq != next[m.data])) {
      bad++;
    }
    else {
      next[m.data]++;
      got++;
    }
  }
}

/* Reads the queue 2 only after a request: it stays full until then.*/
static THD_WORKING_AREA(waDrain, 512);
static THD_FUNCTION(Drain, arg) {
  testmsg_t m;
  uint32_t n;

  (void)arg;
  while (true) {
    while (drain_request == 0U) {
      chThdSleepMilliseconds(1);
    }
    drain_request = 0U;
    chThdSleepMilliseconds(20);
    n = 0U;
    while (ipcqReceiveTimeout(&rx[2], &m, TIME_MS2I(50)) == MSG_OK) {
      n++;
    }
    msg_make(&m, MSG_DRAIN, 0U, n);
    (void)ipcqSendTimeout(&tx[0], &m, TIME_INFINITE);
  }
}

THD_TABLE_BEGIN
  THD_TABLE_THREAD(0, "commands", waCommands, Commands, NULL)
  THD_TABLE_THREAD(1, "drain",    waDrain,    Drain,    NULL)
  THD_TABLE_THREAD(2, "streams",  waStreams,  Streams,  NULL)
THD_TABLE_END

int main(void) {
  uint32_t i;

  halInit();

  /* The other core is not running yet.*/
  ipcReset();
  shared.counter = 0U;
  shared.halted  = NULL;
  for (i = 0U; i < 3U; i++) {
    ipcqFormat(shared.to_v5f[i], sizeof (testmsg_t), QUEUE_DEPTH);
    ipcqFormat(shared.to_v3f[i], sizeof (testmsg_t), QUEUE_DEPTH);
  }

  /* An initialization before the kernel must leave the interrupts masked.*/
  {
    uint32_t before, after;

    __asm__ volatile ("csrr %0, mstatus" : "=r" (before));
    ipcqSenderObjectInit(&tx[2], 2U, shared.to_v5f[2]);
    __asm__ volatile ("csrr %0, mstatus" : "=r" (after));
    __asm__ volatile ("csrci mstatus, 8");
    early_state = (before & 8U) | ((after & 8U) << 1);
  }

  chSysInit();

  while (true) {
  }
}
