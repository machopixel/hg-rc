#include "palette_load.h"
#include "../data/emitter.h"
#include "../hud/weapon_muzzle.h"
#include "fx_move.h"
#include "../world/collide_segment.h"
#include "../gfx/lzw_add.h"
#include "../ai/segment_compute.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../weapon/weapon_fire.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/consts10.h"
#include "../data/records10.h"
#include "fx_new_3.h"

/* One spread value: unchanged when it equals [0x1012bd60] (or is NaN), else random(trunc v) - trunc v / 2. */
static float W8z_Spread(float v)
{
    int32_t r;

    if (v < g_effectsKZero || v > g_effectsKZero) {
        r = Rand_Mod(W8z_Ftol((double)v));
        r = (int32_t)((uint32_t)r - (uint32_t)(W8z_Ftol((double)v) >> 1));
        v = (float)r;
    }
    return v;
}

// FUNCTION: HGSIM 0x100d82f6
void __cdecl Emitter_TickAll(void)
{
    Emitter *e;
    int32_t count;
    int32_t k;
    int i;
    float sx, sy, sz;
    float x, y, z;
    uint32_t mode;

    if (g_frameTime == 0 || g_emitters.on == 0)
        return;
    for (i = 0; i < 9; i++) {
        e = EMITTER_AT(i);
        if (e->state.u32 == 0)
            continue;
        e->accum.f32 =
            (float)((double)((s32a)g_frameTime) * (double)e->rate.f32 + (double)e->accum.f32);
        count = W8z_Ftol((double)e->accum.f32);
        if (count == 0)
            continue;
        e->accum.f32 = (float)((double)e->accum.f32 - (double)count);
        mode = g_emitters.state;
        if (mode != 1 && mode != 2)
            continue;
        for (k = 0; k < count; k++) {
            sx = W8z_Spread(e->at0d8[3].f32);
            sy = W8z_Spread(e->at0d8[4].f32);
            sz = W8z_Spread(e->at0d8[5].f32);
            z = (float)(((double)e->pos[2].f32 + (double)sz) + (double)g_camera->z);
            y = (float)(((double)e->pos[1].f32 + (double)sy) + (double)g_camera->y);
            x = (float)(((double)e->pos[0].f32 + (double)sx) + (double)g_camera->x);
            if (mode == 1)
                Fx_NewMuzzleFlash(x, y, z, e->at0ac[0].f32, e->at0ac[1].f32, e->at0ac[0].f32, (void *)e);
            else
                Fx_NewTracer(Bits_OfFloat(x), Bits_OfFloat(y), Bits_OfFloat(z), e->at0ac[0].f32, e->at0ac[1].f32, e->at0ac[0].f32, (void *)e);
        }
    }
}
