/* The debris pieces and the side offsets, named (was HGSIM.DLL data 0x109eeb00 and 0x101516f8). */
#ifndef HG_SIM_DATA_DEBRIS_H
#define HG_SIM_DATA_DEBRIS_H


#include <stdint.h>

struct SceneNode;

/* A dword the code reads as bits, a signed number or a float. */
typedef union DebrisWord {
    uint32_t u;
    int32_t i;
    float f;
} DebrisWord;

/* A flying piece (0x30 bytes): Debris_Alloc starts it, Debris_RandomVelocity spreads it, Debris_Step moves it. */
typedef struct DebrisRecord {
    DebrisWord value;           /* +0x00: the starter's value */
    struct SceneNode *object;   /* +0x04: its scene object, 0 a free record */
    DebrisWord vel[3];          /* +0x08 */
    DebrisWord spin[3];         /* +0x14 */
    DebrisWord fall;            /* +0x20: minus the gravity */
    DebrisWord pos[3];          /* +0x24: the owner's position at the start */
} DebrisRecord;

#define DEBRIS 0x80
extern DebrisRecord g_debris[DEBRIS];

/* The 16 directions' (x, z) side steps (Unit_ProbeSegment's sides, Target_Position's part offsets) (was 0x101516f8). */
typedef union SideWord {
    float f;
    uint32_t u;
} SideWord;
typedef struct SideOffset {
    SideWord x;
    SideWord z;
} SideOffset;
extern const SideOffset g_sideOffsets[16];
/* An index outside 0..15 (a unit's formation slot -1, or a slot word taken from elsewhere) gives a zero step: for -1
   the original read the zeros stored before the table, for the rest it read whatever follows (a fix of a 1.2 bug). */
extern const SideOffset g_sideOffsetNone;
static inline const SideOffset *Side_Offset(int32_t i)
{
    return i >= 0 && i < 16 ? &g_sideOffsets[i] : &g_sideOffsetNone;
}

#endif
