#include "../render/render_defs.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "ai_target.h"
#include "list_for.h"
#include "../debug/debug_slot.h"
#include "../hud/ai_choose.h"
#include "../debug/mono_clear.h"
#include "../net/hud_save.h"
#include "../files/crt_str.h"
#include "../view/view.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../files/crt_f.h"
#include "../gear/obj_tree.h"
#include "../data/view.h"
#include "../data/world.h"
#include "../data/sight.h"
#include "../data/weapons.h"
#include "../data/mono.h"
#include "../data/debug.h"
#include "../data/renderstate.h"
#include "../data/strings9.h"
#include "../data/tables9.h"
#include "../data/view9.h"
#include "../data/hud9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../util/math_atan.h"
#include "../weapon/weapon_slot_3.h"
static const float g_sightTwoPointTwo = 2.20000005f;  /* (was 0x10111094) */
static const float g_sightTwenty = 20.0f;  /* (was 0x10111088) */
static const float g_sightThree = 3.0f;  /* (was 0x10111050) */
static const float g_sightTenB = 10.0f;  /* (was 0x1011104c) */
static const float g_sightOnePointTwo = 1.20000005f;  /* (was 0x10111054) */
static const float g_sightHundred = 100.0f;  /* (was 0x10111048) */
static const float g_sight90B = 90.0f;  /* (was 0x1011108c) */
static const float g_sight27200 = 27200.0f;  /* (was 0x10111090) */

// FUNCTION: HGSIM 0x1000ae6e
void __cdecl Ai_TargetRanges(GearPtr obj, float *a, float *b)
{
    UnitPtr head = obj->unit;
    uint32_t flags = head->selection.u32;
    UnitPtr rec = 0;
    float first, second;

    if (flags & 0x200)
        rec = PTRTAB(flags & 0xff);
    if (rec != 0) {
        float x = rec->gearRec->radius.f32;
        float y = head->targetRange2.f32;
        float t = (float)((double)Math_AtanTable(x, y));

        if (!(y >= g_sightHundred) && !(t >= g_sightTenB))
            t = Float_OfBits(0x41200000u);          /* 10.0 */
        else if (t > g_sightTenB)
            t = Float_OfBits(0x41200000u);
        else if (!(t >= g_sightThree))
            t = Float_OfBits(0x40400000u);          /* 3.0 */
        first = t;
        second = first;
    } else {
        first = Float_OfBits(0x41200000u);
        second = first;
    }
    if (head->kind.u32 == 1 && obj->selectedSlot.u32 == obj->at5fb.u32) {
        *a = (float)((double)first * g_sightOnePointTwo);
        *b = (float)((double)second * g_sightOnePointTwo);
    } else if (Weapon_SlotHasFlags(obj, (int)obj->selectedSlot.u32, 1) != 0) {
        *a = (float)((double)first * g_sightOneAndHalfB);
        *b = (float)((double)second * g_sightOneAndHalfB);
    } else {
        *(u32a *)a = Bits_OfFloat(first);
        *(u32a *)b = Bits_OfFloat(second);
    }
}

// FUNCTION: HGSIM 0x1000c894
void __cdecl Ai_BuildWeaponTable(void)
{
    const float base = Float_OfBits(0x42340000u);       /* 45.0 */
    float step = (float)((double)base / g_sightTwenty);
    const WeaponDef *entry;
    WeaponCurve *out = WCURVE_AT(0);
    int i, j;

    for (i = 0; i < WEAPON_KINDS; i++) {
        entry = Weapon_Get(i);
        float angle, scale, amp;

        if ((entry->flags86.u & 0x40) == 0)
            continue;
        scale = (float)((double)entry->gravity.i * g_gravity);
        amp = entry->speed.f;
        out->kind = i;
        if (entry->kind.u == 0x45) {
            step = Float_OfBits(0x40900000u);           /* 4.5 */
            angle = Float_OfBits(0xc2340000u);          /* -45.0 */
        } else {
            step = (float)((double)base / g_sightTwenty);
            angle = 0.0f;
        }
        for (j = 0; j < 20; j++) {
            float s, c, q;

            angle = (float)((double)angle + step);
            out->angle[j].f = angle;
            s = (float)(((double)Math_SinTable(out->angle[j].f)) * amp);
            c = (float)(((double)Math_SinTable((float)((double)out->angle[j].f + g_sight90B))) * amp);
            q = (float)((double)s / scale);
            out->range[j].f = (float)((double)g_sightTwoB * c * q);
            if (entry->kind.u == 0x45) {
                out->range[j].f = (float)((double)out->range[j].f + g_sight27200);
                out->range[j].f = (float)((double)out->range[j].f * g_sightTwoPointTwo);
            }
        }
        out++;
        g_shotCurveCount = g_shotCurveCount + 1;
    }
}
