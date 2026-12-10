#include "weapon_fire.h"
#include "../data/matchstats.h"
#include "../data/gameconfig.h"
#include "../data/weapons.h"
#include "../data/scenenode.h"
#include "../data/gearparts.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../misc/fns_100d.h"
#include "../hud/weapon_muzzle.h"
#include "../fx/palette_load.h"
#include "../hud/render_submit.h"
#include "../world/model_get.h"
#include "obj_box.h"
#include "../gear/gearflags_bit10.h"
#include "../world/light_free.h"
#include "../ai/group_profile.h"
#include "../world/cell_for.h"
#include "../fx/node_set.h"
#include "../world/node_set.h"
#include "../world/node_set_2.h"
#include "../world/node_set_3.h"
#include "../hud/hud_draw.h"
#include "../fx/fx_switch.h"
#include "../world/bits_of.h"
#include "../world/world_interp.h"
#include "../data/shots.h"
#include "../data/consts9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/view9.h"
#include "../data/records10.h"
#include "../input/force_request12.h"
#include "../render/light_free.h"
#include "../render/light_set_3.h"
#include "../render/texture_set_4.h"
#include "../sound/radio_send.h"
#include "../util/vec_normalise_2.h"
#include "weapon_flight.h"
#include "weapon_is.h"
#include "weapon_muzzle.h"
#include "weapon_update.h"
static const float g_aimKTinyC = 1.00000001e-07f;  /* (was 0x1012bcdc) */
static const float g_aimK5 = 5.0f;  /* (was 0x1012bce0) */
static const float g_aimK45 = 45.0f;  /* (was 0x1012bcf0) */
static const float g_aimK25 = 25.0f;  /* (was 0x1012bcec) */
static const float g_aimK20B = 20.0f;  /* (was 0x1012bce8) */
static const float g_aimK15B = 15.0f;  /* (was 0x1012bce4) */
static const double g_aimK0Point8B = 0.8;  /* (was 0x1012bcf8) */
static const float g_aimK0Point0078125 = 0.0078125f;  /* (was 0x1012bcd8) */

/* 0x100d71b9 stays original (it rounds the 80-bit result of the CRT asin) */
typedef void(__cdecl *W10dAimFn)(uint8_t *obj, uint32_t node, uint32_t x, uint32_t y, uint32_t z, int big,
                                 const uint8_t *weapon, uint8_t *slot);


// FUNCTION: HGSIM 0x100d5446
int __cdecl Weapon_LaunchMissile(UnitPtr obj, const uint8_t *weapon, WSlotPtr slot)
{
    uint32_t light[14];       /* the original's 0x38-byte light record at ebp-0x64 (Light_Set reads +0..+0xc, +0x2c) */
    float x, y, z;            /* the launch direction (ebp-0x1c, -0x24, -0x2c) */
    float a, b, c;            /* the node's position (ebp-0x20, -0x28, -0x6c) */
    float speed, f;
    GearPtr me_rec; GearPtr rec;
    ShotRecord *p = 0;
    uint32_t self = g_playerSelf; CtrlPtr ctl;
    int ret = 1, mine, found = 0, big;
    int32_t i, k, v;

    me_rec = UNIT(self)->gearRec;
    if (obj == 0)
        return 0;
    rec = obj->gearRec;
    if (rec->mountNodes[slot->at11c] == 0)
        return 0;
    if (slot->at020.u32 == 0 || rec->noShotCount != 0)
        return 0;
    mine = (rec->unit)->number.u32 == g_playerSelf;
    if (mine) {
        if (g_forceFeedback != 0)       /* 1.2: its force-feedback request (1.0: Sim_10045f3b(kind, 0x2d, 0x32)) */
            Force_Request12(WDEF(weapon)->forceKind.u, 0, 0, 0);
        ctl = (rec->unit)->control;
        if (*(float *)BYTES(CADDR(ctl, at008)) >= g_aimK0Point0078125 && (rec->flags & 1) == 0) {
            v = (int32_t)((uint32_t)WDEF(weapon)->word74 + slot->at024 - rec->atbd7.u32);
            f = (float)v;
            if ((double)v > (double)g_aimKTinyC) {
                switch (Render_Ftol((double)f)) {
                case 1:
                    g_steerOffset = (float)((double)g_steerOffset + g_aimK5);
                    break;
                case 2:
                    g_steerOffset = (float)((double)g_steerOffset + g_aimK15B);
                    break;
                case 3:
                    g_steerOffset = (float)((double)g_steerOffset + g_aimK20B);
                    break;
                case 4:
                    g_steerOffset = (float)((double)g_steerOffset + g_aimK25);
                    break;
                default:
                    g_steerOffset = (float)((double)g_steerOffset + g_aimK45);
                    break;
                }
            }
        }
        STATS->at013 += 1;
    }
    if ((PTRTAB(obj->number.u32))->group.u32 == (PTRTAB(g_playerSelf))->group.u32)
        STATS->at02c += 1;
    if (slot->at020.s32 != -1 && !(GAMECFG->at000 != 0 && obj->number.u32 == g_playerSelf)) {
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
    if (WDEF(weapon)->value24.u != 0) {
        for (i = 0; !found && i < 0x200; i++) {
            p = &g_shots[i];
            if (p->kind.u == WDEF(weapon)->kind.u && p->active.u == 0 && p->node != 0)
                found = 1;
        }
        if (found) {
            /* the original's further tests for the case "mine" can never hold there */
            if (!mine)
                Weapon_UpdateRange(obj);
            p->slot = slot;
            p->sound = (const char *)(weapon + 0xc2);
            p->weaponFlags.u = WDEF(weapon)->flags.u;
            p->value30.u = slot->at010.u32;
            p->value34.u = WDEF(weapon)->life.u - slot->at010.u32;
            p->kindCopy.u = WDEF(weapon)->kind.u;
            p->value58.u = WDEF(weapon)->value40.u;
            p->value5c.u = WDEF(weapon)->value48.u;
            p->active.u = 1;
            p->value4c.u = WDEF(weapon)->word76;
            p->aim[0].u = slot->at018;
            p->aim[1].u = slot->at01c;
            p->owner.u = obj->number.u32;
            p->weapon.u = slot->weaponKind.u32;
            p->value70.u = WDEF(weapon)->value78.u + slot->at028;
            if ((rec->atbd3 & 0x400) != 0)
                p->value70.u += 2;
            p->value74.u = WDEF(weapon)->value7c.u;
            p->value78.u = WDEF(weapon)->value80.u;
            p->word7c = WDEF(weapon)->word84;
            p->flags7e.u = WDEF(weapon)->flags86.u;
            p->value152.u = 1;
            if ((p->flags7e.u & 0x20) != 0 && (p->flags7e.u & 1) != 0) {
                p->homing.u = (uint32_t)Render_Ftol((double)Weapon_FlightTime(obj, slot) / g_aimKTwoC);
                Weapon_MuzzleSegment(obj, &x, &y, &z, slot);
                rec->stateFlags |= 0x40;
                rec->stateFlags |= 0x8000;
            } else {
                p->homing.u = 0;
                Weapon_MuzzleSegment(obj, &x, &y, &z, slot);
            }
            Vec_Normalise(&x, &y, &z);
            if (WDEF(weapon)->kind.u == 0x45)
                y = (float)((double)y + g_aimK0Point8B);
            speed = *(const float *)(weapon + 0x3c);
            p->vel[0].f = (float)((double)speed * x);
            p->vel[1].f = (float)((double)speed * y);
            p->vel[2].f = (float)((double)speed * z);
            p->accel[1].f = (float)(-(double)g_gravity * (double)WDEF(weapon)->gravity.i);
            p->accel[2].u = 0;
            p->accel[0].u = 0;
            if ((WDEF(weapon)->flags.u & 0x20) != 0) {
                for (k = 0; k < 8; k++) {
                    Texture_SetFrame((int)(WDEF(weapon)->markBase.u + (uint32_t)k), 0);
                    Texture_SetMode((short)(WDEF(weapon)->markBase.u + (uint32_t)k), 1);
                }
            }
            big = p->kind.u == 0x3e || p->kind.u == 0x3f;
            Shot_AimNode((void *)(obj), p->node, Float_OfBits(*(uint32_t *)&x), Float_OfBits(*(uint32_t *)&y), Float_OfBits(*(uint32_t *)&z), big,
                                          weapon, slot);
            Node_RelinkMovedTree(p->node);
            Node_UnlinkCellsTree(p->node);
            Node_Update(p->node);
            Node_GetPosition(p->node, (uint32_t *)&a, (uint32_t *)&b, (uint32_t *)&c);
            p->pos[0].u = *(uint32_t *)&a;
            p->pos[1].u = *(uint32_t *)&b;
            p->pos[2].u = *(uint32_t *)&c;
            if (g_weaponFire.missileFired != 0) {
                p->light.u = (uint32_t)Light_FreeOne();
                light[0] = 1;
                light[1] = *(uint32_t *)&x;
                light[2] = *(uint32_t *)&y;
                light[3] = *(uint32_t *)&z;
                light[0x2c / 4] = 0x461c4000;
                Light_Set(p->light.i, 7, light);
            }
            p->shade.u = (uint32_t)Attach_Add(2, p);
            if (W32_PARTICLES()) {
                /* 1.2 (0x100bb425): the launch smoke at the weapon's mount node, rising 5 per frame */
                Node_GetPosition(rec->mountNodes[slot->at11c], (uint32_t *)&a,
                             (uint32_t *)&b, (uint32_t *)&c);
                GunSmoke_Start(a, b, c, 0.0f, 5.0f, 0.0f);
            }
            if (mine) {
                if (p->kind.u == 0x3e || p->kind.u == 0x41 || p->kind.u == 0x3f)
                    g_shotWatch.bigMissile = (uint32_t)(i - 1);
                else
                    g_shotWatch.bigMissile = 0xffffffffu;
            }
        }
    }
    if (!mine && Weapon_IsSpecialKind(slot->weaponKind.s32) != 0 && (uint32_t)obj->partnerKey.u16 == (g_playerSelf | 0x200u) &&
        (me_rec->atbcb & 2) != 0 && me_rec->atc49.u32 == 0) {
        me_rec->atc49.u32 = 0x43e;
        Radio_SendOrder(0x20, -1);
    }
    if (mine && me_rec->atc49.u32 != 0) {
        me_rec->atc49.u32 -= g_frameTime;
        if (me_rec->atc49.s32 < 0)
            me_rec->atc49.u32 = 0;
    }
    return ret;
}
