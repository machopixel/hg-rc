/* 1.2's explosions: tracer (type 12, replaces 1.0's Fx_NewSmoke), missile (10, Fx_NewDustFast), grenade (8,
   Fx_NewTrailScatter), the grenade's bounce dust (types 17..20, new in 1.2), smoke (7, Fx_NewTrail), gun (6, from
   1.2's 0x100bb425), skate dust (5, Fx_NewTrailA), shockwave (4, Fx_NewDebris) and sparks / puffs (13..16,
   Fx_NewBurst). */
#include "../data/segment.h"
#include "fx_switch.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../data/fxrecord.h"
#include "../gear/obj_tree.h"
#include "../hud/render_submit.h"
#include "../world/collide_segment.h"
#include "vec_length.h"
#include <stdint.h>
#include "../ai/segment_advance.h"
#include "../gear/camera_set.h"
#include "node_set.h"
#include "../world/node_world.h"
#include "../world/node_set.h"
#include "palette_load.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../data/effects.h"
#include "../data/fxdata.h"
#include "../data/renderstate.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../util/math_atan.h"
#include "../util/segment_advance.h"
#include "../util/vec_length.h"
#include "../world/box_set.h"
#include "../world/node_move.h"
#include "../world/node_set_3.h"
#include "../view/view_transform.h"

#define W32T_NODE(rec) NPTR((rec)->node)

static uint32_t W32t_Bits(float f)
{
    return *(uint32_t *)&f;
}

// FUNCTION: HGSIM12 0x10083dde
int __cdecl Tracer_Update(FxPtr rec)
{
    if ((int32_t)(g_simTime - rec->startTime) <= 0x16 && (rec->flags & 2) == 0) {
        Node_MoveLocal(W32T_NODE(rec), rec->vel[0].f32, rec->vel[1].f32, rec->vel[2].f32);
        Node_Update(W32T_NODE(rec));
        rec->colour.u32 = 0x1f;
        return 1;
    }
    Node_UnlinkTree(W32T_NODE(rec));
    rec->flags = (uint16_t)(rec->flags & 0xfff8);
    return 0;
}

// FUNCTION: HGSIM12 0x10083e8a
int __cdecl Tracer_Draw(FxPtr rec)
{
    FxScreenPoint points[8];
    uint32_t px, py, pz, flags = 0;
    float x, y, z, a, c;
    int32_t i;

    if (rec == 0)
        return 0;
    Node_GetPosition(W32T_NODE(rec), &px, &py, &pz);
    /* 1.2 projects (0, 0, node z) with x and y in the same variable; the result is not used */
    a = 0.0f;
    c = *(float *)&pz;
    View_TransformPoint(&a, &a, &c);
    for (i = 0; i < 8; i++) {
        x = (float)((double)rec->points[i].pos[0].f32 + (double)*(float *)&px);
        y = (float)((double)rec->points[i].pos[1].f32 + (double)*(float *)&py);
        z = (float)((double)rec->points[i].pos[2].f32 + (double)*(float *)&pz);
        points[i].shown = 0;
        if (View_TransformPoint(&x, &y, &z) == 0)
            continue;
        flags = W32_ParticleFlags(rec, i, rec->colour.u32);
        if (flags == 0)
            return 0;
        rec->points[i].size.u32 = (uint32_t)W32_ParticleSize(rec, 1);
        points[i].x.f32 = x;
        points[i].y.f32 = y;
        points[i].z.f32 = z;
        points[i].shown = 1;
    }
    Fx_DrawParticleSquare(rec, (uint8_t *)points, flags, i);
    return 1;
}

float W32_InSight(float x, float y, float z)
{
    Segment seg;
    MdlPtr hit;
    float vx, vy, vz, d;
    double full;

    vx = (float)((double)x - (double)g_camera->x);
    vy = (float)((double)y - (double)g_camera->y);
    vz = (float)((double)z - (double)g_camera->z);
    full = Vec_Length(vx, vy, vz);
    d = (float)full;
    if (!(full > (double)g_camera->farPlane.f32)) {       /* fcomp / test ah, 0x41: within reach */
        float tx = x, ty = y, tz = z;

        if (View_TransformPoint(&tx, &ty, &tz) != 0) {
            Box_Set(&seg, x, y, z, g_camera->x, g_camera->y, g_camera->z);
            Segment_ComputeLength(&seg);
            hit = 0;
            if (Collide_SegmentCells(&seg, &hit, -1) == 0)
                return d;
        }
    }
    return 0.0f;
}

FxPtr W32_Explosion(float x, float y, float z, float dx, float dy, float dz, int32_t type, FxUpdateRt update,
                       FxDrawRt draw, int speed100, double vdiv, double sdiv, float *step)
{
    MdlPtr block; FxPtr rec;
    float dist = W32_InSight(x, y, z);

    if (!(dist < 0.0f || dist > 0.0f))               /* fcomp 0.0 / test ah, 0x40 */
        return 0;
    rec = W32_NewSystem(update, draw, 0, 0, type);
    if (rec == 0)
        return 0;
    rec->scale.f32 = (float)((double)g_fxScale / (double)dist / 4.0);
    W32_SetTemplate(rec);
    block = (rec->node)->object;
    if (speed100)
        block->bounds[0].radius.f32 = (float)Vec_Length((float)((double)dx * 100.0), (float)((double)dy * 100.0),
                                                 (float)((double)dz * 100.0));
    else
        block->bounds[0].radius.f32 = (float)Vec_Length(dx, dy, dz);
    block->bounds[0].world[0].f32 = x;
    block->bounds[0].world[1].f32 = y;
    block->bounds[0].world[2].f32 = z;
    block->bounds[0].local[0].u32 = 0;
    block->bounds[0].local[1].u32 = 0;
    block->bounds[0].local[2].u32 = 0;
    rec->vel[0].f32 = (float)((double)dx / vdiv);
    rec->vel[1].f32 = (float)((double)dy / vdiv);
    rec->vel[2].f32 = (float)((double)dz / vdiv);
    step[0] = (float)((double)dx / sdiv);
    step[1] = (float)((double)dy / sdiv);
    step[2] = (float)((double)dz / sdiv);
    Node_RelinkMovedTree(W32T_NODE(rec));
    Node_SetLocalPosition(W32T_NODE(rec), W32t_Bits(x), W32t_Bits(y), W32t_Bits(z));
    Node_Update(W32T_NODE(rec));
    g_fxCount = g_fxCount + 1;
    rec->startTime = g_simTime;
    return rec;
}

// FUNCTION: HGSIM12 0x10084362
void __cdecl Tracer_Start(float x, float y, float z, float dx, float dy, float dz)
{
    FxParticle *p; FxPtr rec;
    float step[3], ax, ay, az;
    int32_t i;

    rec = W32_Explosion(x, y, z, dx, dy, dz, 12, FxUpdateRt_Of(RT_Tracer_Update),
                        FxDrawRt_Of(RT_Tracer_Draw), 1, 8.0, 8.0, step);
    if (rec == 0)
        return;
    ax = step[0];
    ay = step[1];
    az = step[2];
    for (i = 0; i < 8; i++) {
        p = &rec->points[i];
        p->flags = 1;
        ax = (float)((double)ax + (double)step[0]);
        ay = (float)((double)ay + (double)step[1]);
        az = (float)((double)az + (double)step[2]);
        p->pos[0].f32 = ax;
        p->pos[1].f32 = ay;
        p->pos[2].f32 = az;
    }
    rec->at00c = 1;
}

// FUNCTION: HGSIM12 0x10081afb
int __cdecl MissileBlast_Update(FxPtr rec)
{
    int32_t age = (int32_t)(g_simTime - rec->startTime), r;

    if (age <= 0x6e && (rec->flags & 2) == 0) {
        r = Rand_Mod(10);
        Node_MoveLocal(W32T_NODE(rec), rec->vel[0].f32, (float)((double)r + (double)rec->vel[1].f32),
                     rec->vel[2].f32);
        Node_Update(W32T_NODE(rec));
        rec->colour.u32 = g_fxTables.smokeShade[(uint32_t)Render_Ftol((double)age / 110.0 * 15.0)];
        return 1;
    }
    Node_UnlinkTree(W32T_NODE(rec));
    rec->flags = (uint16_t)(rec->flags & 0xfff8);
    return 0;
}

// FUNCTION: HGSIM12 0x10081bdc
int __cdecl MissileBlast_Draw(FxPtr rec)
{
    FxScreenPoint points[8];
    uint32_t px, py, pz, flags = 0;
    float hx, hy, hz, x, y, z, x2, y2, z2, a, c;
    int32_t i, size;

    if (rec == 0)
        return 0;
    Node_GetPosition(W32T_NODE(rec), &px, &py, &pz);
    hx = (float)((double)rec->vel[0].f32 / 10.0);
    hy = (float)((double)rec->vel[1].f32 / 10.0);
    hz = (float)((double)rec->vel[2].f32 / 10.0);
    a = 0.0f;
    c = *(float *)&pz;
    View_TransformPoint(&a, &a, &c);
    if (!(c > 20000.0f)) {                          /* fcomp / test ah, 0x41 */
        for (i = 0; i < 8; i++) {
            x = (float)((double)rec->points[i].pos[0].f32 + (double)*(float *)&px);
            y = (float)((double)rec->points[i].pos[1].f32 + (double)*(float *)&py);
            z = (float)((double)rec->points[i].pos[2].f32 + (double)*(float *)&pz);
            points[i].shown = 0;
            if (View_TransformPoint(&x, &y, &z) == 0)
                continue;
            flags = W32_ParticleFlags(rec, i, rec->colour.u32);
            if (flags == 0)
                return 0;
            size = W32_ParticleSize(rec, 1);
            /* one tenth of the velocity on, projected; 1.2 does not use the result */
            x2 = (float)((double)rec->points[i].pos[0].f32 + (double)*(float *)&px + (double)hx);
            y2 = (float)((double)rec->points[i].pos[1].f32 + (double)*(float *)&py + (double)hy);
            z2 = (float)((double)rec->points[i].pos[2].f32 + (double)*(float *)&pz + (double)hz);
            View_TransformPoint(&x2, &y2, &z2);
            points[i].x.f32 = x;
            points[i].y.f32 = y;
            points[i].z.f32 = z;
            points[i].shown = 1;
            rec->points[i].size.u32 = (uint32_t)size;
        }
    } else {
        for (i = 0; i < 8; i++) {
            x = (float)((double)rec->points[i].pos[0].f32 + (double)*(float *)&px);
            y = (float)((double)rec->points[i].pos[1].f32 + (double)*(float *)&py);
            z = (float)((double)rec->points[i].pos[2].f32 + (double)*(float *)&pz);
            points[i].shown = 0;
            if (View_TransformPoint(&x, &y, &z) == 0)
                continue;
            flags = W32_ParticleFlags(rec, i, rec->colour.u32);
            if (flags == 0)
                return 0;
            size = W32_ParticleSize(rec, 1);
            points[i].x.f32 = x;
            points[i].y.f32 = y;
            points[i].z.f32 = z;
            points[i].shown = 1;
            rec->points[i].size.u32 = (uint32_t)size;
        }
    }
    Fx_DrawParticleSquare(rec, (uint8_t *)points, flags, i);
    return 1;
}

// FUNCTION: HGSIM12 0x10082556
void __cdecl MissileBlast_Start(float x, float y, float z, float dx, float dy, float dz)
{
    FxParticle *p; FxPtr rec;
    float step[3], ax, ay, az;
    int32_t i;

    rec = W32_Explosion(x, y, z, dx, dy, dz, 10, FxUpdateRt_Of(RT_MissileBlast_Update),
                        FxDrawRt_Of(RT_MissileBlast_Draw), 0, 8.0, 8.0, step);
    if (rec == 0)
        return;
    ax = step[0];
    ay = step[1];
    az = step[2];
    for (i = 0; i < 8; i++) {
        p = &rec->points[i];
        p->flags = 1;
        ax = (float)((double)ax + (double)step[0]);
        ay = (float)((double)ay + (double)step[1]);
        az = (float)((double)az + (double)step[2]);
        p->pos[0].f32 = (float)((double)Rand_Mod(10) + (double)ax - 5.0);
        p->pos[1].f32 = (float)((double)Rand_Mod(0x32) + (double)ay - 25.0);
        p->pos[2].f32 = (float)((double)Rand_Mod(10) + (double)az - 5.0);
    }
    rec->type.u32 = 10;
    rec->at00c = 1;
}

// FUNCTION: HGSIM12 0x1007ffb3
int __cdecl GrenadeBlast_Update(FxPtr rec)
{
    int32_t age = (int32_t)(g_simTime - rec->startTime), r, i;
    FxParticle *p;

    if (age <= 0x16a && (rec->flags & 2) == 0) {
        r = Rand_Mod(10);
        Node_MoveLocal(W32T_NODE(rec), rec->vel[0].f32, (float)((double)r + (double)rec->vel[1].f32),
                     rec->vel[2].f32);
        Node_Update(W32T_NODE(rec));
        rec->colour.u32 = *((uint8_t *)(((uint8_t *)g_fxFades.fade15) + ((uint32_t)Render_Ftol((double)age / 362.0 * 15.0))));
        for (i = 0; i < 8; i++) {
            p = &rec->points[i];
            p->pos[0].f32 = (float)((double)(Rand_Mod(0x3c) - 0x1e) + (double)p->pos[0].f32);
            p->pos[1].f32 = (float)((double)(Rand_Mod(0x3c) - 0x1e) + (double)p->pos[1].f32);
            p->pos[2].f32 = (float)((double)(Rand_Mod(0x3c) - 0x1e) + (double)p->pos[2].f32);
        }
        return 1;
    }
    Node_UnlinkTree(W32T_NODE(rec));
    rec->flags = (uint16_t)(rec->flags & 0xfff8);
    return 0;
}

// FUNCTION: HGSIM12 0x1008011d
int __cdecl GrenadeBlast_Draw(FxPtr rec)
{
    FxScreenPoint points[8];
    uint32_t px, py, pz, flags = 0;
    float hx, hy, hz, x, y, z;
    int32_t i, size;

    if (rec == 0)
        return 0;
    Node_GetPosition(W32T_NODE(rec), &px, &py, &pz);
    /* one tenth of the velocity: 1.2 computes it and does not use it */
    hx = (float)((double)rec->vel[0].f32 / 10.0);
    hy = (float)((double)rec->vel[1].f32 / 10.0);
    hz = (float)((double)rec->vel[2].f32 / 10.0);
    (void)hx;
    (void)hy;
    (void)hz;
    for (i = 0; i < 8; i++) {
        x = (float)((double)rec->points[i].pos[0].f32 + (double)*(float *)&px);
        y = (float)((double)rec->points[i].pos[1].f32 + (double)*(float *)&py);
        z = (float)((double)rec->points[i].pos[2].f32 + (double)*(float *)&pz);
        points[i].shown = 0;
        if (View_TransformPoint(&x, &y, &z) == 0)
            continue;
        flags = W32_ParticleFlags(rec, i, rec->colour.u32);
        if (flags == 0)
            return 0;
        size = W32_ParticleSize(rec, 1);
        points[i].x.f32 = x;
        points[i].y.f32 = y;
        points[i].z.f32 = z;
        points[i].shown = 1;
        rec->points[i].size.u32 = (uint32_t)size;
    }
    Fx_DrawParticleSquare(rec, (uint8_t *)points, flags, i);
    return 1;
}

// FUNCTION: HGSIM12 0x100805dc
void __cdecl GrenadeBlast_Start(float x, float y, float z, float dx, float dy, float dz)
{
    FxParticle *p; FxPtr rec;
    float step[3], ax, ay, az;
    int32_t i;

    rec = W32_Explosion(x, y, z, dx, dy, dz, 8, FxUpdateRt_Of(RT_GrenadeBlast_Update),
                        FxDrawRt_Of(RT_GrenadeBlast_Draw), 0, 256.0, 16.0, step);
    if (rec == 0)
        return;
    ax = step[0];
    ay = step[1];
    az = step[2];
    for (i = 0; i < 8; i++) {
        p = &rec->points[i];
        p->flags = 1;
        ax = (float)((double)ax + (double)step[0]);
        ay = (float)((double)ay + (double)step[1]);
        az = (float)((double)az + (double)step[2]);
        p->pos[0].f32 = (float)((double)(Rand_Mod(0x32) - 0x19) + (double)ax);
        p->pos[1].f32 = (float)((double)(Rand_Mod(0x32) - 0x19) + (double)ay);
        p->pos[2].f32 = (float)((double)(Rand_Mod(0x32) - 0x19) + (double)az);
    }
    rec->at00c = 1;
}

// FUNCTION: HGSIM12 0x10084a87
int __cdecl BounceDust_Update(FxPtr rec)
{
    int32_t age = (int32_t)(g_simTime - rec->startTime), r, k;

    if (age <= 0x5a && (rec->flags & 2) == 0) {
        r = Rand_Mod(10);
        Node_MoveLocal(W32T_NODE(rec), rec->vel[0].f32, (float)((double)r + (double)rec->vel[1].f32),
                     rec->vel[2].f32);
        Node_Update(W32T_NODE(rec));
        k = Render_Ftol((double)age / 90.0 * 3.0);
        rec->colour.u32 = g_fxTables.shadeB[(uint32_t)k];
        rec->size.u32 = g_fxTables.shrinkA[(uint32_t)k];
        return 1;
    }
    Node_UnlinkTree(W32T_NODE(rec));
    rec->flags = (uint16_t)(rec->flags & 0xfff8);
    return 0;
}

// FUNCTION: HGSIM12 0x10084b83
int __cdecl BounceDust_Draw(FxPtr rec)
{
    FxScreenPoint points[8];
    uint32_t px, py, pz, flags = 0;
    float hx, hy, hz, x, y, z, a, c;
    int32_t i, size;
    FxParticle *p;

    if (rec == 0)
        return 0;
    Node_GetPosition(W32T_NODE(rec), &px, &py, &pz);
    /* one tenth of the velocity: 1.2 computes it and does not use it */
    hx = (float)((double)rec->vel[0].f32 / 10.0);
    hy = (float)((double)rec->vel[1].f32 / 10.0);
    hz = (float)((double)rec->vel[2].f32 / 10.0);
    (void)hx;
    (void)hy;
    (void)hz;
    a = 0.0f;
    c = *(float *)&pz;
    View_TransformPoint(&a, &a, &c);
    for (i = 0; i < 8; i++) {
        p = &rec->points[i];
        p->pos[0].f32 = (float)((double)p->pos[0].f32 + (double)p->vel[0].f32);
        p->pos[1].f32 = (float)((double)p->pos[1].f32 + (double)p->vel[1].f32);
        p->pos[2].f32 = (float)((double)p->pos[2].f32 + (double)p->vel[2].f32);
        x = (float)((double)*(float *)&px + (double)p->pos[0].f32);
        y = (float)((double)*(float *)&py + (double)p->pos[1].f32);
        z = (float)((double)*(float *)&pz + (double)p->pos[2].f32);
        points[i].shown = 0;
        if (View_TransformPoint(&x, &y, &z) == 0)
            continue;
        flags = W32_ParticleFlags(rec, i, rec->colour.u32);
        if (flags == 0)
            return 0;
        size = W32_ParticleScale(rec, Render_Ftol((double)(int32_t)(rec->size.u32 * 0x7d0u) / (double)z));
        if (size < 1)
            size = g_w32_1011e700[rec->type.s32].size >> 1;
        if (size >= 1) {
            points[i].x.f32 = x;
            points[i].y.f32 = y;
            points[i].z.f32 = z;
            points[i].shown = 1;
            rec->points[i].size.u32 = (uint32_t)size;
        }
    }
    Fx_DrawParticleSquare(rec, (uint8_t *)points, flags, i);
    return 1;
}

// FUNCTION: HGSIM12 0x1008514d
void __cdecl BounceDust_Start(float x, float y, float z, float dx, float dy, float dz, uint32_t unused, int32_t kind)
{
    MdlPtr block; FxParticle *p; FxPtr rec;
    float dist, ax = 0.0f, ay = 0.0f, az = 0.0f, sx = 0.0f, sy = 0.0f, sz = 0.0f;
    int32_t type = 0x11, i;

    (void)unused;
    dist = W32_InSight(x, y, z);
    if (!(dist < 0.0f || dist > 0.0f))               /* fcomp 0.0 / test ah, 0x40 */
        return;
    if (kind >= 0xf && kind <= 0x1b)
        type = 0x14;
    else if (kind == 0x25 || kind == 0x2d)
        type = 0x13;
    else if ((kind >= 0x21 && kind <= 0x23) || kind == 0x28)
        type = 0x12;
    else
        type = 0x11;
    rec = W32_NewSystem(FxUpdateRt_Of(RT_BounceDust_Update), FxDrawRt_Of(RT_BounceDust_Draw), 0, 0, type);
    if (rec == 0)
        return;
    rec->scale.f32 = (float)((double)g_fxScale / (double)dist / 4.0);
    W32_SetTemplate(rec);
    block = (rec->node)->object;
    block->bounds[0].radius.f32 = (float)Vec_Length(dx, dy, dz);
    block->bounds[0].world[0].f32 = x;
    block->bounds[0].world[1].f32 = y;
    block->bounds[0].world[2].f32 = z;
    block->bounds[0].local[0].u32 = 0;
    block->bounds[0].local[1].u32 = 0;
    block->bounds[0].local[2].u32 = 0;
    rec->vel[0].f32 = (float)(-(double)dx / 5.0);
    rec->vel[1].u32 = 0xc1200000u;                  /* -10.0 */
    rec->vel[2].f32 = (float)(-(double)dz / 5.0);
    Node_RelinkMovedTree(W32T_NODE(rec));
    Node_SetLocalPosition(W32T_NODE(rec), W32t_Bits(x), W32t_Bits(y), W32t_Bits(z));
    Node_Update(W32T_NODE(rec));
    g_fxCount = g_fxCount + 1;
    rec->startTime = g_simTime;
    for (i = 0; i < 8; i++) {
        p = &rec->points[i];
        p->flags = 1;
        ax = (float)((double)ax + (double)sx);
        ay = (float)((double)ay + (double)sy);
        az = (float)((double)az + (double)sz);
        p->pos[0].f32 = (float)((double)Rand_Mod(10) + (double)ax - 5.0);
        p->pos[1].f32 = (float)((double)Rand_Mod(10) + (double)ay - 5.0);
        p->pos[2].f32 = (float)((double)Rand_Mod(10) + (double)az - 5.0);
        p->vel[0].f32 = (float)((double)Rand_Mod(0x28) + (double)rec->vel[0].f32 - 20.0);
        p->vel[1].f32 = (float)((double)Rand_Mod(0x28) + (double)rec->vel[1].f32 - 20.0);
        p->vel[2].f32 = (float)((double)Rand_Mod(0x28) + (double)rec->vel[2].f32 - 20.0);
    }
    rec->type.u32 = (uint32_t)type;
    rec->at00c = 1;
}

// FUNCTION: HGSIM12 0x1007e99d
int __cdecl Smoke_Update(FxPtr rec)
{
    int32_t age = (int32_t)(g_simTime - rec->startTime), r, k, i;
    FxParticle *p;

    if (age <= 0x21f && (rec->flags & 2) == 0) {
        r = Rand_Mod(10);
        Node_MoveLocal(W32T_NODE(rec), rec->vel[0].f32, (float)((double)r + (double)rec->vel[1].f32),
                     rec->vel[2].f32);
        Node_Update(W32T_NODE(rec));
        k = Render_Ftol((double)age / 543.0 * 15.0);
        rec->colour.u32 = g_fxTables.shadeC[(uint32_t)k];
        rec->size.u32 = g_fxTables.shrinkB[(uint32_t)k];
        for (i = 0; i < 8; i++) {
            p = &rec->points[i];
            p->pos[0].f32 = (float)((double)(Rand_Mod(0x14) - 10) + (double)p->pos[0].f32);
            p->pos[1].f32 = (float)((double)(Rand_Mod(0x14) - 10) + (double)p->pos[1].f32);
            p->pos[2].f32 = (float)((double)(Rand_Mod(0x14) - 10) + (double)p->pos[2].f32);
        }
        return 1;
    }
    Node_UnlinkTree(W32T_NODE(rec));
    rec->flags = (uint16_t)(rec->flags & 0xfff8);
    return 0;
}

// FUNCTION: HGSIM12 0x1007eb46
int __cdecl Smoke_Draw(FxPtr rec)
{
    FxScreenPoint points[8];
    uint32_t px, py, pz, flags = 0, c;
    float hx, hy, hz, x, y, z;
    int32_t i, size;

    if (rec == 0)
        return 0;
    Node_GetPosition(W32T_NODE(rec), &px, &py, &pz);
    /* one tenth of the velocity: 1.2 computes it and does not use it */
    hx = (float)((double)rec->vel[0].f32 / 10.0);
    hy = (float)((double)rec->vel[1].f32 / 10.0);
    hz = (float)((double)rec->vel[2].f32 / 10.0);
    (void)hx;
    (void)hy;
    (void)hz;
    for (i = 0; i < 8; i++) {
        x = (float)((double)rec->points[i].pos[0].f32 + (double)*(float *)&px);
        y = (float)((double)rec->points[i].pos[1].f32 + (double)*(float *)&py);
        z = (float)((double)rec->points[i].pos[2].f32 + (double)*(float *)&pz);
        points[i].shown = 0;
        if (View_TransformPoint(&x, &y, &z) == 0)
            continue;
        flags = W32_ParticleFlags(rec, i, 0xf0);
        if (flags == 0)
            return 0;
        size = W32_ParticleScale(rec, Render_Ftol((double)(int32_t)(rec->size.u32 * 0x7d0u) / (double)z));
        if (size < 1)
            size = g_w32_1011e700[rec->type.s32].size >> 1;
        /* the first corner's colour from the 256-entry colour table by the flags. For a textured type the flags are
           group | 0x7000 and 1.2 reads past the table into its scene-object records (a 1.2 bug); here the corner
           keeps the type's own colour like the other three */
        if (flags >= 0x100)
            goto keep;
        c = g_palette[flags];
        rec->quad[0].colour.b[0] = (uint8_t)(c >> 16);
        rec->quad[0].colour.b[1] = (uint8_t)(c >> 8);
        rec->quad[0].colour.b[2] = (uint8_t)c;
    keep:
        points[i].x.f32 = x;
        points[i].y.f32 = y;
        points[i].z.f32 = z;
        points[i].shown = 1;
        rec->points[i].size.u32 = (uint32_t)size;
    }
    Fx_DrawParticleSquare(rec, (uint8_t *)points, flags, i);
    return 1;
}

// FUNCTION: HGSIM12 0x1007f8a9
void __cdecl Smoke_Start(float x, float y, float z, float dx, float dy, float dz)
{
    FxParticle *p; FxPtr rec;
    float step[3], ax, ay, az;
    int32_t i;

    rec = W32_Explosion(x, y, z, dx, dy, dz, 7, FxUpdateRt_Of(RT_Smoke_Update),
                        FxDrawRt_Of(RT_Smoke_Draw), 0, 256.0, 8.0, step);
    if (rec == 0)
        return;
    ax = step[0];
    ay = step[1];
    az = step[2];
    for (i = 0; i < 8; i++) {
        p = &rec->points[i];
        p->flags = 1;
        ax = (float)((double)ax + (double)step[0]);
        ay = (float)((double)ay + (double)step[1]);
        az = (float)((double)az + (double)step[2]);
        p->pos[0].f32 = ax;
        p->pos[1].f32 = ay;
        p->pos[2].f32 = az;
    }
    rec->at00c = 1;
}

// FUNCTION: HGSIM12 0x1007f19f
void __cdecl GunSmoke_Start(float x, float y, float z, float dx, float dy, float dz)
{
    FxParticle *p; FxPtr rec;
    float step[3], ax, ay, az;
    int32_t i;

    rec = W32_Explosion(x, y, z, dx, dy, dz, 6, FxUpdateRt_Of(RT_Smoke_Update),
                        FxDrawRt_Of(RT_Smoke_Draw), 0, 256.0, 8.0, step);
    if (rec == 0)
        return;
    ax = step[0];
    ay = step[1];
    az = step[2];
    for (i = 0; i < 8; i++) {
        p = &rec->points[i];
        p->flags = 1;
        ax = (float)((double)ax + (double)step[0]);
        ay = (float)((double)ay + (double)step[1]);
        az = (float)((double)az + (double)step[2]);
        p->pos[0].f32 = ax;
        p->pos[1].f32 = ay;
        p->pos[2].f32 = az;
    }
    rec->at00c = 1;
}

// FUNCTION: HGSIM12 0x1007dbe7
int __cdecl SkateDust_Update(FxPtr rec)
{
    int32_t age = (int32_t)(g_simTime - rec->startTime), r, k, i, own;
    FxParticle *p;

    if (age <= 0xb5 && (rec->flags & 2) == 0) {
        r = Rand_Mod(10);
        Node_MoveLocal(W32T_NODE(rec), rec->vel[0].f32, (float)((double)r + (double)rec->vel[1].f32),
                     rec->vel[2].f32);
        Node_Update(W32T_NODE(rec));
        k = Render_Ftol((double)age / 181.0 * 15.0);
        rec->size.u32 = g_fxTables.shrinkB[(uint32_t)k];
        own = (rec->flags & 4) == 0;
        for (i = 0; i < 8; i++) {
            p = &rec->points[i];
            /* the particle's frame from its colour row (one of the two at 0x10215b20) by age */
            if (own)
                p->frame.u32 = p->frames[k];
            p->pos[0].f32 = (float)((double)(Rand_Mod(0x64) - 0x32) + (double)p->pos[0].f32);
            p->pos[1].f32 = (float)((double)(Rand_Mod(0x14) - 10) + (double)p->pos[1].f32);
            p->pos[2].f32 = (float)((double)(Rand_Mod(0x64) - 0x32) + (double)p->pos[2].f32);
        }
        return 1;
    }
    Node_UnlinkTree(W32T_NODE(rec));
    rec->flags = (uint16_t)(rec->flags & 0xfff8);
    return 0;
}

// FUNCTION: HGSIM12 0x1007dd89
int __cdecl SkateDust_Draw(FxPtr rec)
{
    FxScreenPoint points[8];
    uint32_t px, py, pz, flags = 0;
    float x, y, z;
    int32_t i, size;

    if (rec == 0)
        return 0;
    Node_GetPosition(W32T_NODE(rec), &px, &py, &pz);
    for (i = 0; i < 8; i++) {
        x = (float)((double)rec->points[i].pos[0].f32 + (double)*(float *)&px);
        y = (float)((double)rec->points[i].pos[1].f32 + (double)*(float *)&py);
        z = (float)((double)rec->points[i].pos[2].f32 + (double)*(float *)&pz);
        points[i].shown = 0;
        if (View_TransformPoint(&x, &y, &z) == 0)
            continue;
        flags = W32_ParticleFlags(rec, i, rec->points[i].frame.u32);
        if (flags == 0)
            return 0;
        size = W32_ParticleScale(rec, Render_Ftol((double)(int32_t)(rec->size.u32 * 0x7d0u) / (double)z));
        if (size < 1)
            size = g_w32_1011e700[rec->type.s32].size >> 1;
        if (size >= 1) {
            points[i].x.f32 = x;
            points[i].y.f32 = y;
            points[i].z.f32 = z;
            points[i].shown = 1;
            rec->points[i].size.u32 = (uint32_t)size;
        }
    }
    Fx_DrawParticleSquare(rec, (uint8_t *)points, flags, i);
    return 1;
}

/* the skate dust's spawn; 1.2's footsteps (0x10086007) are a copy of it with type 0x15 and their own copies of its
   update and draw */
static void W32e_Dust(float x, float y, float z, float dx, float dy, float dz, int32_t type, FxUpdateRt update,
                      FxDrawRt draw)
{
    FxParticle *p; FxPtr rec;
    float step[3], ax, ay, az;
    int32_t i;

    rec = W32_Explosion(x, y, z, dx, dy, dz, type, update, draw, 0, 256.0, 8.0, step);
    if (rec == 0)
        return;
    ax = step[0];
    ay = step[1];
    az = step[2];
    for (i = 0; i < 8; i++) {
        p = &rec->points[i];
        p->flags = 1;
        ax = (float)((double)ax + (double)step[0]);
        ay = (float)((double)ay + (double)step[1]);
        az = (float)((double)az + (double)step[2]);
        p->pos[0].f32 = ax;
        p->pos[1].f32 = ay;
        p->pos[2].f32 = az;
        /* one of the two frame rows of 16 dwords at 0x10215b20 */
        p->frames = g_fxTables.frameRows.rows[Rand_Mod(2)];
    }
    rec->at00c = 1;
}

// FUNCTION: HGSIM12 0x1007e25c
void __cdecl SkateDust_Start(float x, float y, float z, float dx, float dy, float dz)
{
    W32e_Dust(x, y, z, dx, dy, dz, 5, FxUpdateRt_Of(RT_SkateDust_Update), FxDrawRt_Of(RT_SkateDust_Draw));
}

// FUNCTION: HGSIM12 0x10085992
int __cdecl FootDust_Update(FxPtr rec)
{
    return SkateDust_Update(rec);
}

// FUNCTION: HGSIM12 0x10085b34
int __cdecl FootDust_Draw(FxPtr rec)
{
    return SkateDust_Draw(rec);
}

// FUNCTION: HGSIM12 0x10086007
void __cdecl FootDust_Start(float x, float y, float z, float dx, float dy, float dz)
{
    W32e_Dust(x, y, z, dx, dy, dz, 0x15, FxUpdateRt_Of(RT_FootDust_Update), FxDrawRt_Of(RT_FootDust_Draw));
}

// FUNCTION: HGSIM12 0x1007bb48
int __cdecl Shockwave_Update(FxPtr rec)
{
    int32_t age = (int32_t)(g_simTime - rec->startTime), r, k, i;
    FxParticle *p;

    if (age <= rec->endFrame.s32 && (rec->flags & 2) == 0) {
        r = Rand_Mod(10);
        Node_MoveLocal(W32T_NODE(rec), rec->vel[0].f32, (float)((double)r + (double)rec->vel[1].f32),
                     rec->vel[2].f32);
        Node_Update(W32T_NODE(rec));
        k = Render_Ftol((double)age / (double)rec->endFrame.s32 * 15.0);
        rec->size.u32 = g_fxTables.shrinkA[(uint32_t)k];
        rec->colour.u32 = 0xfe;
        for (i = 0; i < 8; i++) {
            p = &rec->points[i];
            p->pos[0].f32 = (float)((double)p->pos[0].f32 + (double)p->vel[0].f32);
            p->pos[1].f32 = (float)((double)p->pos[1].f32 + (double)p->vel[1].f32);
            p->pos[2].f32 = (float)((double)p->pos[2].f32 + (double)p->vel[2].f32);
        }
        return 1;
    }
    Node_UnlinkTree(W32T_NODE(rec));
    rec->flags = (uint16_t)(rec->flags & 0xfff8);
    return 0;
}

// FUNCTION: HGSIM12 0x1007bca5
int __cdecl Shockwave_Draw(FxPtr rec)
{
    FxScreenPoint points[8];
    uint32_t px, py, pz, flags = 0;
    float x, y, z, a, c;
    int32_t i, size;

    if (rec == 0)
        return 0;
    Node_GetPosition(W32T_NODE(rec), &px, &py, &pz);
    a = 0.0f;
    c = *(float *)&pz;
    View_TransformPoint(&a, &a, &c);
    for (i = 0; i < 8; i++) {
        x = (float)((double)*(float *)&px + (double)rec->points[i].pos[0].f32);
        y = (float)((double)*(float *)&py + (double)rec->points[i].pos[1].f32);
        z = (float)((double)*(float *)&pz + (double)rec->points[i].pos[2].f32);
        points[i].shown = 0;
        if (View_TransformPoint(&x, &y, &z) == 0)
            continue;
        flags = W32_ParticleFlags(rec, i, rec->colour.u32);
        if (flags == 0)
            return 0;
        size = W32_ParticleScale(rec, Render_Ftol((double)(int32_t)(rec->size.u32 * 0x7d0u) / (double)z));
        if (size < 1)
            size = g_w32_1011e700[rec->type.s32].size >> 1;
        if (size >= 1) {
            points[i].x.f32 = x;
            points[i].y.f32 = y;
            points[i].z.f32 = z;
            points[i].shown = 1;
            rec->points[i].size.u32 = (uint32_t)size;
        }
    }
    Fx_DrawParticleSquare(rec, (uint8_t *)points, flags, i);
    return 1;
}

// FUNCTION: HGSIM12 0x1007c1a1
void __cdecl Shockwave_Start(float x, float y, float z, float dx, float dy, float dz, int32_t strength)
{
    MdlPtr block; FxParticle *p; FxPtr rec;
    float dist, ax = 0.0f, ay = 0.0f, az = 0.0f, sx = 0.0f, sy = 0.0f, sz = 0.0f, radius, angle;
    int32_t i, n;

    if (strength == 0)
        return;
    dist = W32_InSight(x, y, z);
    if (!(dist < 0.0f || dist > 0.0f))               /* fcomp 0.0 / test ah, 0x40 */
        return;
    rec = W32_NewSystem(FxUpdateRt_Of(RT_Shockwave_Update), FxDrawRt_Of(RT_Shockwave_Draw), 0, 0, 4);
    if (rec == 0)
        return;
    rec->scale.f32 = (float)((double)g_fxScale / (double)dist / 4.0);
    W32_SetTemplate(rec);
    block = (rec->node)->object;
    block->bounds[0].radius.f32 = (float)Vec_Length(dx, dy, dz);
    block->bounds[0].world[0].f32 = x;
    block->bounds[0].world[1].f32 = y;
    block->bounds[0].world[2].f32 = z;
    block->bounds[0].local[0].u32 = 0;
    block->bounds[0].local[1].u32 = 0;
    block->bounds[0].local[2].u32 = 0;
    rec->vel[0].u32 = 0;
    rec->vel[1].u32 = 0;
    rec->vel[2].u32 = 0;
    Node_RelinkMovedTree(W32T_NODE(rec));
    Node_SetLocalPosition(W32T_NODE(rec), W32t_Bits(x), W32t_Bits(y), W32t_Bits(z));
    Node_Update(W32T_NODE(rec));
    g_fxCount = g_fxCount + 1;
    n = strength * 0x50;
    radius = (float)(n + Rand_Mod(strength * 0x50));
    rec->startTime = g_simTime;
    rec->endFrame.u32 = (uint32_t)(strength * 0xb5);
    for (i = 0; i < 8; i++) {
        p = &rec->points[i];
        p->flags = 1;
        ax = (float)((double)ax + (double)sx);
        ay = (float)((double)ay + (double)sy);
        az = (float)((double)az + (double)sz);
        p->pos[0].f32 = (float)((double)Rand_Mod(10) + (double)ax - 5.0);
        p->pos[1].f32 = (float)((double)Rand_Mod(0x1e) + (double)ay - 15.0);
        p->pos[2].f32 = (float)((double)Rand_Mod(10) + (double)az - 5.0);
        angle = (float)Rand_Mod(0x168);
        p->vel[0].f32 = (float)((double)Math_SinTable((float)((double)angle + 90.0)) * (double)radius);
        p->vel[1].u32 = 0;
        p->vel[2].f32 = (float)((double)Math_SinTable(angle) * (double)radius);
    }
    rec->at00c = 1;
}

/* 1.2 0x1007cc7c is byte for byte the dust's update 0x10084a87, 0x1007cd78 its draw 0x10084b83 */
// FUNCTION: HGSIM12 0x1007cc7c
int __cdecl Sparks_Update(FxPtr rec)
{
    return BounceDust_Update(rec);
}

// FUNCTION: HGSIM12 0x1007cd78
int __cdecl Sparks_Draw(FxPtr rec)
{
    return BounceDust_Draw(rec);
}

// FUNCTION: HGSIM12 0x1007d342
void __cdecl Sparks_Start(float x, float y, float z, float dx, float dy, float dz, int32_t kind, int32_t ground)
{
    MdlPtr block; FxParticle *p; FxPtr rec;
    float dist, ax = 0.0f, ay = 0.0f, az = 0.0f, sx = 0.0f, sy = 0.0f, sz = 0.0f;
    int32_t type = 0xd, i;

    dist = W32_InSight(x, y, z);
    if (!(dist < 0.0f || dist > 0.0f))               /* fcomp 0.0 / test ah, 0x40 */
        return;
    (void)kind;
    if (ground >= 0xf && ground <= 0x1b)
        type = 0xe;
    else if (ground == 0x25 || ground == 0x2d)
        type = 0x10;
    else if ((ground >= 0x21 && ground <= 0x23) || ground == 0x28)
        type = 0xf;
    else
        type = 0xd;
    rec = W32_NewSystem(FxUpdateRt_Of(RT_Sparks_Update), FxDrawRt_Of(RT_Sparks_Draw), 0, 0, type);
    if (rec == 0)
        return;
    rec->scale.f32 = (float)((double)g_fxScale / (double)dist / 4.0);
    W32_SetTemplate(rec);
    block = (rec->node)->object;
    block->bounds[0].radius.f32 = (float)Vec_Length(dx, dy, dz);
    block->bounds[0].world[0].f32 = x;
    block->bounds[0].world[1].f32 = y;
    block->bounds[0].world[2].f32 = z;
    block->bounds[0].local[0].u32 = 0;
    block->bounds[0].local[1].u32 = 0;
    block->bounds[0].local[2].u32 = 0;
    rec->vel[0].f32 = (float)(-(double)dx / 5.0);
    rec->vel[1].u32 = 0xc1200000u;                  /* -10.0 */
    rec->vel[2].f32 = (float)(-(double)dz / 5.0);
    Node_RelinkMovedTree(W32T_NODE(rec));
    Node_SetLocalPosition(W32T_NODE(rec), W32t_Bits(x), W32t_Bits(y), W32t_Bits(z));
    Node_Update(W32T_NODE(rec));
    g_fxCount = g_fxCount + 1;
    rec->startTime = g_simTime;
    for (i = 0; i < 8; i++) {
        p = &rec->points[i];
        p->flags = 1;
        ax = (float)((double)ax + (double)sx);
        ay = (float)((double)ay + (double)sy);
        az = (float)((double)az + (double)sz);
        p->pos[0].f32 = (float)((double)Rand_Mod(10) + (double)ax - 5.0);
        p->pos[1].f32 = (float)((double)Rand_Mod(10) + (double)ay - 5.0);
        p->pos[2].f32 = (float)((double)Rand_Mod(10) + (double)az - 5.0);
        p->vel[0].f32 = (float)((double)Rand_Mod(0x28) + (double)rec->vel[0].f32 - 20.0);
        p->vel[1].f32 = (float)((double)Rand_Mod(0x28) + (double)rec->vel[1].f32 - 20.0);
        p->vel[2].f32 = (float)((double)Rand_Mod(0x28) + (double)rec->vel[2].f32 - 20.0);
    }
    rec->type.u32 = (uint32_t)type;
    rec->at00c = 1;
}
