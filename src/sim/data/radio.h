/* The radio messages: the squad mates' replies, the calls, the orders and the chatter, each a sound and a text,
   named. Their texts are set by Radio_SetReplyTexts when the language is loaded. */
#ifndef HG_SIM_DATA_RADIO_H
#define HG_SIM_DATA_RADIO_H

#include <stddef.h>
#include <stdint.h>
#include "../util/access.h"

typedef struct RadioRecord {
    char sound[8];              /* the sound file's name */
    uint32_t word08;
    uint32_t word0c;
    const char *text;           /* set by Radio_SetReplyTexts; Radio_Queue clears an empty one */
    void *data;                 /* a heap buffer of its own (the request frees it); its name is then cleared */
} RadioRecord;

/* A queued radio message (0x6b bytes, g_soundRequests, 8 of them; Radio_Queue): one or two
   records' sounds and their texts joined, by priority in a chain from g_radioQueue.setup (the one playing). */
typedef struct RadioRequest {
    uint32_t inUse;             /* +0x0 */
    char first[0x10];           /* +0x4: the first record's sound name */
    char second[0x10];          /* +0x14 */
    void *firstData;            /* +0x24: the first record's `data` (freed with the request) */
    void *secondData;           /* +0x28: never set while queued (Radio_FreeEntry reports it) */
    HgWord until;               /* +0x2c: the time its text-only message ends, 0 while a sound plays */
    int32_t prio;               /* +0x30: the sound's priority (0x50 up: kept by Radio_FreeExpired) */
    char text[0x33];            /* +0x34: the joined texts */
    struct RadioRequest *next;  /* +0x67 */
} RadioRequest;
#if UINTPTR_MAX == 0xffffffffu
#endif
#define RADIOREQ_AT(i) (&g_soundRequests[(i)])
typedef struct RadioSpeaker {
    int32_t bank;
    uint32_t alternate;         /* which of a bank's two replies is next */
} RadioSpeaker;

extern RadioRecord g_radioReplies[200];  /* (was 0x101323f0) */
extern RadioRecord g_radioCalls[24];  /* (was 0x10133728; 1.2's layout: a zero record 3) */
extern RadioRecord g_radioOrders[8];  /* (was 0x10133950) */
extern RadioRecord g_radioChatter[88];  /* (was 0x10133a10) */
extern RadioRecord * g_radioBanks[20];  /* each bank's first reply (was 0x101336b0) */
extern RadioSpeaker g_radioSpeakers[5];  /* the bank each squad mate speaks from, and its alternate (was 0x10133700) */

#endif
