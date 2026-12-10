#include "../data/segment.h"
#include "../hud/weapon_muzzle.h"
#include "../data/units.h"
#include "../fx/gear_next.h"
#include "../hud/weapon_range.h"
#include "../ai/segment_compute.h"
#include "../misc/light_depth.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../fx/fx_move.h"
#include "../data/state9.h"
#include "../util/segment_compute.h"
#include "../util/segment_set.h"
#include "weapon_muzzle.h"
#include "weapon_muzzle_2.h"
#include "weapon_range.h"
#include "weapon_target.h"

typedef float HG_MAY_ALIAS w5c_f32;

// FUNCTION: HGSIM 0x100d6f16
void __cdecl Weapon_MuzzleRay(UnitPtr obj, Segment *out)
{
    float a;
    float b;
    float c;
    float d;
    float e;
    float f;

    Weapon_MuzzleDirection(obj, &a, &b, &c);
    Node_GetPosition(obj->at04c, (uint32_t *)&d, (uint32_t *)&e, (uint32_t *)&f);
    if (g_widgetsLeft != 0)
        e = (float)((double)e + (double)*(w5c_f32 *)(uintptr_t)g_widgetsLeft);
    Segment_Set(out, d, e, f, a, b, c, 150000.0f);
}

// FUNCTION: HGSIM 0x100d6ea7
void __cdecl Weapon_MuzzleSegment(UnitPtr obj, float *x, float *y, float *z, WSlotPtr q)
{
    Segment block;
    float a;
    float b;
    float c;
    float angle;

    Weapon_MuzzleRay(obj, &block);
    angle = (float)Weapon_RangeOfSlot(obj);
    Segment_PointAt(&block, angle);
    Weapon_TargetPoint(obj, (uint32_t *)&a, (uint32_t *)&b, (uint32_t *)&c, q);
    *x = (float)((double)block.endX.f32 - (double)a);
    *y = (float)((double)block.endY.f32 - (double)b);
    *z = (float)((double)block.endZ.f32 - (double)c);
}
