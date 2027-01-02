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
 * Definitions shared by the images of the two cores.
 */

#ifndef COMMON_H
#define COMMON_H

#include "ch.h"
#include "hal.h"

/* Message, the sum covers the other words.*/
typedef struct {
  uint32_t                  type;
  uint32_t                  seq;
  uint32_t                  data;
  uint32_t                  sum;
} testmsg_t;

#define MSG_ECHO                    1U  /* Sent back.                       */
#define MSG_STREAM                  2U  /* The V3F sends data messages.     */
#define MSG_LOCKED                  3U  /* Counts data times, with a lock.  */
#define MSG_UNLOCKED                4U  /* The same without a lock.         */
#define MSG_DRAIN                   5U  /* The V3F reads the queue 2.       */
#define MSG_REPORT                  6U  /* Result of the stream received.   */
#define MSG_FLAGS                   7U  /* Flags seen by the V3F.           */
#define MSG_ADC                     8U  /* Mean values read by the V3F.     */
#define MSG_HOLD                    9U  /* The V3F locks a semaphore.       */
#define MSG_RELEASE                 10U /* The V3F releases it.             */
#define MSG_STATE                   11U /* Interrupts state of the V3F.     */
#define MSG_PADS                    12U /* Pad events seen by the V3F.      */
#define MSG_SHARED                  13U /* Changes of a shared register.    */

#define QUEUE_DEPTH                 16U
#define LOCK_COUNTER                5U
#define LOCK_HELD                   6U
#define FLAGS_CHANNEL               2U
#define SENDERS                     2U

/* The one object in the memory of both the cores.*/
struct shared {
  uint32_t                  to_v5f[3][IPCQ_BUFFER_WORDS(testmsg_t, QUEUE_DEPTH)];
  uint32_t                  to_v3f[3][IPCQ_BUFFER_WORDS(testmsg_t, QUEUE_DEPTH)];
  volatile uint32_t         counter;
  volatile uint32_t         bits;       /* Used as a shared register.       */
  const char *volatile      halted;     /* Reason of a halt of the V3F.     */
};

extern struct shared shared;

static inline uint32_t msg_sum(const testmsg_t *mp) {

  return (mp->type * 3U) ^ (mp->seq * 0x9E3779B1U) ^ ~mp->data;
}

static inline void msg_make(testmsg_t *mp, uint32_t type, uint32_t seq,
                            uint32_t data) {

  mp->type = type;
  mp->seq  = seq;
  mp->data = data;
  mp->sum  = msg_sum(mp);
}

/* Increments of a counter used by both the cores at the same time.*/
static inline void count(uint32_t n, bool lock) {

  while (n > 0U) {
    if (lock) {
      (void)hsemLockTimeout(LOCK_COUNTER, TIME_INFINITE);
    }
    shared.counter = shared.counter + 1U;
    if (lock) {
      hsemUnlock(LOCK_COUNTER);
    }
    n--;
  }
}

/* Events of a pad moved ten times by its pull resistors.*/
extern volatile uint32_t pad_events;

static inline void pad_event_cb(void *arg) {

  (void)arg;
  pad_events++;
}

static inline uint32_t pad_toggle(ioline_t line) {
  uint32_t i;

  palSetLineMode(line, PAL_MODE_INPUT_PULLDOWN);
  chThdSleepMilliseconds(5);
  palSetLineCallback(line, pad_event_cb, NULL);
  palEnableLineEvent(line, PAL_EVENT_MODE_BOTH_EDGES);
  pad_events = 0U;
  for (i = 0U; i < 5U; i++) {
    palSetLineMode(line, PAL_MODE_INPUT_PULLUP);
    chThdSleepMilliseconds(5);
    palSetLineMode(line, PAL_MODE_INPUT_PULLDOWN);
    chThdSleepMilliseconds(5);
  }
  palDisableLineEvent(line);
  palSetLineMode(line, PAL_MODE_INPUT);

  return pad_events;
}

#endif /* COMMON_H */
