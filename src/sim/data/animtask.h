/* The records of the world's task routines (the TSK chunks; World_ReadFile, W15_TaskRoutine): each routine allocates
   its record at mode 0 (it parses the chunk's text into it), keeps it in its timer slot and steps it at mode 1. The
   scene object slot is the pointer SceneObj_ObjectSlot gives (it
   points to the object's model pointer). Values the original keeps as float bits are HgWords (read through .u32 with
   the routines' own bit helpers). Layouts unchanged and checked below. */
#ifndef HG_SIM_DATA_ANIMTASK_H
#define HG_SIM_DATA_ANIMTASK_H

#include <stddef.h>
#include <stdint.h>

#include "../util/access.h"

/* Anim_ParseNameRecord's positional sound (0x1e bytes), also stepped by Sound_UpdatePositional /
   Sound_StopPositional. */
typedef struct HG_MAY_ALIAS SoundTask {
    int32_t range;              /* +0x0: the text's first number times 100; heard closer than this */
    int32_t channel;            /* +0x4: its g_soundState channel, -1 none */
    void *sample;               /* +0x8: the cache item of its sound, 0 none */
    MdlPtr *slot;               /* +0xc: the object's slot */
    NodePtr node;               /* +0x10: the object's node (mode 1 fills it) */
    uint32_t at014;             /* +0x14: the text's second number; 0 stops the sound */
    uint32_t restart;           /* +0x18: 1 until the first step */
    int16_t sound;              /* +0x1c: Anim_NameIndex's sound number, -1 none */
} SoundTask;

/* Anim_ParseMotionRecord's turning motion (0x1c bytes): degrees per period on each axis. */
typedef struct HG_MAY_ALIAS MotionTask {
    MdlPtr *slot;               /* +0x0 */
    NodePtr node;               /* +0x4 */
    HgWord rate[3];             /* +0x8: x, y, z */
    HgWord period;              /* +0x14: times g_unitK181; 181.0 when (nearly) zero */
    uint32_t time;              /* +0x18: the last step's time */
} MotionTask;

/* Anim_ParseTurnRecord's circling (0x1c bytes). */
typedef struct HG_MAY_ALIAS TurnTask {
    MdlPtr *slot;               /* +0x0 */
    NodePtr node;               /* +0x4 */
    HgWord heading;             /* +0x8: degrees, kept below 360 */
    HgWord turnRate;            /* +0xc: 360 / the text's second value */
    HgWord speed;               /* +0x10 */
    uint32_t count;             /* +0x14: the text's third value; 0 stops it */
    uint32_t time;              /* +0x18 */
} TurnTask;

/* Anim_ParseNumberRecord's frame cycle (0x50 bytes): face words shown in turn. */
typedef struct HG_MAY_ALIAS NumberTask {
    MdlPtr *slot;               /* +0x0 */
    MdlPtr model;               /* +0x4: the object's model */
    int32_t faceCount;          /* +0x8: -1 until Model_GetBlockOffsets fills it */
    int32_t frameCount;         /* +0xc: up to 16 */
    uint32_t frames[16];        /* +0x10: the text's numbers << 4 */
} NumberTask;

#if UINTPTR_MAX == 0xffffffffu
typedef char MotionTask_Size[sizeof(MotionTask) == 0x1c ? 1 : -1];
typedef char TurnTask_Size[sizeof(TurnTask) == 0x1c ? 1 : -1];
typedef char NumberTask_Size[sizeof(NumberTask) == 0x50 ? 1 : -1];
#endif

#endif
