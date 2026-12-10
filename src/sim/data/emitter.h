/* The nine particle emitters of g_initBlocks (0x80c bytes each):
   Emitter_Init sets them up, Emitter_Set / Emitter_SetAll fill them from a world chunk by flags, Emitter_Tick emits.
   Fields written as words and read as floats are HgWords; atNNN: meaning not clear yet. */
#ifndef HG_SIM_DATA_EMITTER_H
#define HG_SIM_DATA_EMITTER_H

#include <stddef.h>
#include <stdint.h>
#include "../util/access.h"

#define EMITTER_PARTICLES 0x2d

/* one particle slot (0x24 bytes) */
typedef struct Emitter Emitter;
typedef struct EmitterParticle {
    uint32_t index;             /* +0x0 */
    uint32_t at004;             /* +0x4: -1 free */
    uint32_t at008[3];          /* +0x8 */
    HgWord drift[3];            /* +0x14: floats added to the effect's velocity each move (Fx_MoveOrDrop*; the
                                   tracer: random -250..249 in x and z) */
    Emitter *owner;             /* +0x20: its emitter */
} EmitterParticle;

struct Emitter {
    HgWord state;               /* +0x0: 0 off, else g_emitters.state */
    uint32_t at004;
    HgWord at008;               /* +0x8 (flag 1) */
    HgWord pos[3];              /* +0xc (flag 2: ints as floats) */
    uint8_t colours[0x80];      /* +0x18 (flag 4) */
    HgWord at098;               /* +0x98 (flag 8, else 1) */
    HgWord at09c;               /* +0x9c (flag 0x10, else 1) */
    uint8_t at0a0[8];
    HgWord at0a8;               /* +0xa8 (flag 0x20, else 0) */
    HgWord at0ac[3];            /* +0xac (flag 0x40) */
    HgWord at0b8;               /* +0xb8 (flag 0x80) */
    HgWord at0bc;               /* +0xbc (flag 0x100) */
    HgWord at0c0[6];            /* +0xc0 (flag 0x100) */
    HgWord at0d8[6];            /* +0xd8 (flag 0x200); [3..5] (+0xe4): the particles' random spread */
    HgWord at0f0;               /* +0xf0 (flag 0x400, else 0) */
    HgWord accum;               /* +0xf4: particles owed */
    HgWord rate;                /* +0xf8: particles per tick */
    EmitterParticle particles[EMITTER_PARTICLES]; /* +0xfc */
    uint32_t count;             /* +0x750: EMITTER_PARTICLES */
    uint32_t depth;             /* +0x754: the free stack's depth */
    uint32_t stack[EMITTER_PARTICLES]; /* +0x758: free particle indexes */
};

#if UINTPTR_MAX == 0xffffffffu
typedef char EmitterParticle_Size[sizeof(EmitterParticle) == 0x24 ? 1 : -1];
#endif
#if UINTPTR_MAX == 0xffffffffu
#endif

/* An emitter's settings in the world file (Emitter_Set's src, 0xf4 bytes; Emitter_SetAll holds 9 after its 0xb4-byte
   head): the Emitter's own layout up to +0xf4, with integers where the Emitter has floats
   (pos, at0ac, at0b8, at0c0, at0d8), and flags saying which fields are set. */
typedef struct EmitterChunk {
    uint32_t tag;               /* +0x0 */
    uint32_t flags;             /* +0x4 */
    uint32_t at008;
    int32_t pos[3];             /* +0xc */
    uint8_t colours[0x80];      /* +0x18 */
    uint32_t at098;
    uint32_t at09c;
    uint8_t at0a0[8];
    uint32_t at0a8;
    int32_t at0ac[3];
    int32_t at0b8;
    uint32_t at0bc;
    int32_t at0c0[6];
    int32_t at0d8[6];
    uint32_t at0f0;
} EmitterChunk;
typedef char EmitterChunk_Size[sizeof(EmitterChunk) == 0xf4 ? 1 : -1];

#define EMITTER_AT(i) (&g_initBlocks[(i)])

#endif
