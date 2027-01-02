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
 * CH32H417 test of the communication between the cores, V5F part: RT. It
 * directs the test and prints the results on the console, USART1 at 115200.
 */

#include "common.h"

#include "testlog.h"

volatile struct test_log test_log __attribute__((section(".noinit"), used));

struct shared shared __attribute__((section(".ipc")));

#if !defined(TEST_RUNS)
#define TEST_RUNS                   3U
#endif
#define ROUNDS                      10000U
#define STREAM                      100000U
#define COUNTS                      100000U

static ipcq_end_t rx[3], tx[3];
static uint32_t failures;
volatile uint32_t pad_events;

/*===========================================================================*/
/* Output.                                                                   */
/*===========================================================================*/

static void put(char c) {

  if (test_log.length < LOG_SIZE) {
    test_log.text[test_log.length++] = c;
  }
  while (sioIsTXFullX(&SIOD1)) {
  }
  sioPutX(&SIOD1, (uint_fast16_t)c);
}

static void print(const char *s) {

  while (*s != '\0') {
    put(*s++);
  }
}

static void print_u(uint32_t v) {
  char b[10];
  unsigned i = sizeof b;

  do {
    b[--i] = (char)('0' + (v % 10U));
    v /= 10U;
  } while (v > 0U);
  while (i < sizeof b) {
    put(b[i++]);
  }
}

static void val(const char *name, uint32_t v) {

  print(" ");
  print(name);
  print(" ");
  print_u(v);
}

static void verdict(bool ok) {

  if (!ok) {
    failures++;
  }
  print(ok ? " PASS\r\n" : " FAIL\r\n");
  if (shared.halted != NULL) {
    chSysHalt("V3F");
  }
}

void test_halt_hook(const char *reason) {

  print("\r\nV5F halted: ");
  print(reason);
  if (shared.halted != NULL) {
    print("\r\nV3F halted: ");
    print(shared.halted);
  }
  print("\r\n");
}

static bool near(uint32_t v, uint32_t ref, uint32_t tolerance) {

  return (v + tolerance >= ref) && (v <= ref + tolerance);
}

static uint32_t elapsed_us(uint32_t start) {

  return (chSysGetRealtimeCounterX() - start) / (CH32_HCLK / 1000000U);
}

/*===========================================================================*/
/* Checks.                                                                   */
/*===========================================================================*/

/* Command, then the answer with the same type.*/
static bool command(uint32_t type, uint32_t data, testmsg_t *mp) {

  msg_make(mp, type, 0U, data);
  if (ipcqSendTimeout(&tx[0], mp, TIME_S2I(1)) != MSG_OK) {
    return false;
  }
  return (ipcqReceiveTimeout(&rx[0], mp, TIME_S2I(20)) == MSG_OK) &&
         (mp->type == type) && (mp->sum == msg_sum(mp));
}

static void check_echo(void) {
  testmsg_t m;
  uint32_t i, t0, t, best = 0xFFFFFFFFU, worst = 0U, bad = 0U, start;

  start = chSysGetRealtimeCounterX();
  for (i = 0U; i < ROUNDS; i++) {
    msg_make(&m, MSG_ECHO, i, ~i);
    t0 = chSysGetRealtimeCounterX();
    if ((ipcqSendTimeout(&tx[0], &m, TIME_S2I(1)) != MSG_OK) ||
        (ipcqReceiveTimeout(&rx[0], &m, TIME_S2I(1)) != MSG_OK)) {
      bad++;
      break;
    }
    t = chSysGetRealtimeCounterX() - t0;
    if ((m.seq != i) || (m.data != ~i) || (m.sum != msg_sum(&m))) {
      bad++;
    }
    best  = (t < best) ? t : best;
    worst = (t > worst) ? t : worst;
  }
  print("echo:");
  val("rounds", i);
  val("bad", bad);
  val("average ns", (elapsed_us(start) * 10U) / (ROUNDS / 100U));
  val("best ns", best * 10U);
  val("worst ns", worst * 10U);
  verdict((bad == 0U) && (i == ROUNDS));
}

static THD_FUNCTION(sender, arg) {
  testmsg_t m;
  uint32_t i;

  for (i = 0U; i < (STREAM / SENDERS); i++) {
    msg_make(&m, MSG_ECHO, i, (uint32_t)arg);
    if (ipcqSendTimeout(&tx[1], &m, TIME_S2I(5)) != MSG_OK) {
      break;
    }
  }
}

static void check_streams(void) {
  static THD_WORKING_AREA(wa[SENDERS], 512);
  thread_t *tp[SENDERS];
  testmsg_t m;
  uint32_t i, start, us, bad = 0U;
  bool ok;

  msg_make(&m, MSG_STREAM, 0U, STREAM);
  (void)ipcqSendTimeout(&tx[0], &m, TIME_INFINITE);
  start = chSysGetRealtimeCounterX();
  for (i = 0U; i < SENDERS; i++) {
    tp[i] = chThdCreateStatic(wa[i], sizeof wa[i], NORMALPRIO, sender,
                              (void *)i);
  }
  for (i = 0U; i < STREAM; i++) {
    if (ipcqReceiveTimeout(&rx[1], &m, TIME_S2I(1)) != MSG_OK) {
      break;
    }
    if ((m.seq != i) || (m.data != (i ^ 0x5A5A5A5AU)) ||
        (m.sum != msg_sum(&m))) {
      bad++;
    }
  }
  for (uint32_t k = 0U; k < SENDERS; k++) {
    (void)chThdWait(tp[k]);
  }
  us = elapsed_us(start);
  msg_make(&m, MSG_REPORT, 0U, 0U);
  ok = (ipcqSendTimeout(&tx[1], &m, TIME_S2I(1)) == MSG_OK) &&
       (ipcqReceiveTimeout(&rx[2], &m, TIME_S2I(1)) == MSG_OK);
  print("streams both ways:");
  val("received", i);
  val("bad", bad);
  val("received by the V3F", m.seq);
  val("bad", m.data);
  val("messages/s", (2U * STREAM) / (us / 1000U) * 1000U);
  verdict(ok && (i == STREAM) && (bad == 0U) && (m.seq == STREAM) &&
          (m.data == 0U));
}

static void check_full(void) {
  testmsg_t m;
  uint32_t n = 0U, t0;
  msg_t msg;
  bool ok;

  msg_make(&m, MSG_ECHO, 0U, 0U);
  while (ipcqSendTimeout(&tx[2], &m, TIME_IMMEDIATE) == MSG_OK) {
    n++;
  }
  t0 = chSysGetRealtimeCounterX();
  msg = ipcqSendTimeout(&tx[2], &m, TIME_MS2I(50));
  t0 = elapsed_us(t0);
  print("full queue:");
  val("accepted", n);
  val("timeout after us", t0);
  ok = (n == QUEUE_DEPTH) && (msg == MSG_TIMEOUT) && (t0 > 45000U) &&
       (t0 < 60000U);

  /* Now a sender waits and the reader makes space.*/
  msg_make(&m, MSG_DRAIN, 0U, 0U);
  (void)ipcqSendTimeout(&tx[0], &m, TIME_S2I(1));
  msg_make(&m, MSG_ECHO, 0U, 0U);
  ok = ok && (ipcqSendTimeout(&tx[2], &m, TIME_S2I(1)) == MSG_OK) &&
       (ipcqReceiveTimeout(&rx[0], &m, TIME_S2I(1)) == MSG_OK);
  val("drained", m.data);
  t0 = chSysGetRealtimeCounterX();
  msg = ipcqReceiveTimeout(&rx[2], &m, TIME_MS2I(50));
  t0 = elapsed_us(t0);
  val("empty queue timeout after us", t0);
  verdict(ok && (msg == MSG_TIMEOUT) && (t0 > 45000U) && (t0 < 60000U));
}

static void check_flags(void) {
  testmsg_t m;
  uint32_t i;
  bool ok;

  /* One at a time, then all together.*/
  for (i = 0U; i < 7U; i++) {
    ipcSignalX(FLAGS_CHANNEL, 1U << i);
  }
  ok = command(MSG_FLAGS, 0U, &m) && (m.data == 0x7FU);
  ipcSignalX(FLAGS_CHANNEL, 0x80U);
  ok = ok && command(MSG_FLAGS, 0U, &m) && (m.data == 0xFFU);
  print("flags:");
  val("received", m.data);
  verdict(ok);
}

/* A peripheral of the V3F, used by this core with messages.*/
static void check_adc(void) {
  testmsg_t m;
  uint32_t vref = 0U, temp = 0U;
  bool ok;

  ok = command(MSG_ADC, 0U, &m);
  if (ok) {
    temp = m.data >> 16;
    vref = m.data & 0xFFFFU;
  }
  print("ADC of the V3F:");
  val("sensor", temp);
  val("reference", vref);
  /* The reference is about 1.2 V of 3.3 V.*/
  verdict(ok && (vref > 1330U) && (vref < 1650U) && (temp > 800U) &&
          (temp < 2800U));
}

/* The V3F gets the command and counts at the same time as this core.*/
static uint32_t count_both(bool lock, uint32_t *usp) {
  testmsg_t m;
  uint32_t t0;

  shared.counter = 0U;
  msg_make(&m, lock ? MSG_LOCKED : MSG_UNLOCKED, 0U, COUNTS);
  (void)ipcqSendTimeout(&tx[0], &m, TIME_S2I(1));
  t0 = chSysGetRealtimeCounterX();
  count(COUNTS, lock);
  if (ipcqReceiveTimeout(&rx[0], &m, TIME_S2I(20)) != MSG_OK) {
    return 0U;
  }
  *usp = elapsed_us(t0);
  return shared.counter;
}

static void check_lock(void) {
  uint32_t n, us = 0U;

  n = count_both(true, &us);
  print("semaphore:");
  val("counted", n);
  val("expected", 2U * COUNTS);
  val("us", us);
  verdict(n == (2U * COUNTS));

  /* Not a check: it shows that the two cores do collide.*/
  n = count_both(false, &us);
  print("without it:");
  val("counted", n);
  print("\r\n");

  /* A semaphore of this core: a second lock fails, also with a timeout.*/
  print("semaphore timeout:");
  verdict((hsemLockTimeout(7U, TIME_IMMEDIATE) == MSG_OK) &&
          (hsemLockTimeout(7U, TIME_IMMEDIATE) == MSG_TIMEOUT) &&
          (hsemLockTimeout(7U, TIME_MS2I(10)) == MSG_TIMEOUT) &&
          (hsemUnlock(7U), hsemLockTimeout(7U, TIME_IMMEDIATE) == MSG_OK) &&
          (hsemUnlock(7U), true));
}

/* Semaphores and the other core.*/
static void check_other_core(void) {
  testmsg_t m;
  uint32_t t0, t1, t2;
  bool ok;

  ok = command(MSG_HOLD, 0U, &m) && (m.data == (uint32_t)MSG_OK);
  t0 = chSysGetRealtimeCounterX();
  ok = ok && (hsemLockTimeout(LOCK_HELD, TIME_MS2I(20)) == MSG_TIMEOUT);
  t1 = elapsed_us(t0);
  msg_make(&m, MSG_RELEASE, 0U, 30U);
  (void)ipcqSendTimeout(&tx[0], &m, TIME_S2I(1));
  t0 = chSysGetRealtimeCounterX();
  ok = ok && (hsemLockTimeout(LOCK_HELD, TIME_S2I(1)) == MSG_OK);
  t2 = elapsed_us(t0);
  (void)ipcqReceiveTimeout(&rx[0], &m, TIME_S2I(1));
  hsemUnlock(LOCK_HELD);
  print("held by the V3F:");
  val("timeout after us", t1);
  val("released after us", t2);
  verdict(ok && near(t1, 20000U, 1100U) && near(t2, 30000U, 1500U));

  print("flags enabled with nobody waiting:");
  val("mask", HSEM->IER);
  verdict(HSEM->IER == 0U);

  /* As after a start of this core alone.*/
  ok = command(MSG_HOLD, 0U, &m) && hsemTryLockX(9U);
  hsemInit();
  print("locks after another initialization:");
  val("own", HSEM->RX[9] >> 31);
  val("other", HSEM->RX[LOCK_HELD] >> 31);
  verdict(ok && (HSEM->RX[9] == 0U) && ((HSEM->RX[LOCK_HELD] >> 31) != 0U));
  if (HSEM->RX[9] != 0U) {
    hsemUnlockX(9U);
  }
  (void)command(MSG_RELEASE, 1U, &m);
}

static void check_restart(void) {
  ipcq_header_t *hp = (ipcq_header_t *)shared.to_v3f[0];
  testmsg_t m;
  bool early, late;

  /* A message written without the signal, when the V3F is already waiting, then
     the end is initialized.*/
  chThdSleepMilliseconds(5);
  msg_make(&m, MSG_ECHO, 77U, 0U);
  ((testmsg_t *)(hp + 1))[hp->wr & (QUEUE_DEPTH - 1U)] = m;
  __asm__ volatile ("fence iorw, iorw" : : : "memory");
  hp->wr = hp->wr + 1U;
  early = ipcqReceiveTimeout(&rx[0], &m, TIME_MS2I(50)) == MSG_OK;
  ipcqSenderObjectInit(&tx[0], 0U, shared.to_v3f[0]);
  late = !early && (ipcqReceiveTimeout(&rx[0], &m, TIME_MS2I(50)) == MSG_OK);
  print("signal lost by a restart:");
  val("answer before", early ? 1U : 0U);
  val("after the initialization", late ? 1U : 0U);
  verdict(late);
  if (!late) {
    ipcSignalX(IPC_QUEUES_CHANNEL(IPC_OTHER_CORE), 1U);
    (void)ipcqReceiveTimeout(&rx[0], &m, TIME_S2I(1));
  }

  (void)command(MSG_STATE, 0U, &m);
  print("initialization before the kernel:");
  val("interrupts before", (m.data >> 3) & 1U);
  val("after", (m.data >> 4) & 1U);
  verdict((m.data & 0x10U) == 0U);
}

static void check_pads(void) {
  testmsg_t m;
  bool ok = command(MSG_PADS, 0U, &m);
  uint32_t n = pad_toggle(PAL_LINE(GPIOE, 12U));

  print("pad events, 10 on each core:");
  val("V3F", ok ? m.data : 999U);
  val("V5F", n);
  verdict(ok && (m.data == 10U) && (n == 10U));
}

static void check_shared(void) {
  testmsg_t m;
  uint32_t t0, us;
  bool ok;

  shared.counter = 0U;
  msg_make(&m, MSG_SHARED, 0U, 0U);
  (void)ipcqSendTimeout(&tx[0], &m, TIME_S2I(1));
  t0 = chSysGetRealtimeCounterX();
  while (elapsed_us(t0) < 1000000U) {
    hsemSharedModify(&shared.bits, 0U, 2U);
  }
  us = elapsed_us(t0);
  shared.counter = 1U;
  ok = ipcqReceiveTimeout(&rx[0], &m, TIME_S2I(2)) == MSG_OK;
  print("shared register changed by both:");
  val("us", us);
  val("by the ticks of the V3F", ok ? m.data : 0U);
  verdict(ok && near(m.data, us, 2500U));
}

#if (CH_CFG_ST_RESOLUTION == 16) && (CH_CFG_INTERVALS_SIZE == 32)
static THD_WORKING_AREA(waWaker, 512);
static THD_FUNCTION(Waker, arg) {

  (void)arg;
  chThdSleepMilliseconds(6000);
  chThdSleepMilliseconds(600);
  hsemUnlock(LOCK_HELD);            /* Not the owner: it only wakes up.*/
}

/* Waits longer than the period of the system time, 6.5 s.*/
static void check_wrap(void) {
  testmsg_t m;
  uint32_t t0, t1, t2, t3;
  msg_t m1, m2, m3;
  thread_t *tp;

  (void)command(MSG_HOLD, 0U, &m);
  print("timeouts of 70000 ticks of 16 bits, 7000 ms:");
  t0 = chSysGetRealtimeCounterX();
  m1 = hsemLockTimeout(LOCK_HELD, (sysinterval_t)70000);
  t1 = elapsed_us(t0) / 1000U;
  val("semaphore ms", t1);
  t0 = chSysGetRealtimeCounterX();
  m2 = ipcqReceiveTimeout(&rx[2], &m, (sysinterval_t)70000);
  t2 = elapsed_us(t0) / 1000U;
  val("queue ms", t2);
  tp = chThdCreateStatic(waWaker, sizeof waWaker, NORMALPRIO, Waker, NULL);
  t0 = chSysGetRealtimeCounterX();
  m3 = hsemLockTimeout(LOCK_HELD, (sysinterval_t)70000);
  t3 = elapsed_us(t0) / 1000U;
  (void)chThdWait(tp);
  val("woken once ms", t3);
  (void)command(MSG_RELEASE, 1U, &m);
  verdict((m1 == MSG_TIMEOUT) && (m2 == MSG_TIMEOUT) && (m3 == MSG_TIMEOUT) &&
          near(t1, 7000U, 5U) && near(t2, 7000U, 5U) && near(t3, 7000U, 5U));
}
#endif

int main(void) {
  uint32_t i, run;

  test_log.length = 0U;
  test_log.magic  = LOG_MAGIC;
  halInit();
  chSysInit();
  drvStart(&SIOD1, NULL);

  hsemInit();
  for (i = 0U; i < 3U; i++) {
    ipcqSenderObjectInit(&tx[i], i, shared.to_v3f[i]);
    ipcqReceiverObjectInit(&rx[i], i, shared.to_v5f[i]);
  }
  ipcqInit();

  print("\r\n*** " PLATFORM_NAME " communication between the cores\r\n");
  for (run = 1U; run <= TEST_RUNS; run++) {
    print("run ");
    print_u(run);
    print("\r\n");
    check_echo();
    check_streams();
    check_full();
    if (run == 1U) {
      check_flags();
    }
    check_adc();
    check_lock();
    check_other_core();
    check_restart();
    check_pads();
    check_shared();
  }
#if (CH_CFG_ST_RESOLUTION == 16) && (CH_CFG_INTERVALS_SIZE == 32)
  check_wrap();
#endif
  print("*** done, failed checks: ");
  print_u(failures);
  print("\r\n");
  test_log.status = (failures == 0U) ? 1U : 2U;

  while (true) {
    chThdSleepMilliseconds(1000);
  }
}
