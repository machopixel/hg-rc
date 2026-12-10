#include "shot_step.h"
#include "../data/segment.h"
#include "../data/matchstats.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "blast_damage.h"
#include "obj_box.h"
#include "../world/collide_segment.h"
#include "shot_add.h"
#include "../ai/radio_expire.h"
#include "../ai/unit_pick.h"
#include "../misc/fns_1004.h"
#include "damage_part.h"
#include "../gear/obj_tree.h"
#include "../hud/weapon_muzzle.h"
#include "../libm/hg_math.h"
#include "../data/shots.h"
#include "../data/weapons.h"
#include "../data/netgame.h"
#include "../data/consts9.h"
#include "../data/game9.h"
#include "../data/view9.h"
#include "../ai/group_leader_3.h"
#include "../ai/target_damage.h"
#include "../fx/fx_spawn.h"
#include "../sound/radio_send.h"
#include "../util/math_atan.h"
#include "weapon_muzzle.h"
static const float g_shotK15B = 15.0f;  /* (was 0x10111220) */

typedef double(__cdecl *W26bFmodFn)(double x, double y);


/* The muzzle segment of Weapon_MuzzleRay / Collide_SegmentCells (0x38 bytes, as in the original frame): +0xc.. the end point,
   +0x30 the hit's distance. */
typedef struct {
    uint32_t w[14];
} W26Segment;

/* a hit counter of the statistics block by the hit unit's side (0, 1, 2) */
static void W26b_Count(int side, uint16_t *a0, uint16_t *a1, uint16_t *a2)
{
    if (side == 0)
        (*a0)++;        /* a counter of g_matchStats (data/matchstats.h) */
    else if (side == 1)
        (*a1)++;
    else if (side == 2)
        (*a2)++;
}

// FUNCTION: HGSIM 0x10021e8c
void __cdecl Shot_StepBeam(int idx)
{
    ShotRecord *shot = &g_beams[idx];
    Segment seg;
    uint32_t node[3], flags = 0, target, x, y, z;
    MdlPtr hit = 0;
    GearPtr rec;
    UnitPtr unit;
    float dx, dy, dz, angle;
    int found, i;

    if (shot->active.u == 0)
        return;
    if (shot->value34.i <= 0) {
        shot->active.u = 0;
        return;
    }
    if (Weapon_Get((int32_t)(shot->weapon.u))->kind.i == 6 || Weapon_Get((int32_t)(shot->weapon.u))->kind.i == 4)
        shot->active.u = 0;
    unit = PTRTAB(shot->owner.u);
    Node_GetPosition(shot->node, &node[0], &node[1], &node[2]);
    Weapon_MuzzleRay(unit, &seg);
    found = Collide_SegmentCells(&seg, &hit, (int)shot->owner.u);
    x = seg.endX.u32;
    shot->vel[0].u = x;
    y = seg.endY.u32;
    shot->vel[1].u = y;
    z = seg.endZ.u32;
    shot->vel[2].u = z;
    dx = (float)(((double)Float_OfBits(x) - (double)Float_OfBits(node[0])) / (double)g_shotK15B);
    dy = (float)(((double)Float_OfBits(y) - (double)Float_OfBits(node[1])) / (double)g_shotK15B);
    dz = (float)(((double)Float_OfBits(z) - (double)Float_OfBits(node[2])) / (double)g_shotK15B);
    for (i = 0; i < 0x10; i++) {
        shot->segments[i][0].f = (float)((double)i * (double)dx + (double)Float_OfBits(node[0]));
        shot->segments[i][1].f = (float)((double)i * (double)dy + (double)Float_OfBits(node[1]));
        shot->segments[i][2].f = (float)((double)i * (double)dz + (double)Float_OfBits(node[2]));
    }
    if (found != 0 && hit != 0) {
        /* beyond the weapon's range the original returns here, without the effect */
        if ((double)Float_OfBits(seg.length.u32) > (double)Weapon_Get((int32_t)(shot->weapon.u))->range.f)
            return;
        flags = hit->flags2;
        g_shotHitter = shot->owner.u;
        if ((flags & 0x100) != 0) {
            target = hit->level;
            if ((Weapon_Get((int32_t)(shot->weapon.u))->flags86.u & 8) != 0 && Rand_Mod(100) < 10) {
                rec = UNIT(target)->gearRec;
                if (rec->mode.s32 == 2 && rec->atbb7[2] == 0 && (rec->stateFlags & 0x20) == 0) {
                    if (target == g_playerSelf)
                        Radio_SendOrder(0x2a, -1);
                    else
                        Unit_StartAction(rec->unit, 0xa, 0, 1);
                    rec->noShotCount = 0x21f;
                }
            }
            UNIT(target)->effectNumber.u32 &= 0x7fffffffu;
            UNIT(target)->effectNumber.u32 = g_shotHitter & 0xffffu;
            shot->kindCopy.u |= 0x100;
            if ((shot->flags7e.u & 0x40) != 0)
                shot->kindCopy.u |= 0x1000;
            /* a facing angle the original computes and never uses */
            angle = (float)((double)(PTRTAB(target))->heading.f32 - Math_AtanTable(shot->vel[0].f, shot->vel[2].f));
            (void)hg_fmod((double)angle, 360.0);
            if (g_shotHitter == g_playerSelf)
                W26b_Count(Unit_SideOf((int)target), &STATS->at019, &STATS->at015, &STATS->at017);
            if (((int32_t)g_shotHitter) >= 0 && (PTRTAB(g_shotHitter))->group.u32 == (PTRTAB(g_playerSelf))->group.u32)
                W26b_Count(Unit_SideOf((int)target), &STATS->at02e, &STATS->at032, &STATS->at030);
            if (target == g_playerSelf)
                STATS->at01b++;
            if ((PTRTAB(target))->group.u32 == (PTRTAB(g_playerSelf))->group.u32)
                STATS->at034++;
            if (g_netRole == 0 ||
                (UNIT(target)->driver.u32 == 3 && UNIT(target)->owner.u32 == g_playerSelf) ||
                (target == g_playerSelf && g_shotHitter != g_playerSelf)) {
                rec = UNIT(target)->gearRec;
                rec->heat.f32 = (float)((double)rec->heat.f32 + (double)shot->value5c.f);
                Damage_Apply((int32_t)shot->owner.u, rec, 1, shot, (int32_t)hit->key);
            }
            if (target == g_playerSelf)
                shot->kindCopy.u |= 0x4000;
            Unit_SetFlagsNamed((int)shot->owner.u, target);
        } else if ((flags & 0x200) != 0) {
            shot->kindCopy.u |= 0x200;
            Target_Damage(shot->owner.u, hit, (float)(double)shot->value70.u, x, y, z);
        } else if ((flags & 0x400) != 0) {
            shot->kindCopy.u |= 0x200;
        } else {
            shot->kindCopy.u |= 0x400;
        }
    }
    if (found != 0 && (flags & 0x100) != 0) {
        /* deliberate fix: the camera point is the hit point; the original passes [ebp-0x8c],
           [ebp-0x94], [ebp-8], never written */
        Fx_SpawnEffect(shot->owner.u, hit, (int32_t)shot->kindCopy.u, Float_OfBits(x),
                     Float_OfBits(y), Float_OfBits(z), x, y, z, 0, 0, 0);
    }
}
