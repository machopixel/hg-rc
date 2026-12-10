#include "../weapon/weapon_fire.h"
#include "../data/emitter.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "fx_switch.h"
#include "../util/access.h"
#include "../hud/hud_draw_8.h"
#include "../hud/ai_choose.h"
#include "../misc/fns_100d.h"
#include "../util/util.h"
#include "vec_length.h"
#include "fx_new.h"
#include "../gear/gearflags_bit10.h"
#include "node_set.h"
#include "../world/node_set.h"
#include "../hud/render_submit.h"
#include "../files/crt_f.h"
#include "../hud/weapon_range.h"
#include "../hud/weapon_muzzle.h"
#include "palette_load.h"
#include "../ai/ai_target.h"
#include "../ai/segment_compute.h"
#include "fx_step.h"
#include "../libm/hg_math.h"
#include "fx_move.h"
#include "../hud/cache_load.h"
#include "../hud/gfx_draw_2.h"
#include "../hud/gfx_draw.h"
#include "../data/shots.h"
#include "../data/weapons.h"
#include "../data/netgame.h"
#include "../data/pool.h"
#include "../data/renderstate.h"
#include "../hud/hudobj.h"
#include "../data/texts.h"
#include "../data/consts9.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/screen9.h"
#include "../data/state9.h"
#include "../data/view9.h"
#include "../data/hud9.h"
#include "../data/strings9.h"
#include "../data/consts10.h"
#include "fx_new_3.h"
#include "../util/vec_length.h"
#include "../world/node_set_3.h"

static float W10dAsFloat(uint32_t u)
{
    union {
        float f;
        uint32_t u;
    } v;

    v.u = u;
    return v.f;
}

// FUNCTION: HGSIM 0x100d965e
void __cdecl Fx_NewTracer(uint32_t x, uint32_t y, uint32_t z, float vx, float vy, float vz, void *owner)
{
    const float *cam = (const float *)g_camera;
    EmitterParticle *slot;
    FxPtr obj;
    MdlPtr rec;
    float sx, sy, sz, px, py, pz;
    int i;

    if ((double)Vec_Length(W10dAsFloat(x) - cam[0], W10dAsFloat(y) - cam[1], W10dAsFloat(z) - cam[2]) >
        (double)cam[0x10])
        return;
    slot = (EmitterParticle *)SlotPool_Take(owner);
    if (slot == 0)
        return;
    obj = Fx_New((FxUpdateRt_Of(RT_Fx_MoveOrDropB)), (FxDrawRt_Of(RT_Fx_DrawPoint)), (void *)slot, 0);
    if (obj == 0) {
        SlotPool_Release(owner, (int)slot->index);
        return;
    }
    slot->at004 = obj->index;
    slot->drift[0].f32 = (float)(Rand_Mod(0x1f4) - 0xfa);
    slot->drift[1].u32 = 0;
    slot->drift[2].f32 = (float)(Rand_Mod(0x1f4) - 0xfa);
    obj->flags = 1;
    rec = (obj->node)->object;
    rec->bounds[0].radius.f32 = (float)Vec_Length(vx, vy, vz);
    rec->bounds[0].world[0].u32 = x;
    rec->bounds[0].world[1].u32 = y;
    rec->bounds[0].world[2].u32 = z;
    rec->bounds[0].local[0].u32 = 0;
    rec->bounds[0].local[1].u32 = 0;
    rec->bounds[0].local[2].u32 = 0;
    obj->vel[0].f32 = vx;
    obj->vel[1].f32 = vy;
    obj->vel[2].f32 = vz;
    sx = vx / g_miscK16;
    sy = vy / g_miscK16;
    sz = vz / g_miscK16;
    px = sx;
    py = sy;
    pz = sz;
    Node_RelinkMovedTree(NPTR(obj->node));
    Node_SetLocalPosition(NPTR(obj->node), x, y, z);
    Node_Update(NPTR(obj->node));
    obj->startTime = g_simTime;
    /* 1.2 (0x100beafe): 16 points of 0x32 bytes in its particle layout (1.0: 32 of 0x2a) */
    for (i = 0; i < W32_REC_NPT; i++) {
        FxParticle *p = FX_PART(obj, i);

        p->flags = 1;
        px = px + sx;
        py = py + sy;
        pz = pz + sz;
        /* x87 at 53-bit precision: int + float - float rounds to double, then to float */
        p->pos[0].f32 = (float)((double)Rand_Mod(10) + (double)px - (double)g_miscK5);
        p->pos[1].f32 = (float)((double)Rand_Mod(0x32) + (double)py - (double)g_miscK25);
        p->pos[2].f32 = (float)((double)Rand_Mod(10) + (double)pz - (double)g_miscK5);
    }
}
