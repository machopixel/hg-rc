#include "weapon_fire.h"
#include "../data/segment.h"
#include "../data/matchstats.h"
#include "../data/gameconfig.h"
#include "../data/scenenode.h"
#include "../data/gearparts.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../fx/fx_switch.h"
#include "../util/access.h"
#include "../hud/hud_draw_8.h"
#include "../hud/ai_choose.h"
#include "../misc/fns_100d.h"
#include "../util/util.h"
#include "../fx/vec_length.h"
#include "../fx/fx_new.h"
#include "../gear/gearflags_bit10.h"
#include "../fx/node_set.h"
#include "../world/node_set.h"
#include "../hud/render_submit.h"
#include "../files/crt_f.h"
#include "../hud/weapon_range.h"
#include "../hud/weapon_muzzle.h"
#include "../fx/palette_load.h"
#include "../ai/ai_target.h"
#include "../ai/segment_compute.h"
#include "../fx/fx_step.h"
#include "../libm/hg_math.h"
#include "../fx/fx_move.h"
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
#include "../input/force_request12.h"
#include "../util/segment_compute.h"
#include "weapon_muzzle.h"
#include "weapon_range.h"
#include "weapon_update.h"
static const double g_aimKOneB = 1.0;  /* (was 0x1012bd10) */
static const double g_aimKOneAndHalfB = 1.5;  /* (was 0x1012bd18) */
static const float g_aimKOneAndHalf = 1.5f;  /* (was 0x1012bd08) */
static const float g_aimKMinus180 = -180.0f;  /* (was 0x1012bd28) */
static const float g_aimK360B = 360.0f;  /* (was 0x1012bd24) */
static const double g_aimK360 = 360.0;  /* (was 0x1012bd00) */
static const float g_aimK180 = 180.0f;  /* (was 0x1012bd20) */
static const double g_aimK16B = 16.0;  /* (was 0x1012bd30) */

// FUNCTION: HGSIM 0x100d4f71
int __cdecl Weapon_FireShot(UnitPtr obj, const uint8_t *weapon, WSlotPtr slot)
{
    Segment seg;              /* 1.2 keeps 0x44 bytes for it (ebp-0x58); Weapon_MuzzleRay fills the 0x38 of a segment */
    float a, b, c;            /* Node_GetPosition's three results (unused) */
    int ret = 1, mine, found = 0;
    GearPtr rec;
    ShotRecord *shot = 0;
    uint32_t self = g_playerSelf;
    int32_t i;

    (void)*(volatile uint32_t *)&UNIT(self)->gearRec;      /* read by the original, not used */
    if (obj == 0)
        return 0;
    rec = obj->gearRec;
    if (rec->noShotCount != 0)
        return 0;
    mine = (rec->unit)->number.u32 == self;
    if (mine) {
        STATS->at013 += 1;
        if (g_forceFeedback != 0)       /* 1.2 (0x100bafae): its force-feedback request for the own shot */
            Force_Request12(WDEF(weapon)->forceKind.u, 0, 0, 0);
    }
    if (slot->at020.s32 != -1 && !(GAMECFG->at000 != 0 && obj->number.u32 == self) &&
        (g_netActive == 0 || (obj->driver.u32 == 3 && obj->owner.u32 == self) || obj->number.u32 == self)) {
        if (slot->at020.s32 == -2) {
            slot->state.u32 = 0xffffffffu;
            return 1;
        }
        slot->at020.u32 -= 1;
        slot->at110->at002.u16 -= 1;
        if (slot->at110->at002.s16 <= 0) {
            slot->at108 += 1;
            if (slot->at108 == slot->at038.u32)
                slot->at108 -= 1;
            else
                slot->at110 = LINK_AT(slot->at110, 1);
        }
        if (slot->at020.s32 <= 0) {
            slot->at020.u32 = 0xfffffffeu;
            slot->state.u32 = 0xffffffffu;
            ret = 0;
        }
    }
    if ((PTRTAB(obj->number.u32))->group.u32 == (PTRTAB(self))->group.u32)
        STATS->at02c += 1;
    for (i = 0; !found && i < 20; i++) {
        shot = &g_beams[i];
        if (shot->active.u == 0)
            found = 1;
    }
    if (!found)
        return ret;
    /* the original's further tests for the case "mine" can never hold there */
    if (!mine)
        Weapon_UpdateRange(obj);
    shot->slot = slot;
    shot->sound = WDEF(weapon)->sound3;
    shot->weaponFlags.u = WDEF(weapon)->flags.u;
    shot->value30.u = slot->at010.u32;
    shot->value34.u = WDEF(weapon)->life.u - slot->at010.u32;
    shot->kindCopy.u = WDEF(weapon)->kind.u;
    shot->value58.u = WDEF(weapon)->value40.u;
    shot->value5c.u = WDEF(weapon)->value48.u;
    shot->active.u = 1;
    shot->value4c.u = WDEF(weapon)->word76;
    shot->aim[0].u = slot->at018;
    shot->aim[1].u = slot->at01c;
    shot->owner.u = obj->number.u32;
    shot->node = rec->mountNodes[slot->at11c];
    shot->weapon.u = slot->weaponKind.u32;
    shot->value70.u = WDEF(weapon)->value78.u + slot->at028;
    if ((rec->atbd3 & 0x400) != 0)
        shot->value70.u += 2;
    shot->value74.u = WDEF(weapon)->value7c.u;
    shot->value78.u = WDEF(weapon)->value80.u;
    shot->word7c = WDEF(weapon)->word84;
    shot->flags7e.u = WDEF(weapon)->flags86.u;
    Weapon_MuzzleRay(obj, &seg);
    Segment_PointAt(&seg, (float)Weapon_RangeOfSlot(obj));
    shot->vel[0].u = seg.endX.u32;
    shot->vel[1].u = seg.endY.u32;
    shot->vel[2].u = seg.endZ.u32;
    Node_GetPosition(shot->node, (uint32_t *)&a, (uint32_t *)&b, (uint32_t *)&c);
    if (WDEF(weapon)->kind.u == 6) {
        for (i = 0; i < 15; i++)
            Fx_NewSpark2(shot->segments[i], shot,
                         (uint32_t)i * 0x16u, 0x1f);
    } else if (WDEF(weapon)->kind.u == 4) {
        for (i = 0; i < 15; i += 2)
            Fx_NewSpark(shot->segments[i], shot,
                         (uint32_t)i * 0x16u);
    } else {
        for (i = 0; i < 15; i++)
            Fx_NewEffect(shot->segments[i], shot, 7);
    }
    return ret;
}

#define W10D_FMOD(x) hg_fmod((x), 360.0)


#define W10D_FLAGS(b) (b)->stateFlags

/* d - [0x1012bd24] above [0x1012bd20], d + it below [0x1012bd28] (unordered counts as below); the first test uses the
 * unrounded difference d, the second the stored float */
static float W10d_Wrap(double d)
{
    float f = (float)d;

    if (d > (double)g_aimK180)
        return (float)((double)f - g_aimK360B);
    if (!(f >= g_aimKMinus180))
        return (float)((double)f + g_aimK360B);
    return f;
}

// FUNCTION: HGSIM 0x100d6833
void __cdecl Weapon_AimState(GearPtr b)
{
    UnitPtr unit = b->unit;
    uint32_t kind, w86; NodePtr node;
    const WeaponDef *wdef;
    float dx, dy, dz, r, heading, aim, yaw, pitch, side;
    double d2, t;
    int inrange;

    if ((unit->driver.u32 == 2 || (unit->driver.u32 == 3 && unit->owner.u32 == g_playerSelf)) &&
        unit->at1e8.u32 != 0 && (W10D_FLAGS(b) & 0x80) != 0)
        return;
    kind = unit->kind.u32;
    W10D_FLAGS(b) &= 0xff7f;
    node = unit->node;
    /* The weapon definition of the selected slot. The original reads it before it tests the slot, also for an empty
       slot (kind -1): the flags it then finds before its table (1.2 0x101192a0) are 0, so "no weapon" ends below
       like a weapon without flag 1. */
    wdef = b->selectedSlot.s32 == -1 ? NULL : Weapon_Get((WSLOT_AT(b->slots, b->selectedSlot.u32))->weaponKind.s32);
    if (b->selectedSlot.s32 == -1 || unit->selection.u32 == 0 || (unit->selection.u32 & 0x1000) != 0 ||
        (unit->selection.u32 & 0x100) != 0 || wdef == NULL || (wdef->flags86.u & 1) == 0) {
        W10D_FLAGS(b) &= 0x7fff;
        W10D_FLAGS(b) &= 0xffbf;
        return;
    }
    dx = (float)((double)unit->posX.f32 - unit->at0dc.f32);
    dy = (float)((double)unit->posY.f32 - unit->at0e0.f32);
    dz = (float)((double)unit->posZ.f32 - unit->at0e4.f32);
    d2 = (double)dx * dx + (double)dy * dy + (double)dz * dz;
    r = wdef->value4c.f;
    inrange = !((double)r * r >= d2);
    if (inrange) {
        r = wdef->range.f;
        inrange = (double)r * r >= d2;
    }
    if (!inrange) {
        yaw = 17.0f;
        side = 17.0f;
        W10D_FLAGS(b) &= 0x7fff;
    } else {
        heading = (float)W10D_FMOD(W10D_FMOD((double)unit->heading.f32) + g_aimK360);
        if ((kind == 1 || kind == 9) && *(const int8_t *)BYTES(node->name) != 0x53) {
            t = W10D_FMOD((double)unit->at074.f32);
            aim = (float)(t * g_aimKOneAndHalf /
                          (((double)g_camera->fov.f32 - g_aimKOneB) *
                               g_aimKOneAndHalfB +
                           g_aimKOneB));
        } else {
            aim = (float)W10D_FMOD((double)unit->at074.f32);
        }
        pitch = W10d_Wrap((double)unit->at0e8.f32 - heading);
        yaw = W10d_Wrap((double)pitch - aim);
        side = (float)W10D_FMOD((double)b->ramp14.value.f32 + unit->at0ec);
        w86 = wdef->flags86.u;
        /* below [0x1012bd30], an unordered compare counting as below */
        if ((!(hg_fabs((double)yaw) >= g_aimK16B) &&
             !(hg_fabs((double)side) >= g_aimK16B)) ||
            ((w86 & 0x20) != 0 && (w86 & 1) != 0)) {
            W10D_FLAGS(b) |= 0x8000;
            if ((W10D_FLAGS(b) & 0x40) == 0) {
                W10D_FLAGS(b) |= 0x40;
                b->at4d8.u32 = 0x16a;
            } else if (b->at4d8.s32 <= 0 || (b->atbcf & 0x20) != 0) {
                b->at4d8.u32 = 0;
                W10D_FLAGS(b) |= 0x80;
            } else {
                b->at4d8.u32 -= g_frameTime;
            }
            return;
        }
    }
    (void)yaw;
    (void)side;
    W10D_FLAGS(b) &= 0x7fff;
    if ((W10D_FLAGS(b) & 0x40) != 0) {
        b->at4d8.u32 += g_frameTime;
        if (b->at4d8.s32 >= 0x16a)
            W10D_FLAGS(b) &= 0xffbf;
    }
}
