#include "../fx/fx_switch.h"
#include "../data/matchstats.h"
#include "../data/gameconfig.h"
#include "../data/shots.h"
#include "../data/scenenode.h"
#include "../data/gearparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../render/render_modes.h"
#include "../data/unitparts.h"
#include "damage_part.h"
#include "../ai/vec_add.h"
#include "gear_explode.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../world/node_world.h"
#include "../world/node_turn.h"
#include "../render/archive_item.h"
#include "obj_box.h"
#include "../hud/fx_draw.h"
#include "../hud/hud_draw_9.h"
#include "../gear/flashtext_start.h"
#include "../gear/gear_close_2.h"
#include "../files/crt_f.h"
#include "../hud/render_submit.h"
#include "../render/render_defs.h"
#include "../sound/mono_show.h"
#include "../gear/sound_pan.h"
#include "../fx/fx_step.h"
#include "../world/node_set_3.h"
#include "../world/node_clear.h"
#include "../ai/unit_pick.h"
#include "../misc/menu_key.h"
#include "../fx/view_request.h"
#include "../libm/hg_math.h"
#include "../../platform/damagelog.h"
#include "../world/bits_of.h"
#include "../ai/unit_move.h"
#include "../data/collide.h"
#include "../data/netgame.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "../render/plugin.h"
#include "../data/consts9.h"
#include "../data/strings9.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/view9.h"
#include "../data/records9.h"
#include "../fx/fx_draw_3.h"
#include "../gear/gear_on.h"
#include "../misc/flashtext_start.h"
#include "../render/sky_set_2.h"
#include "../sound/radio_send.h"
#include "../sound/sound_pan.h"
#include "../view/view_request.h"
#include "../world/node_launch.h"
static const char g_soundAFXWISTBB[12] = "AFXWISTB";  /* AFXWISTB (was 0x10145338) */
static const char g_soundAFXWISTB[12] = "AFXWISTB";  /* AFXWISTB (was 0x10145320) */
static const char g_soundAFXWISHR[12] = "AFXWISHR";  /* AFXWISHR (was 0x1014532c) */
static const double g_viewKZero = 0.0;  /* (was 0x1012b688) */
static const float g_viewKTwo = 2.0f;  /* (was 0x1012b680) */
static const float g_viewKTiny = 1.00000001e-07f;  /* (was 0x1012b684) */
static const float g_viewKThree = 3.0f;  /* (was 0x1012b690) */
static const float g_viewKOne = 1.0f;  /* (was 0x1012b670) */
static const float g_viewKHalf = 0.5f;  /* (was 0x1012b67c) */
static const float g_viewK1024 = 1024.0f;  /* (was 0x1012b674) */
static const float g_viewK0Point9 = 0.899999976f;  /* (was 0x1012b678) */

typedef int(__cdecl *W10Fn100687a3)(uint32_t box, float x, float y, float z, uint32_t radius, float *outX,
                                    float *outY, float *outZ);

/* the unit counts as here: the own unit, a single player game, or the own player's kind-3 unit */
static int W10_6Local(UnitPtr unit)
{
    return unit->number.u32 == g_playerSelf || g_netActive == 0 ||
           (unit->driver.u32 == 3 && unit->owner.u32 == g_playerSelf);
}

/* hides the part on the unit's node: Node_LaunchKey for a hard hit (no flag, not a kind-9 unit), else Node_RemoveKey */
static void W10_6Hide(UnitPtr unit, int32_t part, int flag, int any_kind)
{
    if (flag == 0 && (any_kind || unit->kind.u32 != 9))
        Node_LaunchKey(unit->node, (uint32_t)part);
    else
        Node_RemoveKey(unit->node, (uint32_t)part);
}

// FUNCTION: HGSIM 0x1006ad98
void __cdecl Damage_PartDestroyed(int32_t killer, GearPtr b, int32_t part, int32_t flag)
{
    UnitPtr unit = b->unit;
    int mine = unit->number.u32 == g_playerSelf;
    PartPtr pp;
    float x, y, z;
    int i;

    if (part == 0)
        return;
    /* 1.2 (0x1005ab68): in a network game, the local player destroying part 2 of a kind-4 unit sets off 16
       shockwaves at the unit's two nodes and scores it, without marking the part */
    if (unit->kind.u32 == 4 && g_netActive != 0 && part == 2 && (uint32_t)killer == g_playerSelf) {
        Node_GetPosition(b->at4c0, (uint32_t *)&x, (uint32_t *)&y, (uint32_t *)&z);
        for (i = 0; i < 6; i++)
            Fx_NewDebris(x, y, z, 0.0f, 0.0f, 0.0f, b->atbdb.s32);
        Node_GetPosition(b->at4c4, (uint32_t *)&x, (uint32_t *)&y, (uint32_t *)&z);
        for (i = 0; i < 10; i++)
            Fx_NewDebris(x, y, z, 0.0f, 0.0f, 0.0f, b->atbdb.s32);
        Score_RecordKill(killer, b);
        return;
    }
    pp = PART_AT(b->parts, (uint32_t)part - 1u);
    if ((pp->at036.s16 & 0x2000) != 0)
        return;
    pp->at008.u32 = 0;
    pp->at000.u32 = 0;
    pp->at036.u16 |= 0x2000;
    switch (part) {
    case 1:
        if (unit->kind.u32 == 1 || unit->kind.u32 == 9) {
            if (W10_6Local(unit)) {
                Score_RecordKill(killer, b);
            } else {
                pp->at008.u32 = 0x3f800000;
                pp->at036.u16 &= 0xdfff;
            }
        } else {
            W10_6Hide(unit, part, flag, 1);
        }
        return;
    case 2:
    case 7:
        Damage_PartDestroyed(killer, b, 3, 0);
        Damage_PartDestroyed(killer, b, 4, 0);
        Damage_PartDestroyed(killer, b, 1, 0);
        if (unit->kind.u32 != 1 && unit->kind.u32 != 9 && W10_6Local(unit))
            Score_RecordKill(killer, b);
        Node_GetPosition(b->at4c0, (uint32_t *)&x, (uint32_t *)&y, (uint32_t *)&z);
        for (i = 0; i < 6; i++)
            Fx_NewDebris(x, y, z, 0.0f, 0.0f, 0.0f, b->atbdb.s32);
        Node_GetPosition(b->at4c4, (uint32_t *)&x, (uint32_t *)&y, (uint32_t *)&z);
        for (i = 0; i < 10; i++)
            Fx_NewDebris(x, y, z, 0.0f, 0.0f, 0.0f, b->atbdb.s32);
        break;
    case 3:
    case 4:
        W10_6Hide(unit, part, flag, 0);
        return;
    case 5:
    case 6:
        if ((b->stateFlags & 0x20) != 0) {
            if (unit->kind.u32 == 1)
                Gear_OnPartEvent((uint32_t)killer, b, 2);
            return;
        }
        W10_6Hide(unit, part, flag, 0);
        b->at500.u32 = 0;
        b->stateFlags |= 0x20;
        if (unit->kind.u32 == 1 || unit->kind.u32 == 9) {
            if (Rand_Mod(2) != 0) {
                b->atc19.u32 = 1;
                b->atc1d = 0;
                b->flags |= 0x400;
            } else {
                b->atc19.u32 = 2;
                b->atc1d = 0;
                b->flags |= 4;
            }
            b->at568[2].f32 = (float)((double)(int32_t)Rand_NextTable() * g_viewKOne /
                                            g_viewK1024);
        }
        if (unit->kind.u32 == 1) {
            b->atc39.u32 += 0xe24;
            b->flags |= part == 5 ? 0x4000 : 0x2000;
        }
        if (mine && b->at510.s32 >= 0)
            Radio_SendOrder(0x2b, 3);
        b->at510.u32 = 0xffffffffu;
        b->at514.u32 = 0;
        b->at540.u32 = 0;
        b->at518 = 0;
        return;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        W10_6Hide(unit, part, flag, 1);
        return;
    default:     /* 8 and any other part */
        break;
    }
    W10_6Hide(unit, part, flag, 0);
    if (flag == 0 && b->mode.u32 != 4 && b->mode.u32 != 5 && W10_6Local(unit))
        Score_RecordKill(killer, b);
}

typedef void(__cdecl *W10_6SlotFn)(uint32_t flags, uint32_t on);

#define W10_6CELL(b, part, k) (b)->at617[part][k]

/* the throttle factor +0x500 scaled, a negative result (or -0) becoming 0 */
static void W10_6Scale500(GearPtr b, const float *factor)
{
    b->at500.f32 = (float)((double)b->at500.f32 * *factor);
    if ((b->at500.u32 & 0x80000000u) != 0)
        b->at500.u32 = 0;
}

// FUNCTION: HGSIM 0x1006b52f
void __cdecl Damage_PartHit(int32_t killer, GearPtr b, int32_t part, int32_t k, int32_t flag)
{
    UnitPtr unit = b->unit;
    int mine = unit->number.u32 == g_playerSelf;
    int act;        /* the own unit, not a quiet hit: the cockpit message */
    int32_t code;

    if (PART_AT(b->parts, (uint32_t)part - 1u) == 0)
        return;
    if (unit->kind.u32 != 1)
        return;
    if (mine)
        STATS->at136 += 1;
    if (part > GEAR_REAL_PARTS)
        return;     /* 1.2 bug fixed: part 17 has no system row */
    code = (int32_t)W10_6CELL(b, part, k);
    act = flag == 0 && mine;
    switch (code) {
    case 0:
        if (k < b->atb67[part])
            Damage_PartHit(killer, b, part, k + 1, 0);
        break;
    case 0x1bbc:
        W10_6CELL(b, part, k) = 0;
        break;
    case 0x1b8a:
        if (mine)
            STATS->at138 += 1;
        if (mine || g_netActive == 0 || (unit->driver.u32 == 3 && unit->owner.u32 == g_playerSelf))
            Gear_OnPartEvent((uint32_t)killer, b, part);
        break;
    case 0x1bee:
        if (act && (b->atbd3 & 0x200) == 0 && (b->atbd3 & 0x400) == 0 && b->mode.u32 == 2) {
            b->damageFlash = 1;
            if (b->atbaf != 0) {
                Radio_SendOrder(1, 3);
                b->atbaf = 0;
                /* 1.2 (0x1005b5c6): the fog state as (1, 0x200000), 1.0's code 2 (1.0 passed (0x200000, 1), a code
                   its renderers reject) */
                if (g_fogSwitch != 0)
                    SetState(RENDER_STATE_FOG, 0x200000);
                g_renderOptions.drawMode = 0;
            }
            if (b->atbb3 != 0) {
                Radio_SendOrder(0x10, 3);
                if (((u32a)g_gameMode) == 4)
                    View_RequestNext();
                b->atbb3 = 0;
            }
        }
        break;
    case 0x1c20:
        if (act && (b->atbd3 & 0x400) == 0 && b->mode.u32 == 2) {
            b->damageFlash = 2;
            if (b->atbab != 0) {
                Radio_SendOrder(0, 3);
                b->atbab = 0;
                Sky_SetNight(0, 0);
            }
            if (b->atc35 != 0) {
                Radio_SendOrder(2, 3);
                b->atc35 = 0;
            }
        }
        break;
    case 0x1c52:
        if (act && b->mode.u32 == 2) {
            b->damageFlash = 3;
            Radio_SendOrder(5, 3);
        }
        break;
    case 0x1c84:
        if ((b->atbd3 & 0x200) != 0)
            break;
        if (act && b->mode.u32 == 2)
            Radio_SendOrder(6, 2);
        W10_6Scale500(b, (&g_viewK0Point9));
        W10_6CELL(b, (*(u32a *)(((uint8_t *)g_partKinds) + ((uint32_t)part * 4u))), k) = 0;
        b->atc39.u32 += 0x712;
        break;
    case 0x1cb6:
        if (act && b->mode.u32 == 2)
            Radio_SendOrder(6, 2);
        W10_6Scale500(b, (&g_viewKHalf));
        b->atc39.u32 += 0x712;
        break;
    case 0x1ce8:
        if (act && b->mode.u32 == 2)
            Radio_SendOrder(7, -1);
        b->at500.u32 = 0;
        b->atc39.u32 += 0x712;
        break;
    case 0x1d1a:
        if (act) {
            if (b->atbb7[3] != 0)
                return;
            if (b->mode.u32 == 2)
                Radio_SendOrder(4, 2);
        }
        b->atbe3.u32 >>= 1;     /* (the original's "below 0" test of the unsigned result can never hold) */
        break;
    case 0x1d4c:
        if (act && b->mode.u32 == 2)
            Radio_SendOrder(4, 3);
        b->atbe3.u32 = 0;
        break;
    case 0x1d7e:
        if ((b->atbd3 & 0x200) != 0)
            break;
        if (act && b->mode.u32 == 2)
            Radio_SendOrder(8, 2);
        if (b->atbd7.u32 != 0)
            b->atbd7.u32 -= 1;
        break;
    case 0x1db0:
        if ((b->atbd3 & 0x200) != 0)
            break;
        if (act && b->mode.u32 == 2)
            Radio_SendOrder(9, 2);
        W10_6Scale500(b, (&g_viewK0Point9));
        break;
    case 0x1de2:
        if ((b->atbd3 & 0x200) != 0)
            break;
        if (act) {
            if (b->atbb7[1] != 0) {
                b->atbb7[1] = 0;
                return;
            }
            if (b->mode.u32 == 2)
                Radio_SendOrder(0x28, 2);
        }
        W10_6Scale500(b, (&g_viewK0Point9));
        if (b->atbd7.u32 != 0)
            b->atbd7.u32 -= 1;
        break;
    case 0x1e14:
        if (act) {
            if (b->atbb7[4] != 0)
                return;
            if (b->mode.u32 == 2)
                Radio_SendOrder(0x29, -1);
        }
        b->atc39.u32 += 0x712;
        break;
    case 0x1e46:
        if (act && b->mode.u32 == 2)
            Radio_SendOrder(0xc, 2);
        if ((b->unit)->kind.u32 == 1 || (b->unit)->kind.u32 == 9)
            b->atc15.u32 = ((b->unit)->control)->at059 != 0 ? 2 : 1;
        break;
    case 0x1e78:
        if (act && b->mode.u32 == 2)
            Radio_SendOrder(0xd, 2);
        break;
    case 0x2328:
        if (flag == 0 && b->mode.u32 == 2)
            Gear_CloseWeapon((uint32_t)killer, part, b);
        break;
    case 0x1f40:
        if (b->atbb7[0] != 0)
            return;
        if (act) {
            STATS->at13e = 1;
            if (b->mode.u32 == 2) {
                Radio_SendOrder(0xf, 2);
                g_collide.pendingSound = 1;
            }
        }
        b->atc39.u32 += 0x712;
        break;
    case 0x1eaa:
        if (flag != 0 || (b->stateFlags & 0x20) != 0 || b->mode.u32 != 2)
            break;
        if (b->atbb7[2] != 0)
            return;
        if (mine)
            Radio_SendOrder(0x2a, -1);
        else
            Unit_StartAction(b->unit, 0xa, 0, 1);
        b->noShotCount = 0x21f;
        break;
    default:
        break;
    }
    W10_6CELL(b, part, k) = 0;
}

typedef void(__cdecl *W10_6LogFn)(const char *format, ...);


/* the hit's sound away from the own unit: Sound_PlayAtPoint at the unit's offset from the camera, scaled by [0x1012b680] */
static void W10_6HitSound(UnitPtr unit, const char *name)
{
    const Camera *cam = g_camera;

    Sound_PlayAtPoint((float)(((double)cam->x - unit->posX.f32) * g_viewKTwo),
                 (float)(((double)cam->y - unit->posY.f32) * g_viewKTwo),
                 (float)(((double)cam->z - unit->posZ.f32) * g_viewKTwo), name,
                 (int)g_ownMarkOn, 0xa, unit);   /* the unit as the sound's owner key */
}

/* the sparks at the part's node (not for kind-10 objects): Fx_NewBurst with the shot's velocity */
static void W10_6Sparks(UnitPtr unit, int32_t part, const ShotRecord *shot, int32_t type)
{
    float x, y, z;
    NodePtr node = Node_FindLevel(unit->node, (uint32_t)part);

    if (node == 0 || unit->kind.u32 == 0xa)
        return;
    Node_GetPosition(node, (uint32_t *)&x, (uint32_t *)&y, (uint32_t *)&z);
    /* 1.2 (0x1005bfca): the sparks particles, also given the shot's ground kind +0x8e */
    if (W32_PARTICLES()) {
        Sparks_Start(x, y, z, shot->vel[0].f, shot->vel[1].f, shot->vel[2].f, type,
                       (int32_t)shot->weapon.u);
        return;
    }
    Fx_NewBurst(x, y, z, shot->vel[0].f, shot->vel[1].f, shot->vel[2].f, type);
}

// FUNCTION: HGSIM 0x1006c161
void __cdecl Damage_Apply(int32_t killer, GearPtr b, int32_t flag, ShotRecord *shot, int32_t part)
{
    static const int32_t spread[5] = {-5, -1, 0, 1, 5};      /* the original's ebp-0x24..-0x14 */
    UnitPtr unit = b->unit;
    int mine = unit->number.u32 == g_playerSelf;
    int hit = 0, i;
    int32_t dmg, sel, r, level = 0, armor;
    PartPtr pp;

    if (mine && GAMECFG->at001 != 0)
        return;
    if (g_steerOn == 0)
        return;
    if (g_netActive != 0 && !(unit->driver.u32 == 3 && unit->owner.u32 == g_playerSelf) && !mine)
        return;
    if (shot == 0 || part < 1 || part > 0x11)
        return;
    if ((part == 6 || part == 5) && unit->kind.u32 != 1 && unit->kind.u32 != 9)
        return;
    pp = PART_AT(b->parts, (uint32_t)part - 1u);
    armor = pp->at038.s32;
    if ((b->atbcf & 0x10) != 0)
        shot->value70.u += 2;
    if (shot->word7c == 3 || shot->word7c == 4)
        dmg = Render_Ftol((double)shot->value70.u - (double)pp->at000.f32 / g_viewKTwo);
    else
        dmg = Render_Ftol((double)shot->value70.u - (double)pp->at000.f32);
    if (dmg > 0) {
        dmg = Render_Ftol((double)dmg * shot->value74.f);
        if (!(pp->at000.f32 >= g_viewKTiny)) {
            pp->at000.u32 = 0;
            pp->at008.f32 = (float)((double)pp->at008.f32 - (double)dmg);
            pp->at036.u16 |= 0x4000;
            hit = 1;
        } else {
            switch (shot->word7c) {
            case 1:
                pp->at000.f32 = (float)((double)pp->at000.f32 - (double)dmg);
                pp->at036.u16 |= 0x8000;
                break;
            case 2:
                pp->at000.f32 = (float)((double)pp->at000.f32 - (double)dmg / g_viewKTwo);
                pp->at008.f32 = (float)((double)pp->at008.f32 - (double)dmg / g_viewKTwo);
                pp->at036.u16 |= 0x8000;
                pp->at036.u16 |= 0x4000;
                hit = 1;
                break;
            case 3:
            case 4:
                pp->at008.f32 = (float)((double)pp->at008.f32 - (double)dmg);
                pp->at036.u16 |= 0x4000;
                hit = 1;
                break;
            default:
                break;
            }
            if (!(pp->at000.f32 >= g_viewKTiny)) {
                pp->at008.f32 = (float)((double)pp->at008.f32 + pp->at000.f32);
                pp->at000.u32 = 0;
            }
        }
        if (flag != 0)
            W10_6Sparks(unit, part, shot, 2);
        if ((unit->flags.s16 & 0x2000) != 0) {
            if (mine)
                Sound_PlayNamedSlot(shot->sound, 0, 0, 5, 0x50);
            else
                W10_6HitSound(unit, shot->sound);
        }
    } else {
        if (!(pp->at000.f32 >= g_viewKTiny)) {
            pp->at000.u32 = 0;
            pp->at008.f32 = (float)((double)pp->at008.f32 - (double)shot->value78.u);
            pp->at036.u16 |= 0x4000;
            hit = 1;
        } else {
            pp->at000.f32 = (float)((double)pp->at000.f32 - (double)shot->value78.u);
            if (!(pp->at000.f32 >= g_viewKTiny)) {
                pp->at008.f32 = (float)((double)pp->at008.f32 + pp->at000.f32);
                pp->at000.u32 = 0;
                pp->at036.u16 |= 0x4000;
                hit = 1;
            }
            pp->at036.u16 |= 0x8000;
        }
        if (flag != 0) {
            if ((unit->flags.s16 & 0x2000) != 0) {
                if (mine)
                    Sound_PlayNamedSlot(Rand_Mod(2) != 0 ? (g_soundAFXWISTB) : (g_soundAFXWISHR),
                                 0xfffff830u, 0, 5, 0x50);
                else
                    W10_6HitSound(unit, (g_soundAFXWISTBB));
            }
            W10_6Sparks(unit, part, shot, 0);
        }
    }
    if (!(hg_fabs((double)hit) < (double)g_viewKTiny)) {
        if (!(pp->at008.f32 > g_viewKZero) && (pp->at036.s16 & 0x2000) == 0) {
            g_simDestroyShot = shot;        /* for the damage log only */
            Gear_OnPartEvent((uint32_t)killer, b, part);
            g_simDestroyShot = 0;
            return;
        }
        /* two system hits, the cell picked by chance and the damage; none for part 17, which has no system row
           (1.2 bug fixed) */
        for (i = 0; i < 2 && part <= GEAR_REAL_PARTS; i++) {
            r = Rand_Mod(100);
            sel = r < 5 ? spread[0] : r < 0x19 ? spread[1] : r < 0x4b ? spread[2] : r < 0x5f ? spread[3] : spread[4];
            sel += dmg / 0x32;
            if (sel >= b->atb67[part])
                sel = b->atb67[part];
            if (sel >= 0)
                Damage_PartHit(killer, b, part, sel, 0);
        }
    }
    Debug_DamageLogPrint((g_soundARMORFmtFINTERNALFmtFPOWERFmtDDAMAGEFmtL), (double)pp->at000.f32, (double)pp->at008.f32,
                                   shot->value70.u, dmg, part, (b->unit)->number.u32);
    if (armor != 0)
        level = 0xf - Render_Ftol(((double)pp->at008.f32 * g_viewKHalf +
                                   (double)pp->at000.f32 * g_viewKHalf) * g_viewKThree / (double)armor);
    Node_SetLevel((b->unit)->node, level, (uint32_t)part);
}
