/* An effect of the effect pool (g_fxRecords, 1000 records). One record
   serves both effect sets: 1.2's particle effects (the default) and 1.0's effects (fx10=true). The configuration
   chooses which effects run (W32_PARTICLES, fx/fx_switch.h), not where a field is. */
#ifndef HG_SIM_DATA_FXRECORD_H
#define HG_SIM_DATA_FXRECORD_H

#include <stddef.h>
#include <stdint.h>

#include "../util/access.h"
#include "vertex.h"

/* a particle (1.2's effects use 16 of a record's, 1.0's use 32) */
typedef struct FxParticle {
    HgWord   pos[3];            /* relative to the effect's node */
    HgWord   vel[3];
    uint16_t flags;             /* 1 alive */
    const u32a *frames;         /* its frame row (g_fxTables.frameRows), frame k its dword k */
    HgWord   frame;             /* its animation frame (W32_Mark, W32_ParticleFlags) */
    HgWord   size;              /* 1.2's effects: its drawn size (W32_ParticleSize) */
    uint16_t at02a;             /* 1.2's effects */
} FxParticle;

#define FX_MAX_POINTS 32

typedef struct FxRecord {
    struct FxRecord *prev;      /* the list of live effects (g_fxPool.first .. g_fxPool.last, Fx_ListUnlink) */
    struct FxRecord *next;
    uint32_t index;             /* its index in the pool (Fx_FillPool) */
    uint32_t at00c;
    uint16_t flags;             /* bit 0 in use */
    FxParticle points[FX_MAX_POINTS];
    NodePtr  node;              /* its engine node */
    uint32_t update;            /* its update routine */
    uint32_t draw;              /* its draw routine */
    uint32_t startTime;         /* the clock time it started (its age is now minus this) */
    HgWord   endFrame;          /* the frame it ends at (1.0's effects: a count of their own) */
    HgWord   colour;            /* its colour / fade value (1.0's effects: their state) */
    HgWord   size;              /* its size */
    HgWord   vel[3];            /* floats */
    void    *arg;               /* its argument: for a beam a point of its shot's point list (ShotRecord.segments[i]),
                                   for an emitter effect its EmitterParticle */
    /* 1.2's particle effects only */
    DrawVertex quad[4];         /* the particles' square, drawn once per particle (Fx_DrawParticleSquare) */
    HgWord   frame;             /* the effect's frame, -1 none (W32_SetTemplate / W32_Mark) */
    HgWord   scale;             /* the particles' size scale (W32_ParticleScale) */
    HgWord   type;              /* its particle type (the PartSpec.ini type index) */
} FxRecord;

/* a particle's screen point (0x10 bytes; the 1.2 draws' local points[8], sorted by depth for
   Fx_DrawParticleSquare) */
typedef struct FxScreenPoint {
    HgWord x, y, z;
    uint32_t shown;             /* 0: off the screen */
} FxScreenPoint;
typedef char FxScreenPoint_Size[sizeof(FxScreenPoint) == 0x10 ? 1 : -1];

/* the one conversion of a dword or byte pointer to an effect record */
#define FXPTR(x) ((FxPtr)(uintptr_t)(x))

#endif
