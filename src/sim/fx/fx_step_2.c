#include "fx_step_2.h"
#include "../data/segment.h"
#include "../fx/fx_switch.h"
#include "../data/scenenode.h"
#include "fx_new.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "../util/util.h"
#include "vec_length.h"
#include "../gear/camera_set.h"
#include "node_set.h"
#include "../world/node_world.h"
#include "../world/node_set.h"
#include "fx_step.h"
#include "../hud/fx_draw.h"
#include "../weapon/blast_damage.h"
#include "../gear/obj_tree.h"
#include "../data/effects.h"
#include "../data/fxdata.h"
#include "../data/renderconst.h"
#include "../data/renderstate.h"
#include "../data/sim9.h"
#include "../data/records10.h"
#include "fx_spawn.h"
#include "../util/math_atan.h"
#include "../util/vec_length.h"
#include "../world/node_move.h"
#include "../world/node_set_3.h"
static const float g_render181 = 181.0f;  /* (was 0x1012b960) */

#define NODE(obj) NPTR((obj)->node)
#define AGE(obj) ((int32_t)(g_simTime - (obj)->startTime))

/* The end of every update: the effect is no longer alive. */
static int32_t Expire(FxPtr obj)
{
    obj->flags = (uint16_t)(obj->flags & 0xfffe);
    Node_UnlinkTree(NODE(obj));
    return 0;
}

/* Moves the node by (+0x56e, +0x572 + random 0..9, +0x576); +0x576 is read before the random number. */
static void Drift(FxPtr obj)
{
    float dz = obj->vel[2].f32;
    int32_t r = Rand_Mod(10);

    Node_MoveLocal(NODE(obj), obj->vel[0].f32, (float)((double)r + (double)obj->vel[1].f32), dz);
    Node_Update(NODE(obj));
}

/* trunc(age / div * [0x1012b954]) as the runtime's _ftol does it. */
static int32_t Step(int32_t age, const float *div)
{
    return Render_Ftol((double)age / (double)*div * (double)g_render15);
}

/* f = (float)(r + f) */
static void AddInt(HgWord *v, int32_t r)
{
    v->f32 = (float)((double)r + (double)v->f32);
}

// FUNCTION: HGSIM 0x10090f71
int32_t __cdecl Fx_StepTrailEnd(FxPtr obj)
{
    Segment *src = obj->arg;

    if (AGE(obj) > obj->endFrame.s32) {
        Fx_SpawnEffect((uint32_t)-2, 0, 0x49, Float_OfBits(obj->points[0].pos[0].u32), Float_OfBits(obj->points[0].pos[1].u32), Float_OfBits(obj->points[0].pos[2].u32), 0, 0, 0, 0, 0, 0);
        Node_UnlinkTree(NODE(obj));
        obj->flags = (uint16_t)(obj->flags & 0xfffe);
        return 0;
    }
    obj->points[0].pos[0].u32 = src->endX.u32;
    obj->points[0].pos[1].u32 = src->endY.u32;
    obj->points[0].pos[2].u32 = src->endZ.u32;
    Node_RelinkMovedTree(NODE(obj));
    Node_SetLocalPosition(NODE(obj), obj->points[0].pos[0].u32, obj->points[0].vel[1].u32, obj->points[0].vel[2].u32);
    Node_Update(NODE(obj));
    return 1;
}

// FUNCTION: HGSIM 0x10092a71
int32_t __cdecl Fx_StepDrift(FxPtr obj)
{
    int32_t age = AGE(obj);
    int32_t i, k;

    if (age > obj->endFrame.s32)
        return Expire(obj);
    Drift(obj);
    k = Render_Ftol((double)age / (double)obj->endFrame.s32 * (double)g_render15);
    obj->size.u32 = g_fxTables.shrinkA[k];
    obj->colour.u32 = 0xfe;
    for (i = 0; i < 0x10; i++) {
        FxParticle *p = &obj->points[i];

        p->pos[0].f32 = (float)((double)p->pos[0].f32 + (double)p->vel[0].f32);
        p->pos[1].f32 = (float)((double)p->pos[1].f32 + (double)p->vel[1].f32);
        p->pos[2].f32 = (float)((double)p->pos[2].f32 + (double)p->vel[2].f32);
    }
    return 1;
}

// FUNCTION: HGSIM 0x10093ce7
int32_t __cdecl Fx_StepDriftColour(FxPtr obj)
{
    int32_t age = AGE(obj);
    int32_t i, k;

    if (age > 0xb5)
        return Expire(obj);
    Drift(obj);
    k = Step(age, &g_render181);
    obj->size.u32 = g_fxTables.shrinkB[k];
    for (i = 0; i < 0x10; i++) {
        FxParticle *p = &obj->points[i];

        p->frame.u32 = p->frames[k];   /* frame k of its row */
        AddInt(&p->pos[0], Rand_Mod(0x64) - 0x32);
        AddInt(&p->pos[1], Rand_Mod(0x14) - 0xa);
        AddInt(&p->pos[2], Rand_Mod(0x64) - 0x32);
    }
    return 1;
}

// FUNCTION: HGSIM 0x10094423
int32_t __cdecl Fx_StepDriftLong(FxPtr obj)
{
    int32_t age = AGE(obj);
    int32_t i, k;

    if (age > 0x21f)
        return Expire(obj);
    Drift(obj);
    k = Step(age, &g_render543);
    obj->colour.u32 = g_fxTables.shadeC[k];
    obj->size.u32 = g_fxTables.shrinkB[k];
    for (i = 0; i < 0x10; i++) {
        FxParticle *p = &obj->points[i];

        AddInt(&p->pos[0], Rand_Mod(0x14) - 0xa);
        AddInt(&p->pos[1], Rand_Mod(0x14) - 0xa);
        AddInt(&p->pos[2], Rand_Mod(0x14) - 0xa);
    }
    return 1;
}

// FUNCTION: HGSIM 0x10094c2a
int32_t __cdecl Fx_StepDriftJitter(FxPtr obj)
{
    int32_t age = AGE(obj);
    int32_t i;

    if (age > 0x16a)
        return Expire(obj);
    Drift(obj);
    obj->colour.u32 = *((g_fxFades.fade15) + Step(age, &g_render362));
    for (i = 0; i < 0x10; i++) {
        FxParticle *p = &obj->points[i];

        AddInt(&p->pos[0], Rand_Mod(0x3c) - 0x1e);
        AddInt(&p->pos[1], Rand_Mod(0x3c) - 0x1e);
        AddInt(&p->pos[2], Rand_Mod(0x3c) - 0x1e);
    }
    return 1;
}

/* f = (float)(random(6n) - 3n + (float)(f + base)) with n = +0x566 */
static void Scatter(FxPtr obj, HgWord *v, uint32_t base)
{
    float t = (float)((double)v->f32 + (double)Float_OfBits(base));
    int32_t r = (int32_t)((uint32_t)Rand_Mod((int32_t)(obj->colour.u32 * 6u)) - obj->colour.u32 * 3u);

    v->f32 = (float)((double)r + (double)t);
}

// FUNCTION: HGSIM 0x1009524d
int32_t __cdecl Fx_StepDriftAttached(FxPtr obj)
{
    int32_t age = AGE(obj);
    uint32_t x, y, z;
    int32_t i;

    if (age > 0xb5)
        return Expire(obj);
    Drift(obj);
    obj->colour.u32 = *((g_fxTables.fadeF0) + Step(age, &g_render181));
    obj->size.u32 = 1;
    Node_GetPosition(NODE(obj), &x, &y, &z);
    for (i = 0; i < 0x10; i++) {
        FxParticle *p = &obj->points[i];

        Scatter(obj, &p->pos[0], x);
        Scatter(obj, &p->pos[1], y);
        Scatter(obj, &p->pos[2], z);
    }
    return 1;
}
