#include "../hud/hud_draw.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../hud/hudobj_replay.h"
#include "../ai/ai_state_2.h"
#include "../hud/hud_draw_7.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../fx/vec_length.h"
#include "../hud/weapon_muzzle.h"
#include "../hud/hud_draw_8.h"
#include "../hud/ai_choose.h"
#include "../hud/render_submit.h"
#include "../files/crt_f.h"
#include "../libm/hg_math.h"
#include "../hud/cache_load.h"
#include "../hud/gfx_draw_2.h"
#include "../hud/gfx_draw.h"
#include "../data/weapons.h"
#include "../data/pool.h"
#include "../data/readout.h"
#include "../data/hud.h"
#include "../hud/hudobj.h"
#include "../data/texts.h"
#include "../data/consts9.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/screen9.h"
#include "../data/hud9.h"
#include "../data/state9.h"
#include "../data/strings9.h"
#include "../util/vec_length.h"
#include "weapon_flight.h"
#include "weapon_muzzle.h"

static uint32_t W10c_Bits(float f)
{
    union {
        float f;
        uint32_t u;
    } v;

    v.f = f;
    return v.u;
}

// FUNCTION: HGSIM 0x100c97c0
float __cdecl Weapon_FlightTime(UnitPtr obj, WSlotPtr wpn)
{
    GearPtr rec = obj->gearRec;
    const WeaponDef *kind = Weapon_Get((int32_t)(wpn->weaponKind.u32));
    float x, y, z, px, py, pz, vy, g, h, t;
    double s53;

    obj->at050 = rec->mountNodes[wpn->at11c];
    if (obj == 0 || obj->at050 == 0)
        return g_aimKZeroB;
    Weapon_MuzzleSegment(obj, &x, &y, &z, wpn);
    Vec_NormaliseTable(&x, &y, &z);
    vy = kind->speed.f * y;
    /* x87 at 53-bit precision: every step rounds to double, each fstp to float, as here */
    g = (float)((double)-g_gravity * (double)kind->gravity.i * (double)g_aimKHalf);
    Node_GetPosition(obj->at050, (uint32_t *)&px, (uint32_t *)&py, (uint32_t *)&pz);
    h = py - *(const float *)((const uint8_t *)UADDR(obj, at07c));
    s53 = hg_sqrt((double)vy * (double)vy -
                                         (double)g_aimKFour * (double)g * (double)h);
    t = (float)(((double)-vy - s53) / ((double)g_aimKTwo * (double)g));
    if (W10c_Bits(t) & 0x80000000u) {
        s53 = hg_sqrt((double)vy * (double)vy -
                                             (double)g_aimKFour * (double)g * (double)h);
        t = (float)((s53 + (double)-vy) / ((double)g_aimKTwo * (double)g));
    }
    return t;
}
