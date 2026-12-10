/* The shots and beams, named (was HGSIM.DLL data 0x1096fc80, 0x109a3f80 and 0x10134888..0x101348b7). */
#ifndef HG_SIM_DATA_SHOTS_H
#define HG_SIM_DATA_SHOTS_H

#include "weaponstate.h"
#include "fxstate.h"

#include <stdint.h>

#include "../util/access.h"

/* A dword the code reads as bits, a signed number or a float. */
typedef union ShotWord {
    uint32_t u;
    int32_t i;
    float f;
} ShotWord;

/* A shot, missile or beam (0x156 bytes, 2-aligned as in the original). The fields named by their offset are set
   from the weapon and slot records and read by the shot code; their meaning is not named yet. */
typedef struct ShotRecord {
    ShotWord kind;              /* +0x00: the weapon's +0x10 */
    ShotWord weaponFlags;       /* +0x04: the weapon's +8 */
    ShotWord kindCopy;          /* +0x08: the weapon's +0x10 again */
    ShotWord pos[3];            /* +0x0c */
    ShotWord vel[3];            /* +0x18 */
    ShotWord accel[3];          /* +0x24: y is the fall (minus gravity times the weapon's +0x38) */
    ShotWord value30;           /* +0x30: the slot's +0x10 */
    ShotWord value34;           /* +0x34: the weapon's +0x5c less the slot's +0x10 */
    ShotWord value38;
    NodePtr node;               /* +0x3c: its scene object */
    ShotWord aim[2];            /* +0x40: the slot's +0x18 and +0x1c */
    ShotWord active;            /* +0x48: 0 a free record */
    ShotWord value4c;           /* +0x4c: the weapon's word +0x76 */
    ShotWord owner;             /* +0x50: the shooter's unit */
    void *slot;                 /* +0x54: the weapon slot record */
    ShotWord value58;           /* +0x58: the weapon's +0x40 */
    ShotWord value5c;           /* +0x5c: the weapon's +0x48 */
    ShotWord watched;           /* +0x60: the camera follows it (g_shotWatch.watched) */
    ShotWord value64;
    ShotWord light;             /* +0x68: its light, -1 none */
    ShotWord shade;             /* +0x6c: its shade (Attach_Unlink frees it), -1 none */
    ShotWord value70;           /* +0x70: the weapon's +0x78 plus the slot's +0x28 */
    ShotWord value74;           /* +0x74, +0x78: the weapon's +0x7c, +0x80 */
    ShotWord value78;
    uint16_t word7c;            /* +0x7c: the weapon's word +0x84 */
    ShotWord flags7e;           /* +0x7e: the weapon's +0x86 */
    ShotWord homing;            /* +0x82 */
    const char *sound;          /* +0x86: the weapon's +0xc2 (its name) */
    ShotWord value8a;
    ShotWord weapon;            /* +0x8e: the slot's +4 (the weapon's index) */
    ShotWord segments[16][3];   /* +0x92: a beam's points */
    ShotWord value152;
} ShotRecord;

#define SHOTS 0x200
#define BEAMS 20
extern ShotRecord g_shots[SHOTS];
extern ShotRecord g_beams[BEAMS];
/* the collision shot (was 0x101450a8, 0x158 bytes: one shot record and 2 bytes of padding): the shot of the hits
   on a kind-0xb0 object (W17_HitB0, Damage_Apply on parts 5 and 6). Its starting values are the original's: +0x4c
   1, +0x6c 200, power +0x70 2, factor +0x74 20.0f, +0x78 2, the rest 0. Shared, as in the original: Damage_Apply
   adds 2 to its +0x70 on each such hit while the unit's +0xbcf & 0x10 is set, and that stays */
extern ShotRecord g_collisionShot;

/* The effect slot that moved the camera (Fx_SpawnEffect; EffectSlot_TickAll puts the view back), -1 none, and whether an
   effect may move it (the world's +0x40 is 0) (was 0x10134888, 0x10134894). */
extern uint32_t g_effectCameraOn;
/* The unit whose shot hit last (the shot's owner), -1 none (was 0x10134898). */
extern uint32_t g_shotHitter;
/* CarCfg_Load's file name "HGCAR.CFG" and the saved files' version "1.22", compared as a dword (was 0x1013489c,
   0x101348b0). */
typedef union VersionTag {
    char text[8];
    uint32_t word;
} VersionTag;

#endif
