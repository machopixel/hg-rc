/* The gear animations: Image_LoadIntoSlot loads a .3DI file into
   one of the 0x80 0x320-byte slots of g_loaderSlots and points the slot's tracks into the file; Anim_RecordOfId's
   0x18-byte entries (g_recordsA / B / C) hold a slot per animation id; each unit has a 0x38-byte frame step in
   g_frameSteps. Fields read both ways are HgWords. Layouts checked below. */
#ifndef HG_SIM_DATA_ANIMSLOT_H
#define HG_SIM_DATA_ANIMSLOT_H

#include <stddef.h>
#include <stdint.h>
#include "../util/access.h"

#define ANIM_TRACKS 0x40

/* The .3DI file's header. */
typedef struct AnimHeader {
    uint32_t version;           /* +0x0 */
    HgWord frames;              /* +0x4: the period of every track */
    HgWord fps;                 /* +0x8: frames a step at normal speed */
    HgWord tracks;              /* +0xc */
} AnimHeader;

/* A track's position key (0x10 bytes) and rotation key (0x14 bytes); each list starts with its count. */
typedef struct AnimPosKey {
    uint32_t time;              /* +0x0 */
    float pos[3];               /* +0x4 */
} AnimPosKey;
typedef struct AnimRotKey {
    int32_t time;               /* +0x0 */
    float quat[4];              /* +0x4 */
} AnimRotKey;

/* A slot's track: the bone's name block (0x20 bytes in the file; its dword +4 is the bone's key, compared with
   g_animBoneKeys) and the two key lists. */
typedef struct AnimTrack {
    uint8_t *bone;              /* +0x0 */
    uint8_t *posKeys;           /* +0x4 */
    uint8_t *rotKeys;           /* +0x8 */
} AnimTrack;

typedef struct AnimSlot {
    uint32_t loaded;            /* +0x0: 1 in use */
    char name[0x10];            /* +0x4: the file's name */
    AnimHeader *header;         /* +0x14 */
    void *image;                /* +0x18: the cached file */
    AnimTrack tracks[ANIM_TRACKS]; /* +0x1c */
    uint8_t *events;            /* +0x31c: the control track (AnimKeys, data/animkey.h) */
} AnimSlot;

/* An entry of Anim_RecordOfId: its slot, 1 once it is loaded, and the file's name (Image_LoadById). */
typedef struct AnimEntry {
    AnimSlot *slot;             /* +0x0 */
    uint32_t loaded;            /* +0x4 */
    char name[0x10];            /* +0x8: the file it was loaded from */
} AnimEntry;
/* entry i of an AnimEntry table (g_recordsA / B / C, g_scratch750) */
#define ANIM_ENTRY(table, i) (&(table)[(i)])

/* A unit's frame step (Anim_StepUnits). */
typedef struct AnimStep {
    uint32_t own;               /* +0x0: 1 the player's own unit */
    HgWord prevTime;            /* +0x4: the frame the previous animation was at */
    HgWord time;                /* +0x8: the frame (while blending: the blend step, 0..10) */
    HgWord fromTime;            /* +0xc: the new animation's frame while blending */
    AnimSlot *prevEntry;        /* +0x10: the previous animation's slot */
    AnimSlot *entry;            /* +0x14: the animation's slot */
    uint32_t blending;          /* +0x18: 1 while blending into `entry` */
    uint32_t prevId;            /* +0x1c: the animation id to return to */
    uint8_t at020[0xc];
    uint32_t foot;              /* +0x2c: the last foot key (0..2) */
    uint32_t done;              /* +0x30: 1 the animation reached its end this frame */
    float lift;                 /* +0x34: the body's height over the lower foot */
} AnimStep;

#define AS_AT(type, member, off) typedef char type##_##member##_At[offsetof(type, member) == (off) ? 1 : -1]
typedef char AnimHeader_Size[sizeof(AnimHeader) == 0x10 ? 1 : -1];
typedef char AnimPosKey_Size[sizeof(AnimPosKey) == 0x10 ? 1 : -1];
typedef char AnimRotKey_Size[sizeof(AnimRotKey) == 0x14 ? 1 : -1];
#if UINTPTR_MAX == 0xffffffffu
typedef char AnimTrack_Size[sizeof(AnimTrack) == 0xc ? 1 : -1];
#endif
#if UINTPTR_MAX == 0xffffffffu
typedef char AnimEntry_Size[sizeof(AnimEntry) == 0x18 ? 1 : -1];
#endif
#if UINTPTR_MAX == 0xffffffffu
#endif
#undef AS_AT

#define ANIM_SLOT_AT(i) (&g_loaderSlots[(i)])
#define ANIM_STEP_AT(i) (&g_frameSteps[(i)])
/* a key list's count, and its key i (list: a byte pointer into the file) */
#define ANIM_KEYS_COUNT(list) (*(const int32_t *)(const void *)(list))
#define ANIM_ROTKEY(list, i) ((AnimRotKey *)(void *)((list) + 4u + (uint32_t)(i) * sizeof(AnimRotKey)))

extern AnimStep g_frameSteps[25];  /* 0x38-byte step states (was 0x10a1d140) */
extern AnimEntry g_scratch750[78];  /* (was 0x10a37b80) */
#endif
