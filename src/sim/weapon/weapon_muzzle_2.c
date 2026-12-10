#include "../fx/fx_move.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../fx/fx_switch.h"
#include "../misc/fns_100d.h"
#include "../fx/gear_next.h"
#include "../render/mat3_mul.h"
#include "../ai/debug_file.h"
#include "../world/hud_shake.h"
#include "../fx/vec_length.h"
#include "../fx/fade_new.h"
#include "../fx/fx_new.h"
#include "../gear/camera_set.h"
#include "../fx/node_set.h"
#include "../world/node_world.h"
#include "../world/node_set.h"
#include "../world/node_set_2.h"
#include "../world/str_compare.h"
#include "../util/util.h"
#include "../ai/ai_defs.h"
#include "../crt/heap_alloc.h"
#include "../fx/palette_load.h"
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
#include "../util/mat3_mul.h"
#include "../util/mat_from.h"
#include "weapon_muzzle_2.h"
#include "weapon_target.h"
static const float g_callsKFour = 4.0f;  /* (was 0x1012bd3c) */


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

// FUNCTION: HGSIM 0x100d6f92
void __cdecl Weapon_MuzzleDirection(UnitPtr obj, float *a, float *b, float *c)
{
    float matrix[12];
    float p, q, r;
    GearPtr s;

    *b = 0.0f;
    *a = 0.0f;
    *c = 1.0f;                  /* 0x3f800000 */
    Node_WorldPoint(obj->at04c, (float *)&p, (float *)&q, (float *)&r);
    s = obj->gearRec;
    if ((s->flags & 4) != 0 || (s->flags & 0x400) != 0) {
        p = (float)((double)p + (double)s->ramp14.value.f32);
        if ((s->unit)->kind.u32 == 1 || (s->unit)->kind.u32 == 9)
            q = (float)((double)s->ramp04.value.f32 / (double)g_callsKFour + (double)q);
    } else {
        if ((s->unit)->kind.u32 == 1 || (s->unit)->kind.u32 == 9)
            q = (float)((double)s->ramp04.value.f32 / (double)g_callsKFour + (double)q);
        p = s->ramp14.value.f32;
    }
    Mat_FromAngles((float *)matrix, W6h_Bits(p), W6h_Bits(q), W6h_Bits(r), 0, 0, 0);
    Mat3_MulVec(matrix, a, b, c);
}

// FUNCTION: HGSIM 0x100d7111
void __cdecl Weapon_MuzzleMatrix(UnitPtr obj, void *dst)
{
    GearPtr s = obj->gearRec;
    WSlotPtr e = WSLOT_AT(s->slots, s->selectedSlot.u32);
    NodePtr node = s->mountNodes[e->at11c];
    uint32_t x, y, z;

    Weapon_TargetPoint(obj, &x, &y, &z, e);
    Node_SetMatrix(dst, (const void *)(Node_WorldMatrix(node)));
    Node_SetLocalPosition(dst, x, y, z);
}
