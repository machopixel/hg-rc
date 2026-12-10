#include "fx_move.h"
#include "../data/emitter.h"
#include "../data/fxrecord.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "fx_switch.h"
#include "../misc/fns_100d.h"
#include "gear_next.h"
#include "../render/mat3_mul.h"
#include "../ai/debug_file.h"
#include "../world/hud_shake.h"
#include "vec_length.h"
#include "fade_new.h"
#include "fx_new.h"
#include "../gear/camera_set.h"
#include "node_set.h"
#include "../world/node_world.h"
#include "../world/node_set.h"
#include "../world/node_set_2.h"
#include "../world/str_compare.h"
#include "../util/util.h"
#include "../ai/ai_defs.h"
#include "../crt/heap_alloc.h"
#include "palette_load.h"
#include "../mission/objective_evaluate.h"
#include "../world/node_set_3.h"
#include "../hud/cache_load.h"
#include "../world/keyboard_flush.h"
#include "../data/groups.h"
#include "../data/effects.h"
#include "../data/weapons.h"
#include "../data/hud.h"
#include "../data/renderstate.h"
#include "../data/tables9.h"
#include "../data/sim9.h"
#include "../data/records9.h"
#include "../data/consts10.h"
#include "../data/records10.h"
#include "../util/vec_length.h"
#include "../world/node_move.h"
static const float g_moveDropKLimit = 1.00000001e-07f;  /* 1e-7 (was 0x1012bd68) */


/* The bits of a float (the originals store float results and pass them on as dwords). */
static uint32_t W6h_Bits(float f)
{
    union {
        float f;
        uint32_t u;
    } v;

    v.f = f;
    return v.u;
}

/* Fx_MoveOrDropA and Fx_MoveOrDropB: the same code with another limit and state. */
static int W6h_MoveOrDrop(FxPtr obj, void *limit_at, uint32_t state)
{
    EmitterParticle *rec = obj->arg;
    uint32_t px, py, pz;

    Node_GetPosition(obj->node, &px, &py, &pz);
    if (BitsToFloat(py) > (*(f32a *)(limit_at))) {
        double scale = (double)((s32a)g_frameTime);
        float dx, dy, dz;
        int n;

        dx = (float)(((double)obj->vel[0].f32 + (double)rec->drift[0].f32) * scale / (double)g_callsK181);
        n = Rand_Mod(10);
        dy = (float)((((double)obj->vel[1].f32 - (double)n) + (double)rec->drift[1].f32) * scale
                     / (double)g_callsK181);
        dz = (float)(((double)obj->vel[2].f32 + (double)rec->drift[2].f32) * scale / (double)g_callsK181);
        Node_MoveLocal(obj->node, dx, dy, dz);
        Node_Update(obj->node);
        obj->colour.u32 = state;
        return 1;
    }
    obj->flags &= 0xfffe;
    Node_UnlinkTree(obj->node);
    SlotPool_Release(rec->owner, (int)rec->index);
    return 0;
}

// FUNCTION: HGSIM 0x100d8d0a
int __cdecl Fx_MoveOrDropA(FxPtr obj)
{
    return W6h_MoveOrDrop(obj, (void *)&g_moveDropKLimit, 0x5e);
}

// FUNCTION: HGSIM 0x100d9306
int __cdecl Fx_MoveOrDropB(FxPtr obj)
{
    return W6h_MoveOrDrop(obj, (void *)&g_effectsKZero, 0xdf);
}

// FUNCTION: HGSIM 0x100d9064
void __cdecl Fx_NewMuzzleFlash(float x, float y, float z, float vx, float vy, float vz, void *owner)
{
    float dx = (float)((double)x - (double)g_camera->x);
    float dy = (float)((double)y - (double)g_camera->y);
    float dz = (float)((double)z - (double)g_camera->z);
    EmitterParticle *slot;
    FxPtr o;
    MdlPtr node;
    float sx, sy, sz;
    int i;

    if (Vec_Length(dx, dy, dz) > (double)g_camera->farPlane.f32)
        return;
    slot = (EmitterParticle *)SlotPool_Take(owner);
    if (slot == 0)
        return;
    o = Fx_New((FxUpdateRt_Of(RT_Fx_MoveOrDropA)), (FxDrawRt_Of(RT_Fx_DrawLine)), (void *)slot, 0);
    if (o == 0) {
        SlotPool_Release(owner, (int)slot->index);
        return;
    }
    slot->at004 = o->index;
    slot->drift[2].u32 = 0;
    slot->drift[1].u32 = 0;
    slot->drift[0].u32 = 0;
    o->flags = 1;
    node = (o->node)->object;
    node->bounds[0].radius.f32 = (float)Vec_Length(vx, vy, vz);
    node->bounds[0].world[0].f32 = x;
    node->bounds[0].world[1].f32 = y;
    node->bounds[0].world[2].f32 = z;
    node->bounds[0].local[0].u32 = 0;
    node->bounds[0].local[1].u32 = 0;
    node->bounds[0].local[2].u32 = 0;
    o->vel[0].f32 = vx;
    o->vel[1].f32 = vy;
    o->vel[2].f32 = vz;
    sx = (float)((double)vx / (double)g_miscK16);
    sy = (float)((double)vy / (double)g_miscK16);
    sz = (float)((double)vz / (double)g_miscK16);
    dx = sx;
    dy = sy;
    dz = sz;
    Node_RelinkMovedTree(o->node);
    Node_SetLocalPosition(o->node, W6h_Bits(x), W6h_Bits(y), W6h_Bits(z));
    Node_Update(o->node);
    o->startTime = g_simTime;
    /* 1.2 (0x100be504): 16 points of 0x32 bytes in its particle layout (1.0: 32 of 0x2a) */
    for (i = 0; i < W32_REC_NPT; i++) {
        FxParticle *part = FX_PART(o, i);

        part->flags = 1;
        dx = (float)((double)dx + (double)sx);
        dy = (float)((double)dy + (double)sy);
        dz = (float)((double)dz + (double)sz);
        part->pos[0].f32 = (float)(((double)Rand_Mod(10) + (double)dx) - (double)g_miscK5);
        part->pos[1].f32 = (float)(((double)Rand_Mod(0x32) + (double)dy) - (double)g_miscK25);
        part->pos[2].f32 = (float)(((double)Rand_Mod(10) + (double)dz) - (double)g_miscK5);
    }
}
