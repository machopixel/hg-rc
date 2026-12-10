/* the debug screens' state: the group cursor, the mono readouts' show / clear flags and counters, the frame-rate
   meter, named. */
#ifndef HG_SIM_DATA_DEBUG_H
#define HG_SIM_DATA_DEBUG_H

#include "debugstate.h"
#include "renderown.h"

#include <stdint.h>

#include "../util/access.h"

#define SOUND_SLOTS 16

/* one slot's mode word: the priority (low byte) and the stop / repeat bits (high byte: 0x100 0x200 0x400 0x1000
   0x2000) */
typedef union SoundSlotMode {
    uint16_t word;
    struct {
        uint8_t priority;
        uint8_t flags;
    };
} SoundSlotMode;

typedef struct SoundVoiceSlot {
    struct AudioVoice *voice; /* the slot's AudioVoice (the original's sound buffer) */
    uint32_t spare;     /* never used */
} SoundVoiceSlot;

/* the sound slot table: one heap block of 0x374 bytes */
typedef struct SoundState {
    uint32_t started;               /* 0x000 the device is open */
    uint32_t count;                 /* 0x004 slots in use (at most 11) */
    uint32_t listener;              /* 0x008 unused here (the original: with 3D, its primary buffer) */
    uint32_t listener3d;            /* 0x00c 3D listener */
    uint32_t sound3d;               /* 0x010 3D sound on */
    int32_t kind[SOUND_SLOTS];      /* 0x014 2: placed in 3D (Sim_10039931) */
    uint32_t state[SOUND_SLOTS];    /* 0x054 0 free, 1 start, 2 playing, 3 stop, 4 / 5 paused (looping / not) */
    SoundVoiceSlot voice[SOUND_SLOTS]; /* 0x094 */
    uint32_t voice3d[SOUND_SLOTS];  /* 0x114 the 3D buffer (unused) */
    const uint8_t *data[SOUND_SLOTS]; /* 0x154 the clip's data */
    UnitPtr unit[SOUND_SLOTS];      /* 0x194 the unit placed in 3D */
    uint32_t startTick[SOUND_SLOTS]; /* 0x1d4 */
    int32_t position[SOUND_SLOTS];  /* 0x214 the source's side, for the pan when pan is -1 */
    int32_t pan[SOUND_SLOTS];       /* 0x254 */
    int32_t volume[SOUND_SLOTS];    /* 0x294 */
    int32_t id[SOUND_SLOTS];        /* 0x2d4 the sound's index */
    SoundSlotMode mode[SOUND_SLOTS]; /* 0x314 */
    int32_t next[SOUND_SLOTS];      /* 0x334 the sound started when this one ends (-1 none) */
} SoundState;

#if UINTPTR_MAX == 0xffffffffu
typedef char SoundStateSize[sizeof(SoundState) == 0x374 ? 1 : -1];
#endif

extern uint32_t g_debugTestTextures;  /* the textures show the test images TALPHA00 / TBETA000 (was 0x1015cfec) */
extern uint32_t g_wtbTexelTotal;   /* (was 0x1015cff4) */
extern uint32_t g_monoClearCacheItems;  /* (was 0x1015d058) */
extern uint32_t g_monoShowPage;  /* (was 0x1015d06c) */
extern uint32_t g_newRecordTag;  /* the tag word of new 0xb4-byte records (Model_NewBlockRecord) (was 0x1015d09c) */
extern uint32_t g_shotCurveCount;  /* (was 0x1015d0a0) */
extern SoundState * g_soundState;  /* the sound slot table, a heap block (pointer was 0x1015d0a4) */
extern void * g_soundDevice;  /* the sound device (SndSdl_Device once open; was 0x109e369c) */

#endif
