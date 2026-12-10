/* A group formation (0x74 bytes): g_groupNames holds the 0x20 profiles read from the world
   file (Group_AddRecord), g_groupRows each of the 0x10 groups' copy (Group_ResetProfiles / Group_SetProfile /
   Group_FindProfile); a unit's start point is its slot's x / z (relative to the leader's, Group_SetLeader) and
   heading (Unit_TargetPoint, Gear_Respawn). */
#ifndef HG_SIM_DATA_FORMATION_H
#define HG_SIM_DATA_FORMATION_H

#include <stdint.h>
#include "../util/access.h"
#include "records10.h"

#define FORMATION_POINTS 8

typedef struct Formation {
    char name[16];                      /* +0x0 */
    HgWord x[FORMATION_POINTS];         /* +0x10: floats */
    HgWord z[FORMATION_POINTS];         /* +0x30: floats */
    HgWord heading[FORMATION_POINTS];   /* +0x50: floats, in turns (the file's value / 65536) */
    int32_t count;                      /* +0x70: points in use, 0..8 */
} Formation;

typedef char Formation_Size[sizeof(Formation) == 0x74 ? 1 : -1];

/* the world file's formation chunk (Group_AddRecord's argument): size - 0x18 bytes of 12-byte points */
typedef struct FormationChunk {
    uint32_t tag;                       /* +0x0 */
    uint32_t size;                      /* +0x4: of the whole chunk */
    char name[16];                      /* +0x8 */
    struct { int32_t x, z, heading; } points[FORMATION_POINTS];   /* +0x18 */
} FormationChunk;

/* group i's formation, and profile i */
#define FORMATION(i) (&g_groupRows[(i)])
#define FORM_PROFILE(i) (&g_groupNames[(i)])

extern Formation g_groupNames[32];  /* the 0x20 profiles; Formation: data/formation.h (was 0x109b68e0) */
extern Formation g_groupRows[16];
#endif
