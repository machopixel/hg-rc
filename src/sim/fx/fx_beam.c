/*
 * 1.2's railgun (type 0, replaces 1.0's Fx_NewSpark), accelerator (2, Fx_NewSpark2) and laser (3, Fx_NewEffect)
 * beams: the systems follow a shot record (+0x366) and draw its two ends as two quads.
 */
#include "fx_switch.h"
#include "../data/segment.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../data/shots.h"
#include "../data/fxrecord.h"
#include "../sound/mono_clear.h"
#include "../gear/sound_play.h"
#include "../world/model_get.h"
#include "node_set.h"
#include "../world/node_world.h"
#include "../world/node_set.h"
#include "palette_load.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "../weapon/blast_damage.h"
#include "../data/effects.h"
#include "../data/fxdata.h"
#include "../data/renderstate.h"
#include "../render/routes.h"
#include "../data/sim9.h"
#include "fx_spawn.h"
#include "../sound/sound_play.h"
#include "../world/node_set_3.h"
#include "../view/view_transform.h"

#define W32B_NODE(rec) NPTR((rec)->node)

typedef int(__cdecl *W32bDriverFn)(int32_t count, void *verts, uint32_t flags);

// FUNCTION: HGSIM12 0x10086750
void __cdecl Beam_RandomTexCoords(DrawVertex v[4])
{
    int32_t k = Rand_Mod(4);

    v[0].u.u32 = g_w32_1011e998[k * 2];
    v[0].v.u32 = g_w32_1011e998[k * 2 + 1];
    k++;
    v[1].u.u32 = g_w32_1011e998[k * 2];
    v[1].v.u32 = g_w32_1011e998[k * 2 + 1];
    k++;
    v[2].u.u32 = g_w32_1011e998[k * 2];
    v[2].v.u32 = g_w32_1011e998[k * 2 + 1];
    k++;
    v[3].u.u32 = g_w32_1011e998[k * 2];
    v[3].v.u32 = g_w32_1011e998[k * 2 + 1];
}

// FUNCTION: HGSIM12 0x10086810
void __cdecl Beam_DrawQuad(DrawVertex v[4], float x3, float y3, float x2, float y2, float x1, float y1, float x0, float y0,
                            uint32_t unused, uint32_t frame, uint32_t flags)
{
    (void)unused;
    Beam_RandomTexCoords(v);
    v[0].x.f32 = x0;
    v[0].y.f32 = y0;
    v[1].x.f32 = x1;
    v[1].y.f32 = y1;
    v[2].x.f32 = x2;
    v[2].y.f32 = y2;
    v[3].x.f32 = x3;
    v[3].y.f32 = y3;
    if ((int32_t)flags > 0x1ff)
        Texture_SetFrame((int)(flags & 0x1ff), frame & 0xffffu);
    W32_PAINTER(1);
    Render_PolyDriver(4, v, flags);
    W32_PAINTER(0);
}

static float W32b_Add(float a, double c)
{
    return (float)((double)a + c);
}

// FUNCTION: HGSIM12 0x10079f7d
int __cdecl Railgun_Update(FxPtr rec)
{
    const ShotWord (*src)[3] = rec->arg;   /* this point of the shot's list and the next */
    int32_t age = (int32_t)(g_simTime - rec->startTime);

    if (age <= rec->endFrame.s32 && (rec->flags & 2) == 0) {
        rec->points[0].pos[0].u32 = src[1][0].u;
        rec->points[0].pos[1].u32 = src[1][1].u;
        rec->points[0].pos[2].u32 = src[1][2].u;
        Node_RelinkMovedTree(W32B_NODE(rec));
        Node_SetLocalPosition(W32B_NODE(rec), rec->points[0].pos[0].u32, rec->points[0].vel[1].u32, rec->points[0].vel[2].u32);
        Node_Update(W32B_NODE(rec));
        return 1;
    }
    /* the shot's impact, 1.0's railgun version (1.2 calls its own, changed, version); x, y, z as float bits */
    Fx_SpawnEffect((uint32_t)-2, 0, 0x49, Float_OfBits(rec->points[0].pos[0].u32), Float_OfBits(rec->points[0].pos[1].u32),
                 Float_OfBits(rec->points[0].pos[2].u32), 0, 0, 0, 0, 0, 0);
    Node_UnlinkTree(W32B_NODE(rec));
    rec->flags = (uint16_t)(rec->flags & 0xfff8);
    return 0;
}

// FUNCTION: HGSIM12 0x1007a092
int __cdecl Railgun_Draw(FxPtr rec)
{
    return rec != 0;
}

/* what the three beam spawns share after the system exists: the node block, the count, the start frame */
static void W32b_Start(FxPtr rec)
{
    MdlPtr block = (rec->node)->object;

    block->bounds[0].radius.u32 = 0x3f800000u;
    block->bounds[0].world[0].u32 = 0x3f800000u;
    block->bounds[0].world[1].u32 = 0x3f800000u;
    block->bounds[0].world[2].u32 = 0x3f800000u;
    block->bounds[0].local[0].u32 = 0;
    block->bounds[0].local[1].u32 = 0;
    block->bounds[0].local[2].u32 = 0;
    g_fxCount = g_fxCount + 1;
    rec->startTime = g_simTime;
    rec->points[0].flags = 1;
}

// FUNCTION: HGSIM12 0x1007a0a6
void __cdecl Railgun_Start(void *arg, const void *unused, uint32_t param)
{
    FxPtr rec;

    (void)unused;
    rec = W32_NewSystem(FxUpdateRt_Of(RT_Railgun_Update), FxDrawRt_Of(RT_Railgun_Draw), arg, 1, 0);
    if (rec == 0)
        return;
    rec->endFrame.u32 = param;
    rec->colour.u32 = 0;
    W32b_Start(rec);
    rec->at00c = 0xd;
}

/* the accelerator's and the laser's update: the system follows its shot record's two ends */
static int W32b_Follow(FxPtr rec, int secondEnd, int laser)
{
    const ShotWord (*src)[3] = rec->arg;   /* this point of the shot's list and the next */

    if (rec->endFrame.s32 < (int32_t)(g_simTime - rec->startTime) || (rec->flags & 2) != 0) {
        if (laser)
            Sound_StopByName(g_sndFxWllc);        /* "AFXWLLLC" */
        Node_UnlinkTree(W32B_NODE(rec));
        rec->flags = (uint16_t)(rec->flags & 0xfff8);
        return 0;
    }
    rec->points[0].pos[0].u32 = Bits_OfFloat(src[0][0].f);
    rec->points[0].pos[1].u32 = Bits_OfFloat(src[0][1].f);
    rec->points[0].pos[2].u32 = Bits_OfFloat(src[0][2].f);
    rec->points[0].vel[0].u32 = src[1][0].u;
    rec->points[0].vel[1].u32 = src[1][1].u;
    rec->points[0].vel[2].u32 = src[1][2].u;
    Node_RelinkMovedTree(W32B_NODE(rec));
    if (secondEnd)       /* the node at the beam's second or first end */
        Node_SetLocalPosition(W32B_NODE(rec), rec->points[0].vel[0].u32, rec->points[0].vel[1].u32, rec->points[0].vel[2].u32);
    else
        Node_SetLocalPosition(W32B_NODE(rec), rec->points[0].pos[0].u32, rec->points[0].pos[1].u32, rec->points[0].pos[2].u32);
    Node_Update(W32B_NODE(rec));
    return 1;
}

// FUNCTION: HGSIM12 0x1007a26c
int __cdecl Accelerator_Update(FxPtr rec)
{
    return W32b_Follow(rec, 0, 0);
}

// FUNCTION: HGSIM12 0x1007aec2
int __cdecl Laser_Update(FxPtr rec)
{
    return W32b_Follow(rec, 1, 1);
}

// FUNCTION: HGSIM12 0x1007a379
int __cdecl Beam_Draw(FxPtr rec)
{
    uint32_t outer, inner;
    float ax, ay, az, bx, by, bz, dx, dy;
    DrawVertex *v;

    if (rec == 0)
        return 0;
    /* the frame advances twice; 1.2 adds 0x7000 after each, so a stopped animation still draws */
    outer = W32_ParticleFlags(rec, -1, (uint32_t)(rec->colour.s32 >> 1)) | 0x7000;
    if (outer == 0)
        return 0;
    inner = W32_ParticleFlags(rec, -1, rec->colour.u32) | 0x7000;
    if (inner == 0)
        return 0;
    ax = rec->points[0].pos[0].f32;
    ay = rec->points[0].pos[1].f32;
    az = rec->points[0].pos[2].f32;
    bx = rec->points[0].vel[0].f32;
    by = rec->points[0].vel[1].f32;
    bz = rec->points[0].vel[2].f32;
    View_TransformPoint(&ax, &ay, &az);
    View_TransformPoint(&bx, &by, &bz);
    dx = (float)((double)ax - (double)bx);
    dy = (float)((double)ay - (double)by);
    if (!(dx >= 0.0f))                              /* fcomp 0 / test ah, 1: less, or unordered */
        dx = -dx;
    if (!(dy >= 0.0f))
        dy = -dy;
    v = rec->quad;
    if (dx > dy) {
        /* across: two horizontal quads, 5 and then 2..3 high */
        Beam_DrawQuad(v, bx, W32b_Add(by, 5.0), ax, W32b_Add(ay, 5.0), ax, ay, bx, by, *(uint32_t *)&az, 0, outer);
        Beam_DrawQuad(v, bx, W32b_Add(by, 3.0), ax, W32b_Add(ay, 3.0), ax, W32b_Add(ay, 2.0), bx,
                       W32b_Add(by, 2.0), *(uint32_t *)&az, 0, inner);
    } else if (!(dx >= dy)) {                       /* test ah, 1: less, or unordered */
        /* up and down: two vertical quads */
        Beam_DrawQuad(v, W32b_Add(bx, 5.0), by, W32b_Add(ax, 5.0), ay, ax, ay, bx, by, *(uint32_t *)&az, 0, outer);
        Beam_DrawQuad(v, W32b_Add(bx, 3.0), by, W32b_Add(ax, 3.0), ay, W32b_Add(ax, 2.0), ay, W32b_Add(bx, 2.0), by,
                       *(uint32_t *)&az, 0, inner);
    } else {
        Beam_DrawQuad(v, W32b_Add(bx, 5.0), W32b_Add(by, 5.0), W32b_Add(ax, 5.0), W32b_Add(ay, 5.0), ax, ay, bx, by,
                       *(uint32_t *)&az, 0, outer);
        Beam_DrawQuad(v, W32b_Add(bx, 3.0), W32b_Add(by, 3.0), W32b_Add(ax, 3.0), W32b_Add(ay, 3.0),
                       W32b_Add(ax, 2.0), W32b_Add(ay, 2.0), W32b_Add(bx, 2.0), W32b_Add(by, 2.0), *(uint32_t *)&az, 0,
                       inner);
    }
    return 1;
}

/* 1.2 0x1007afdc is byte for byte 0x1007a379 */
// FUNCTION: HGSIM12 0x1007afdc
int __cdecl Beam_DrawB(FxPtr rec)
{
    return Beam_Draw(rec);
}

// FUNCTION: HGSIM12 0x1007acf3
void __cdecl Accelerator_Start(void *arg, const void *unused, uint32_t param, uint32_t param2)
{
    FxPtr rec;

    (void)unused;
    rec = W32_NewSystem(FxUpdateRt_Of(RT_Accelerator_Update), FxDrawRt_Of(RT_Beam_Draw), arg, 1, 2);
    if (rec == 0)
        return;
    rec->endFrame.u32 = param;
    rec->colour.u32 = param2;
    W32b_Start(rec);
    rec->at00c = 0xd;
}

// FUNCTION: HGSIM12 0x1007b956
void __cdecl Laser_Start(void *arg, const ShotRecord *shot, uint32_t param)
{
    FxPtr rec;

    rec = W32_NewSystem(FxUpdateRt_Of(RT_Laser_Update), FxDrawRt_Of(RT_Beam_DrawB), arg, 1, 3);
    if (rec == 0)
        return;
    rec->endFrame.u32 = shot->value34.u - shot->value30.u;
    rec->colour.u32 = param;
    W32b_Start(rec);
    Sound_PlayNamedFlags(g_sndFxWllcB, 0xfffffc18u, 0, 5, 0x150);     /* "AFXWLLLC" */
    rec->at00c = 0xd;
}
