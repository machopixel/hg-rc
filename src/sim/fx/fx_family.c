/*
 * What 1.2's particle families share. 1.2 repeats this code in every spawn and draw callback; here it is written once
 * (each helper notes the 1.2 code it stands for).
 */
#include "fx_switch.h"
#include "../data/fxdata.h"
#include "fx_new.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../hud/render_submit.h"
#include "../data/effects.h"
#include "../data/renderstate.h"
#include "../data/records10.h"

/* 1.2 0x1011e9d0: the particle size factors (24 floats; 23 of 1.0, the last 2.0) */
const uint32_t g_w32_1011e9d0[24] = {
    0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000,
    0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000,
    0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x40000000,
};

/*
 * A new effect's 16 particles start without a frame (0xffffffff). 1.2 bug repaired: 1.2 runs
 * this loop 0x20 times over the 16 particles; its 16 writes too many land on the effect's own velocity and corner
 * template and on the x position of the first 12 particles of the next effect in the pool.
 */
static void W32_ResetParticles(FxPtr rec)
{
    int32_t i;

    for (i = 0; i < 16; i++)
        rec->points[i].frame.u32 = 0xffffffffu;
}

FxPtr W32_NewSystem(FxUpdateRt update, FxDrawRt draw, void *arg, int force, int32_t type)
{
    FxPtr rec;

    if ((int32_t)(g_fxCount + 1) >= (int32_t)g_fxPool.capacity)
        return 0;
    rec = Fx_New(update, draw, (void *)(arg), force);
    if (rec == 0)
        return 0;
    rec->flags = 1;
    rec->type.u32 = (uint32_t)type;
    rec->frame.u32 = 0xffffffffu;
    W32_ResetParticles(rec);
    rec->scale.u32 = 0;
    if (g_w32_1011e700[type].count != 0) {
        switch (g_w32_1011e700[type].order) {
        case 1:
            rec->frame.u32 = 0;
            break;
        case 2:
            rec->frame.u32 = (uint32_t)Rand_Mod((int)g_w32_1011e700[type].count);
            break;
        default:
            rec->frame.u32 = 0xffffffffu;
            break;
        }
    }
    return rec;
}

uint32_t W32_ParticleFlags(FxPtr rec, int32_t i, uint32_t plain)
{
    int32_t type = rec->type.s32, frame;
    const W32Type *t = &g_w32_1011e700[type];

    if (t->group < 1)
        return plain;
    if ((int32_t)t->count > 1) {
        frame = -1;
        if ((rec->flags & 4) != 0 && i >= 0) {
            frame = rec->points[i].frame.s32;
        } else if (rec->frame.s32 >= 0) {
            frame = rec->frame.s32 + 1;
            if (frame >= (int32_t)t->count) {
                switch (t->loop) {
                case 1:
                    frame = 0;
                    break;
                case 2:
                    frame = (int32_t)t->count - 1;
                    break;
                default:
                    rec->frame.u32 = 0xffffffffu;
                    rec->flags = (uint16_t)(rec->flags | 2);
                    return 0;
                }
            }
            rec->frame.u32 = (uint32_t)frame;
        }
        if (frame < 0)
            frame = Rand_Mod((int)t->count);
        if (i >= 0)
            rec->points[i].frame.u32 = (uint32_t)frame;
    }
    return (uint32_t)t->group | 0x7000;
}

int32_t W32_ParticleScale(FxPtr rec, int32_t size)
{
    const W32Type *t = &g_w32_1011e700[rec->type.s32];
    float f, scale = rec->scale.f32;

    f = (float)((double)(float)size * (double)t->size);
    f = (float)((double)f * (double)*(const w32fa *)&g_w32_1011e9d0[Rand_Mod(0x18)]);
    if (f < 1.0f)
        f = 1.0f;
    if (g_w32_1014b58c != 0 && (scale < 0.0f || scale > 0.0f))   /* fcomp 0.0 / test ah, 0x40 */
        f = (float)((double)f * (double)scale);
    else
        f = (float)((double)f * (double)g_camera->fov.f32);
    return Render_Ftol((double)f);
}

int32_t W32_ParticleSize(FxPtr rec, int32_t size)
{
    size = W32_ParticleScale(rec, size);
    if (size < 1)
        size = g_w32_1011e700[rec->type.s32].size >> 1;
    return size;
}

void W32_SetTemplate(FxPtr rec)
{
    const W32Type *t = &g_w32_1011e700[rec->type.s32];
    static const uint32_t kUv[8] = {0, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0, 0, 0};
    int32_t k;

    for (k = 0; k < 4; k++) {
        rec->quad[k].light = t->intensity;
        rec->quad[k].colour.b[0] = t->red;
        rec->quad[k].colour.b[1] = t->green;
        rec->quad[k].colour.b[2] = t->blue;
        rec->quad[k].colour.b[3] = t->unused;
        rec->quad[k].specular = 0xff000000u;
        rec->quad[k].u.u32 = kUv[k * 2];
        rec->quad[k].v.u32 = kUv[k * 2 + 1];
        rec->quad[k].z.u32 = 0x3f800000u;
        rec->quad[k].rhw.u32 = 0x3f800000u;
    }
}
