#include "emitter_set.h"
#include "../data/emitter.h"
#include "../world/str_compare.h"
#include "../render/render_defs_3.h"
#include "../data/consts10.h"
#include "../data/records10.h"
#include "../crt/str_compare.h"

#define RECORD(index) EMITTER_AT(index)
/* A 32-bit int stored as a float, as fild + fstp did. */
#define INT_AS_FLOAT(dst, src, srcoff) (dst).f32 = (float)S32(src, srcoff)

// FUNCTION: HGSIM 0x100d867b
void __cdecl Emitter_Set(const uint8_t *src, int index)
{
    const EmitterChunk *ch = (const EmitterChunk *)(const void *)src;
    Emitter *rec;
    uint32_t flags;
    int k;

    if (index < 0 || index >= 9)
        return;
    rec = RECORD(index);
    flags = ch->flags;
    if (flags & 1)
        rec->at008.u32 = ch->at008;
    else
        rec->at008.u32 = 0;
    if (flags & 2) {
        rec->pos[0].f32 = (float)ch->pos[0];
        rec->pos[1].f32 = (float)ch->pos[1];
        rec->pos[2].f32 = (float)ch->pos[2];
    }
    if (flags & 4)
        Mem_Move(rec->colours, ch->colours, sizeof(rec->colours));
    if (flags & 8)
        rec->at098.u32 = ch->at098;
    else
        rec->at098.u32 = 1;
    if (flags & 0x10)
        rec->at09c.u32 = ch->at09c;
    else
        rec->at09c.u32 = 1;
    if (flags & 0x20)
        rec->at0a8.u32 = ch->at0a8;
    else
        rec->at0a8.u32 = 0;
    if (flags & 0x40) {
        rec->at0ac[0].f32 = (float)ch->at0ac[0];
        rec->at0ac[1].f32 = (float)ch->at0ac[1];
        rec->at0ac[2].f32 = (float)ch->at0ac[2];
    }
    if (flags & 0x80)
        rec->at0b8.f32 = (float)ch->at0b8;
    if (flags & 0x100) {
        rec->at0bc.u32 = ch->at0bc;
        for (k = 0; k < 6; k++)
            rec->at0c0[k].f32 = (float)ch->at0c0[k];
    }
    if (flags & 0x200)
        for (k = 0; k < 6; k++)
            rec->at0d8[k].f32 = (float)ch->at0d8[k];
    if (flags & 0x400)
        rec->at0f0.u32 = ch->at0f0;
    else
        rec->at0f0.u32 = 0;
}

// FUNCTION: HGSIM 0x100d8936
void __cdecl Emitter_SetAll(const uint8_t *src)
{
    uint32_t flags = U32(src, 4);
    uint32_t defaultY;
    int i, k;

    if (U32(src, 0) != 2) {
        g_emitters.state = 1;
        defaultY = 0xc61c4000u;
    } else {
        g_emitters.state = 2;
        defaultY = 0xc59c4000u;
    }
    g_emitters.on = 1;
    for (i = 0; i < 9; i++) {
        Emitter *rec = RECORD(i);

        rec->state.u32 = g_emitters.state;
        if (flags & 1)
            Mem_Move(rec->colours, src + 8, sizeof(rec->colours));
        if (flags & 2) {
            rec->at0bc.u32 = U32(src, 0x88);
            for (k = 0; k < 6; k++)
                INT_AS_FLOAT(rec->at0c0[k], src, 0x8c + k * 4);
        } else {
            rec->at0bc.u32 = 0;
            for (k = 0; k < 6; k++)
                rec->at0c0[k].u32 = 0;
        }
        if (flags & 4) {
            INT_AS_FLOAT(rec->at0b8, src, 0xb0);
            rec->rate.f32 = (float)((double)rec->at0b8.f32 / (double)g_callsK181);
        } else {
            rec->at0b8.u32 = 0x41600000u;
            rec->rate.f32 = (float)((double)rec->at0b8.f32 / (double)g_callsK181);
        }
        if (flags & 8) {
            INT_AS_FLOAT(rec->at0ac[0], src, 0xa4);
            INT_AS_FLOAT(rec->at0ac[1], src, 0xa8);
            INT_AS_FLOAT(rec->at0ac[2], src, 0xac);
        } else {
            rec->at0ac[0].u32 = 0;
            rec->at0ac[1].u32 = defaultY;
            rec->at0ac[2].u32 = 0;
        }
    }
    for (k = 0; k < 9; k++)
        if (flags & (0x10000u << k))
            Emitter_Set(src + 0xb4 + (uint32_t)k * 0xf4u, k);
}
