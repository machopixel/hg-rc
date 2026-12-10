/* The sound name table (g_soundQueue: 0x4b0 entries of 8 bytes, -1 filled):
   Sound_BuildNameTable copies g_tableSource's 0x2c rows into it by their key. An entry gives its sound's priority
   and how many may play at once (radio_play.c, Sound_Play). */
#ifndef HG_SIM_DATA_SOUNDNAMES_H
#define HG_SIM_DATA_SOUNDNAMES_H

#include <stdint.h>
#include "records10.h"

#define SOUND_NAMES 0x4b0

typedef struct SoundName {
    int16_t prio;               /* +0x0: -1 unset */
    int16_t limit;              /* +0x2: at most this many at once, -1 any */
    int16_t at4;                /* +0x4: copied, not read */
    int16_t at6;                /* +0x6: 0 */
} SoundName;

typedef struct SoundNameSrc {
    int16_t key;                /* +0x0: 1..0x4af, else skipped */
    int16_t prio;               /* +0x2 */
    int16_t limit;              /* +0x4 */
    int16_t at6;                /* +0x6 */
} SoundNameSrc;

typedef char SoundName_Size[sizeof(SoundName) == 8 ? 1 : -1];
typedef char SoundNameSrc_Size[sizeof(SoundNameSrc) == 8 ? 1 : -1];

#define SOUND_NAME(k) (&g_soundQueue[(k)])
#define SOUND_NAME_SRC(i) (&g_tableSource[(i)])


/* the sound file names in use (g_nameEntriesB: 0x100 of 0x14 bytes; Sound_NameUse / Sound_ClearNames) */
typedef struct SoundFileName {
    uint32_t uses;          /* +0x0: 0 free */
    char name[0x10];        /* +0x4 */
} SoundFileName;
typedef char SoundFileName_Size[sizeof(SoundFileName) == 0x14 ? 1 : -1];
/* "No sound": what Sound_NameIndex gives for an empty name and for a full table. Entry 0 is never handed
   out, its name stays empty, and it has no limit data. */
#define SOUND_NONE 0
#define SOUND_FILE_NAMES 0x100
#define SOUND_FILE_NAME(i) (&g_nameEntriesB[(i)])

extern SoundFileName g_nameEntriesB[SOUND_FILE_NAMES];  /* 0x14-byte entries (was 0x10a39200) */
extern SoundName g_soundQueue[1200];  /* 8-byte entries (was 0x109f1520) */
extern SoundNameSrc g_tableSource[44];  /* (id, 0x50, 1, -1) rows (was 0x10132248) */
#endif
