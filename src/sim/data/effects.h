/* The effects' definitions and live slots, named (was HGSIM.DLL data 0x10147b80 and 0x109a5a40). */
#ifndef HG_SIM_DATA_EFFECTS_H
#define HG_SIM_DATA_EFFECTS_H

#include "soundstate.h"
#include "fxdata.h"
#include "viewstate.h"

#include <stdint.h>

/* A float the code also moves as its bits. */
typedef union EffectWord {
    float f;
    uint32_t u;
} EffectWord;

/* An effect kind (Fx_SpawnEffect's code, below 0x4d), 0x3c bytes. */
typedef struct EffectDef {
    uint32_t life;              /* +0x00: a slot's timer starts here (frame time counts it down) */
    uint32_t viewEffect;        /* +0x04: when >= 0, Palette_SetOffset(this, life, 1) as the effect moves the camera */
    uint32_t soundOn;           /* +0x08: > 0: its sound plays (Sound_PlayAtPoint50B), and Sound_PreloadWeaponSounds loads it */
    uint32_t soundChance;       /* +0x0c: -1 always, else the percent chance of the sound */
    uint32_t moveCamera;        /* +0x10: the camera is moved to the given point (once) */
    uint32_t needsObject;       /* +0x14: only a slot holding an object is taken */
    uint32_t blast;             /* +0x18: a live slot does blast damage (Blast_DamageUnits / Target_UpdateAll) */
    uint32_t markValue;         /* +0x1c: Texture_SetMode's value for the slot's mark */
    EffectWord blastRate;       /* +0x20: the blast's rate */
    EffectWord value24;         /* +0x24: (no reader) */
    uint32_t flags;             /* +0x28: 1 the slot follows its node, 2 no limit on live ones nearby */
    char sound[16];             /* +0x2c: the sound's name (8 characters, then zeros) */
} EffectDef;

#define EFFECT_KINDS 0x4d
extern const EffectDef g_effectDefs[EFFECT_KINDS];

/* A live effect, 0x2c bytes. */
struct SceneNode;
typedef struct EffectSlot {
    struct SceneNode *object;      /* +0x00: its scene object (a node) */
    struct SceneNode *follow;      /* +0x04: the node it follows (definition flag 1) */
    EffectWord pos[3];          /* +0x08: x, y, z */
    uint32_t timer;             /* +0x14 */
    uint32_t active;            /* +0x18 */
    uint32_t markIndex;         /* +0x1c: -1 none */
    uint32_t movedCamera;       /* +0x20: it moved the camera (restored when it ends) */
    uint32_t code;              /* +0x24: its definition, -1 none */
    uint32_t owner;             /* +0x28 */
} EffectSlot;

#define EFFECT_SLOTS 0x100
extern EffectSlot g_effectSlots[EFFECT_SLOTS];

/* the effect node pool: its size, nodes in use, first and last (was 0x1017cc20..2c) */
extern uint32_t g_fxCount;

/* the world's +0x30 when set (W15_Plnt), subtracted from the views' depths (was 0x1017cc58) */
extern uint32_t g_depthOffset;

/* Hud_MarkUnits clears it, Hud_Marker sets it for a == 1; W14U_Requests reads it (was 0x1017cc5c) */
extern uint32_t g_radarKind1;

#endif
