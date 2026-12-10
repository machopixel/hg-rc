/* The collision tests' shared results, named (was HGSIM.DLL data 0x1015dd10..0x1015e3b7). */
#ifndef HG_SIM_DATA_COLLIDE_H
#define HG_SIM_DATA_COLLIDE_H


#include <stdint.h>

/* A float the code also moves or sets as its bits. */
typedef union CollideWord {
    float f;
    uint32_t u;
} CollideWord;

/* Entry_CollectNear's sort entry: an entry index and its squared distance. */
typedef struct CollidePair {
    uint32_t entry;
    float distance;
} CollidePair;

typedef struct CollideState {
    uint32_t unused00[5];       /* 1.2 */
    uint32_t viewKey;           /* key 0x72 sets it; Cockpit_Update runs Unit_SetTurretAim once (in view mode 2) (was 0x1015dd10) */
    uint32_t pendingSound;      /* the player's pending sound, played once per frame by Collide_PlayPendingSound (was 0x1015dd14) */
    uint32_t lastMode;          /* the player's +0x4f0 of the last frame (was 0x1015dd18) */
    /* Collide_PlayPendingSound's two once-only sounds, for the player's +0x560 bits 0x80 and 0x40 (was 0x1015dd1c, 0x1015dd20) */
    uint32_t soundedBit80;
    uint32_t soundedBit40;
    int32_t soundCount;         /* the sounds played (more than 4: Gear_NetDamage) (was 0x1015dd24) */
    uint32_t entryDistance;     /* the box test's negative entry distance (float bits) (was 0x1015dd3c) */
    CollideWord normal[3];      /* the last hit's face normal (was 0x1015dd40..48) */
    CollideWord best[3];        /* the best hit's normal: the ground's for the height probes (was 0x1015dd4c..54) */
    CollideWord push[3];        /* the contact's push direction (was 0x1015dd58..60) */
    uint32_t noModelBox;        /* set by Collide_NoModelBox: Obj_BuildModelBox takes no box from the model points (was 0x1015dd6c) */
    uint32_t shadeByLevel;      /* the world's +0x3c: shades grow with the level (Obj_ViewColour) (was 0x1015dd70) */
    CollidePair pairs[200];     /* Entry_CollectNear's entries in range, sorted (was 0x1015dd78) */
} CollideState;

extern CollideState g_collide;

#endif
