#include "fx_step.h"
#include "../data/modelobject.h"
#include "../data/shots.h"
#include "../data/scenenode.h"
#include "fx_new.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "../util/util.h"
#include "../sound/mono_clear.h"
#include "../gear/sound_play.h"
#include "vec_length.h"
#include "../gear/camera_set.h"
#include "node_set.h"
#include "../world/node_world.h"
#include "../world/node_set.h"
#include "fx_switch.h"
#include "../render/render_draw_2.h"
#include "fx_step_2.h"
#include "../hud/fx_draw.h"
#include "../render/render_clip_3.h"
#include "../data/effects.h"
#include "../data/fxdata.h"
#include "../data/renderconst.h"
#include "../data/renderstate.h"
#include "../data/sim9.h"
#include "../data/records10.h"
#include "../sound/sound_play.h"
#include "../util/vec_length.h"
#include "../world/node_move.h"
#include "../world/node_set_3.h"

#define NODE(obj) NPTR((obj)->node)
#define AGE(obj) ((int32_t)(g_simTime - (obj)->startTime))

/* The end of every update: the effect is no longer alive. */
static int32_t Effect_Expire(FxPtr obj)
{
    obj->flags = (uint16_t)(obj->flags & 0xfffe);
    Node_UnlinkTree(NODE(obj));
    return 0;
}

/* Copies the 6 dwords of the record +0x57a to +0x12 (unaligned fields). */
static void CopyRecord(FxPtr obj)
{
    const ShotWord (*src)[3] = obj->arg;    /* this point of the shot's point list and the next */
    int i;

    for (i = 0; i < 3; i++) {
        obj->points[0].pos[i].u32 = src[0][i].u;
        obj->points[0].vel[i].u32 = src[1][i].u;
    }
}

// FUNCTION: HGSIM 0x100917ed
int32_t __cdecl Fx_StepFollow(FxPtr obj)
{
    if (AGE(obj) > obj->endFrame.s32)
        return Effect_Expire(obj);
    CopyRecord(obj);
    Node_RelinkMovedTree(NODE(obj));
    Node_SetLocalPosition(NODE(obj), obj->points[0].pos[0].u32, obj->points[0].pos[1].u32, obj->points[0].pos[2].u32);
    Node_Update(NODE(obj));
    return 1;
}

// FUNCTION: HGSIM 0x10092117
int32_t __cdecl Fx_StepFollowWall(FxPtr obj)
{
    if (AGE(obj) > obj->endFrame.s32) {
        Sound_StopByName(g_sndFxWllc);         /* "AFXWLLLC" */
        return Effect_Expire(obj);
    }
    CopyRecord(obj);
    Node_RelinkMovedTree(NODE(obj));
    Node_SetLocalPosition(NODE(obj), obj->points[0].vel[0].u32, obj->points[0].vel[1].u32, obj->points[0].vel[2].u32);
    Node_Update(NODE(obj));
    return 1;
}

/* Moves the node by (+0x56e, +0x572 + random 0..9, +0x576); +0x576 is read before the random number. */
static void Effect_Drift(FxPtr obj)
{
    float dz = obj->vel[2].f32;
    int32_t r = Rand_Mod(10);

    Node_MoveLocal(NODE(obj), obj->vel[0].f32, (float)((double)r + (double)obj->vel[1].f32), dz);
    Node_Update(NODE(obj));
}

/* trunc(age / div * mul) as the runtime's _ftol does it. */
static int32_t Effect_Step(int32_t age, const float *div, const float *mul)
{
    return Render_Ftol((double)age / (double)*div * (double)*mul);
}

// FUNCTION: HGSIM 0x10093295
int32_t __cdecl Fx_StepRise(FxPtr obj)
{
    int32_t age = AGE(obj);
    int32_t i;

    if (age > 0x5a)
        return Effect_Expire(obj);
    Effect_Drift(obj);
    i = Effect_Step(age, &g_render90B, &g_renderThree);      /* 90, 3 */
    obj->colour.u32 = *((g_fxTables.fade1f) + i);
    obj->size.u32 = 1;
    return 1;
}

// FUNCTION: HGSIM 0x10093376
int32_t __cdecl Fx_StepRise2(FxPtr obj)
{
    int32_t age = AGE(obj);
    int32_t i;

    if (age > 0x5a)
        return Effect_Expire(obj);
    Effect_Drift(obj);
    i = Effect_Step(age, &g_render90B, &g_renderThree);      /* 90, 3 */
    obj->colour.u32 = *((g_fxFades.fade17) + i);
    obj->size.u32 = 1;
    return 1;
}

// FUNCTION: HGSIM 0x10093457
int32_t __cdecl Fx_StepRise3(FxPtr obj)
{
    int32_t age = AGE(obj);
    int32_t i;

    if (age > 0x5a)
        return Effect_Expire(obj);
    Effect_Drift(obj);
    i = Effect_Step(age, &g_render90B, &g_renderThree);      /* 90, 3 */
    obj->colour.u32 = g_fxTables.shadeB[i];
    obj->size.u32 = g_fxTables.shrinkA[i];
    return 1;
}

// FUNCTION: HGSIM 0x1009589c
int32_t __cdecl Fx_StepRise22(FxPtr obj)
{
    int32_t age = AGE(obj);

    if (age > 0x16)
        return Effect_Expire(obj);
    Effect_Drift(obj);
    obj->colour.u32 = g_fxTables.smokeShade[Effect_Step(age, &g_render22B, &g_render15)];     /* 22, 15 */
    return 1;
}

// FUNCTION: HGSIM 0x100967cc
int32_t __cdecl Fx_StepMove45(FxPtr obj)
{
    if (AGE(obj) > 0x2d)
        return Effect_Expire(obj);
    {
        float dz = obj->vel[2].f32;
        float dy = obj->vel[1].f32;

        Node_MoveLocal(NODE(obj), obj->vel[0].f32, dy, dz);
    }
    Node_Update(NODE(obj));
    obj->colour.u32 = 0x1f;
    return 1;
}

/* The block of the node: position 1.0, 1.0, 1.0, size 1.0 (+0x44.. +0x50) and +0x38.. +0x40 cleared. */
static void Effect_ResetBlock(FxPtr obj)
{
    MdlPtr block = (obj->node)->object;

    block->bounds[0].radius.u32 = 0x3f800000u;
    block->bounds[0].world[0].u32 = 0x3f800000u;
    block->bounds[0].world[1].u32 = 0x3f800000u;
    block->bounds[0].world[2].u32 = 0x3f800000u;
    block->bounds[0].local[0].u32 = 0;
    block->bounds[0].local[1].u32 = 0;
    block->bounds[0].local[2].u32 = 0;
}

// FUNCTION: HGSIM 0x10092956
void __cdecl Fx_NewEffect(void *arg, const ShotRecord *rec, uint32_t param)
{
    FxPtr obj;

    /* 1.2: the laser particle system instead */
    if (W32_PARTICLES()) {
        Laser_Start(arg, rec, param);
        return;
    }
    if ((int32_t)(g_fxCount + 1) >= (int32_t)g_fxPool.capacity)
        return;
    obj = Fx_New((FxUpdateRt_Of(RT_Fx_StepFollowWall)), (FxDrawRt_Of(RT_Fx_DrawBeamB)), arg, 1);
    if (obj == 0)
        return;
    obj->flags = 1;
    obj->endFrame.u32 = rec->value34.u - rec->value30.u;
    obj->colour.u32 = param;
    Effect_ResetBlock(obj);
    g_fxCount = g_fxCount + 1;
    obj->startTime = g_simTime;
    obj->points[0].flags = 1;
    Sound_PlayNamedFlags(g_sndFxWllcB, 0xfffffc18u, 0, 5, 0x150);     /* "AFXWLLLC" */
    obj->at00c = 0xd;
}

/*
 * The start of every particle constructor: returns the new effect object, or null when the count is
 * exhausted, the point is out of the camera's range or the pool is empty.
 */
static FxPtr Effect_Start(float x, float y, float z, FxUpdateRt a, FxDrawRt b)
{
    float dx, dy, dz;
    FxPtr obj;

    if ((int32_t)(g_fxCount + 1) >= (int32_t)g_fxPool.capacity)
        return 0;
    dx = (float)((double)x - (double)g_camera->x);
    dy = (float)((double)y - (double)g_camera->y);
    dz = (float)((double)z - (double)g_camera->z);
    if (Vec_Length(dx, dy, dz) > (double)g_camera->farPlane.f32)
        return 0;
    if (a.id == RT_NONE)
        return 0;
    obj = Fx_New(a, b, 0, 0);
    return obj;
}

/* Node block: size = length of the speed, position (x, y, z), +0x38.. +0x40 cleared. */
static void Effect_SetBlock(FxPtr obj, float x, float y, float z, float sx, float sy, float sz)
{
    MdlPtr block = (obj->node)->object;

    obj->flags = 1;
    block->bounds[0].radius.f32 = (float)Vec_Length(sx, sy, sz);
    block->bounds[0].world[0].u32 = Bits_OfFloat(x);
    block->bounds[0].world[1].u32 = Bits_OfFloat(y);
    block->bounds[0].world[2].u32 = Bits_OfFloat(z);
    block->bounds[0].local[0].u32 = 0;
    block->bounds[0].local[1].u32 = 0;
    block->bounds[0].local[2].u32 = 0;
}

/* Places the node at (x, y, z) and counts the effect. */
static void Effect_Place(FxPtr obj, float x, float y, float z)
{
    Node_RelinkMovedTree(NODE(obj));
    Node_SetLocalPosition(NODE(obj), Bits_OfFloat(x), Bits_OfFloat(y), Bits_OfFloat(z));
    Node_Update(NODE(obj));
    g_fxCount = g_fxCount + 1;
    obj->startTime = g_simTime;
}


/* (float)(random 0..m-1 + base - sub), the sum in double like the x87 code. */
static float Scatter(int32_t m, float base, const float *sub)
{
    int32_t r = Rand_Mod(m);

    return (float)((double)r + (double)base - (double)*sub);
}

/* The first step routine of an effect type 0..2, by name (the original's table of the jump stubs 0x10001f50,
   0x100014d3, 0x10002482). */
static FxUpdateRt W6f_FirstStep(int32_t type)
{
    switch (type) {
    case 0:
        return FxUpdateRt_Of(RT_Fx_StepRise);
    case 1:
        return FxUpdateRt_Of(RT_Fx_StepRise2);
    default:
        return FxUpdateRt_Of(RT_Fx_StepRise3);
    }
}

// FUNCTION: HGSIM 0x100939a3
void __cdecl Fx_NewBurst(float x, float y, float z, float sx, float sy, float sz, int32_t type)
{
    float step[3], acc[3];
    FxPtr obj;
    int i, k;

    obj = Effect_Start(x, y, z, (type >= 0 && type <= 2) ? W6f_FirstStep(type) : FxUpdateRt_None(), (FxDrawRt_Of(RT_Fx_DrawFountain)));
    if (obj == 0)
        return;
    Effect_SetBlock(obj, x, y, z, sx, sy, sz);
    obj->vel[0].f32 = (float)(-(double)sx / (double)g_render5);      /* 5 */
    obj->vel[1].u32 = 0xc1200000u;                                          /* -10.0f */
    obj->vel[2].f32 = (float)(-(double)sz / (double)g_render5);
    for (k = 0; k < 3; k++) {
        step[k] = 0.0f;
        acc[k] = step[k];
    }
    Effect_Place(obj, x, y, z);
    for (i = 0; i < 16; i++) {
        FxParticle *p = &obj->points[i];

        p->flags = 1;
        for (k = 0; k < 3; k++)
            acc[k] = (float)((double)acc[k] + (double)step[k]);
        p->pos[0].f32 = Scatter(10, acc[0], &g_render5);         /* - 5 */
        p->pos[1].f32 = Scatter(10, acc[1], &g_render5);
        p->pos[2].f32 = Scatter(10, acc[2], &g_render5);
        p->vel[0].f32 = Scatter(40, obj->vel[0].f32, &g_render20);      /* - 20 */
        p->vel[1].f32 = Scatter(40, obj->vel[1].f32, &g_render20);
        p->vel[2].f32 = Scatter(40, obj->vel[2].f32, &g_render20);
    }
    obj->at00c = 1;
}

/*
 * The common middle of the other particle constructors: node block, speed = speed / speedDiv (at the
 * addresses of the float divisors), steps = speed / 16, node placed and the effect counted.
 */
static void Effect_Setup(FxPtr obj, float x, float y, float z, float sx, float sy, float sz,
                         const float *speedDiv, float step[3])
{
    Effect_SetBlock(obj, x, y, z, sx, sy, sz);
    obj->vel[0].f32 = (float)((double)sx / (double)*speedDiv);
    obj->vel[1].f32 = (float)((double)sy / (double)*speedDiv);
    obj->vel[2].f32 = (float)((double)sz / (double)*speedDiv);
    step[0] = (float)((double)sx / (double)g_render16);      /* 16 */
    step[1] = (float)((double)sy / (double)g_render16);
    step[2] = (float)((double)sz / (double)g_render16);
    Effect_Place(obj, x, y, z);
}

/* The steps of particle i: acc += step (each sum rounded to float). */
static void Effect_Advance(float acc[3], const float step[3])
{
    int k;

    for (k = 0; k < 3; k++)
        acc[k] = (float)((double)acc[k] + (double)step[k]);
}

// FUNCTION: HGSIM 0x100941c3
void __cdecl Fx_NewTrailA(float x, float y, float z, float sx, float sy, float sz)
{
    float step[3], acc[3];
    FxPtr obj;
    int i;

    /* 1.2: the skate dust particles instead */
    if (W32_PARTICLES()) {
        SkateDust_Start(x, y, z, sx, sy, sz);
        return;
    }
    obj = Effect_Start(x, y, z, (FxUpdateRt_Of(RT_Fx_StepDriftColour)), (FxDrawRt_Of(RT_Fx_DrawQuadsColour)));
    if (obj == 0)
        return;
    Effect_Setup(obj, x, y, z, sx, sy, sz, &g_render256, step);      /* 256 */
    acc[0] = step[0];
    acc[1] = step[1];
    acc[2] = step[2];
    for (i = 0; i < 16; i++) {
        FxParticle *p = &obj->points[i];

        p->flags = 1;
        Effect_Advance(acc, step);
        p->pos[0].f32 = acc[0];
        p->pos[1].f32 = acc[1];
        p->pos[2].f32 = acc[2];
        p->frames = g_fxTables.frameRows.rows[Rand_Mod(2)];
    }
    obj->at00c = 1;
}

// FUNCTION: HGSIM 0x100949e8
void __cdecl Fx_NewTrail(float x, float y, float z, float sx, float sy, float sz)
{
    float step[3], acc[3];
    FxPtr obj;
    int i;

    /* 1.2: the smoke particles instead */
    if (W32_PARTICLES()) {
        Smoke_Start(x, y, z, sx, sy, sz);
        return;
    }
    obj = Effect_Start(x, y, z, (FxUpdateRt_Of(RT_Fx_StepDriftLong)), (FxDrawRt_Of(RT_Fx_DrawBurst)));
    if (obj == 0)
        return;
    Effect_Setup(obj, x, y, z, sx, sy, sz, &g_render256, step);      /* 256 */
    acc[0] = step[0];
    acc[1] = step[1];
    acc[2] = step[2];
    for (i = 0; i < 16; i++) {
        FxParticle *p = &obj->points[i];

        p->flags = 1;
        Effect_Advance(acc, step);
        p->pos[0].f32 = acc[0];
        p->pos[1].f32 = acc[1];
        p->pos[2].f32 = acc[2];
    }
    obj->at00c = 1;
}

// FUNCTION: HGSIM 0x10094fcb
void __cdecl Fx_NewTrailScatter(float x, float y, float z, float sx, float sy, float sz)
{
    float step[3], acc[3];
    FxPtr obj;
    int i, k;

    /* 1.2: the grenade particle explosion instead */
    if (W32_PARTICLES()) {
        GrenadeBlast_Start(x, y, z, sx, sy, sz);
        return;
    }
    obj = Effect_Start(x, y, z, (FxUpdateRt_Of(RT_Fx_StepDriftJitter)), (FxDrawRt_Of(RT_Fx_DrawParticleQuads)));
    if (obj == 0)
        return;
    Effect_Setup(obj, x, y, z, sx, sy, sz, &g_render256, step);      /* 256 */
    acc[0] = step[0];
    acc[1] = step[1];
    acc[2] = step[2];
    for (i = 0; i < 16; i++) {
        FxParticle *p = &obj->points[i];

        p->flags = 1;
        Effect_Advance(acc, step);
        for (k = 0; k < 3; k++)
            p->pos[k].f32 = (float)((double)(Rand_Mod(0x32) - 0x19) + (double)acc[k]);
    }
    obj->at00c = 1;
}

/* Particles scattered by random 0..xm-1 - xsub, 0..49 - 25, 0..xm-1 - xsub around the steps. */
static void Effect_Spray(FxPtr obj, const float step[3], float acc[3], int32_t xm, const float *xsub)
{
    int i;

    for (i = 0; i < 16; i++) {
        FxParticle *p = &obj->points[i];

        p->flags = 1;
        Effect_Advance(acc, step);
        p->pos[0].f32 = Scatter(xm, acc[0], xsub);
        p->pos[1].f32 = Scatter(0x32, acc[1], &g_render25);      /* - 25 */
        p->pos[2].f32 = Scatter(xm, acc[2], xsub);
    }
}

// FUNCTION: HGSIM 0x10095e0a
void __cdecl Fx_NewDustFast(float x, float y, float z, float sx, float sy, float sz)
{
    float step[3], acc[3];
    FxPtr obj;

    /* 1.2: the missile particle explosion instead */
    if (W32_PARTICLES()) {
        MissileBlast_Start(x, y, z, sx, sy, sz);
        return;
    }
    obj = Effect_Start(x, y, z, (FxUpdateRt_Of(RT_Fx_StepRise22)), (FxDrawRt_Of(RT_Render_DrawMarkerQuad)));
    if (obj == 0)
        return;
    Effect_Setup(obj, x, y, z, sx, sy, sz, &g_render8, step);      /* 8 */
    acc[0] = step[0];
    acc[1] = step[1];
    acc[2] = step[2];
    Effect_Spray(obj, step, acc, 10, &g_render5);                 /* - 5 */
    obj->at00c = 1;
}
