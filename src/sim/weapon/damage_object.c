#include <string.h>
#include "../data/matchstats.h"
#include "../data/gameconfig.h"
#include "../data/modelobject.h"
#include "../data/targetrecord.h"
#include "../data/gearblock.h"
#include "../data/unitparts.h"
#include "../data/units.h"

#include "../ai/damage_object.h"
#include "gear_explode.h"
#include "damage_part.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../fx/vec_length.h"
#include "../gear/obj_tree.h"
#include "cache_use.h"
#include "../world/collide_segment.h"
#include "shot_add.h"
#include "../data/range.h"
#include "../data/collide.h"
#include "../data/netgame.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/view9.h"
#include "../data/consts10.h"
#include "../data/records10.h"
#include "../data/shots.h"
#include "../ai/target_damage.h"
#include "../ai/target_destroyed.h"
#include "../fx/fx_spawn_3.h"
#include "../gear/gear_explode.h"
#include "../util/math_atan.h"
#include "../util/vec_length.h"
#include "damage_object.h"
static const float g_damageKMinus45 = -45.0f;  /* (was 0x1012b648) */
static const float g_damageKMinus180 = -180.0f;  /* (was 0x1012b634) */
static const float g_damageKMinus135 = -135.0f;  /* (was 0x1012b64c) */
static const float g_damageKMinus0Point866 = -0.865999997f;  /* (was 0x1012b62c) */
static const float g_damageK71 = 71.0f;  /* (was 0x1012b624) */
static const float g_damageK6 = 6.0f;  /* (was 0x1012b614) */
static const float g_damageK51 = 51.0f;  /* (was 0x1012b620) */
static const float g_damageK45 = 45.0f;  /* (was 0x1012b640) */
static const float g_damageK360 = 360.0f;  /* (was 0x1012b638) */
static const float g_damageK31 = 31.0f;  /* (was 0x1012b61c) */
static const float g_damageK180 = 180.0f;  /* (was 0x1012b63c) */
static const float g_damageK135 = 135.0f;  /* (was 0x1012b644) */
static const float g_damageK101 = 101.0f;  /* (was 0x1012b628) */
static const float g_damageK0Point7071 = 0.707099974f;  /* (was 0x1012b630) */
static const float g_damageK0Point333333 = 0.333333343f;  /* (was 0x1012b618) */

#define W17_KIND(rec) ((rec)->unit)->kind.u32

uint32_t W17_KillerLeftover(float x, float z)
{
    uint32_t ax = Bits_OfFloat(x) & 0x7fffffffu;
    uint32_t az = Bits_OfFloat(z) & 0x7fffffffu;

    return !(Float_OfBits(ax) >= Float_OfBits(az)) ? ax : az;
}

// FUNCTION: HGSIM 0x10067ec6
void __cdecl Damage_Collision(GearPtr a, GearPtr b, ShotRecord *shot, uint32_t unsetKiller)
{
    int32_t killer = -2;
    int32_t part;
    double d;
    float angle;

    if (b != 0) {
        if (W17_KIND(a) == 9 && W17_KIND(b) != 9) {
            Gear_NetDamage(a);
            killer = (b->unit)->number.s32;
        } else if (W17_KIND(a) != 9 && W17_KIND(b) == 9) {
            Gear_NetDamage(GPTR(b));
        } else {
            killer = (int32_t)unsetKiller;
        }
    }
    if (!((double)g_collide.push[1].f >= ((double)g_damageKMinus0Point866))) {
        Damage_Apply(killer, a, 0, shot, 1);
        return;
    }
    if ((double)g_collide.push[1].f > ((double)g_damageK0Point7071)) {
        shot->value74.f = (float)((double)shot->value74.f / (double)g_rangeTwo);
        Damage_Apply(killer, a, 0, shot, 5);
        Damage_Apply(killer, a, 0, shot, 6);
        return;
    }
    d = (double)Math_AtanTable(-g_collide.push[0].f, -g_collide.push[2].f);
    d = d - (a->unit)->heading.f32;
    d = d - (a->unit)->at074.f32;
    angle = (float)d;
    if (!(d >= ((double)g_damageKMinus180)))                  /* the original compares st(0) before its rounding to a float */
        angle = (float)((double)angle + ((double)g_damageK360));
    else if ((double)angle > ((double)g_damageK180))
        angle = (float)((double)angle - ((double)g_damageK360));
    if ((double)angle > (double)g_rangeTiny)
        part = !((double)angle >= ((double)g_damageK45)) || (double)angle > ((double)g_damageK135) ? 2 : 3;
    else
        part = (double)angle > ((double)g_damageKMinus45) || !((double)angle >= ((double)g_damageKMinus135)) ? 2 : 4;
    Damage_Apply(killer, a, 0, shot, part);
}

/* the shake of a local kind-1 unit, after the draw `roll` (0 = shake) */
static void W17_Shake(GearPtr rec, int roll)
{
    UnitPtr unit;

    if (roll != 0 || rec->atbdb.u32 == 5)
        return;
    unit = rec->unit;
    if (unit->kind.u32 != 1)
        return;
    if (g_netActive != 0 && unit->number.u32 != g_playerSelf &&
        !(unit->driver.u32 == 3 && unit->owner.u32 == g_playerSelf))
        return;
    rec->atc15.u32 = (int8_t)unit->control->at059 != 0 ? 2 : 1;
}

// FUNCTION: HGSIM 0x1006788c
void __cdecl Damage_UnitCollision(GearPtr a, GearPtr b)
{
    ShotRecord shotRec;       /* the original's 0x158 bytes: one shot record and 2 unread bytes */
    ShotRecord *shot = &shotRec;
    int32_t rangeA, rangeB;
    float x, y, z, speed;
    int ownA = (a->unit)->number.u32 == g_playerSelf;
    int ownB = (b->unit)->number.u32 == g_playerSelf;

    if (GAMECFG->collisionDamage == 0)
        return;
    rangeA = a->atbdb.s32 + (ownA ? 0x14 : 0x50);
    rangeB = b->atbdb.s32 + (ownB ? 0x14 : 0x50);
    x = (float)((double)a->at554[0] - b->at554[0]);
    y = (float)((double)a->at554[1] - b->at554[1]);
    z = (float)((double)a->at554[2] - b->at554[2]);
    speed = (float)(Vec_Length(x, y, z) * ((double)g_damageK6));
    memset(shot, 0, sizeof(shotRec));     /* the sound +0x86 is 0; the original leaves the fields it does not set unset */
    if (!((double)speed > ((double)g_damageK0Point333333)))
        return;
    if (!((double)speed >= ((double)g_damageK31))) {
        shot->value70.u = 0xa;
        shot->value74.u = 0x3f000000;
        shot->value78.u = 0;
    } else if (!((double)speed >= ((double)g_damageK51))) {
        shot->value70.u = 0x14;
        shot->value74.u = 0x3f19999a;
        shot->value78.u = 5;
        W17_Shake(a, Rand_Mod(rangeA));
        W17_Shake(b, Rand_Mod(rangeB));
    } else if (!((double)speed >= ((double)g_damageK71))) {
        shot->value70.u = 0x1e;
        shot->value74.u = 0x3f333333;
        shot->value78.u = 0xa;
        W17_Shake(a, Rand_Mod(rangeA));
        W17_Shake(b, Rand_Mod(rangeB));
    } else if (!((double)speed >= ((double)g_damageK101))) {
        shot->value70.u = 0x3c;
        shot->value74.u = 0x3f333333;
        shot->value78.u = 0xf;
        W17_Shake(a, Rand_Mod(rangeA / 2));
        W17_Shake(b, Rand_Mod(rangeB / 2));
    } else {
        shot->value70.u = 0x4b;
        shot->value74.u = 0x3f333333;
        shot->value78.u = 0x14;
        W17_Shake(a, 0);
        W17_Shake(b, 0);
    }
    shot->word7c = 1;
    Damage_Collision(a, b, shot, W17_KillerLeftover(x, z));
}

/* the hit of an object of kind 0xb0 (+2 & 0xf0): its sound / effect by the flags of its table entry (0x109e9ba0) */
static void W17_HitB0(GearPtr a, MdlPtr obj)
{
    TargetRecord *entry = TGT_AT((uint32_t)obj->level);
    uint32_t id = (a->unit)->number.u32;

    STATS->at114 = (uint16_t)(STATS->at114 + 1);
    Damage_Apply(-2, a, 0, &g_collisionShot, 5);
    Damage_Apply(-2, a, 0, &g_collisionShot, 6);
    if ((entry->at002 & 1) != 0)
        Fx_SpawnSimple(id, 0x24, obj->bounds[0].world[0].u32, obj->bounds[0].world[1].u32, obj->bounds[0].world[2].u32, obj->bounds[0].world[0].u32, obj->bounds[0].world[1].u32,
                     obj->bounds[0].world[2].u32);
    else if ((entry->at002 & 2) != 0)
        Fx_SpawnSimple(id, 0x16, obj->bounds[0].world[0].u32, obj->bounds[0].world[1].u32, obj->bounds[0].world[2].u32, obj->bounds[0].world[0].u32, obj->bounds[0].world[1].u32,
                     obj->bounds[0].world[2].u32);
    Target_Destroyed(obj->level);
}

// FUNCTION: HGSIM 0x100680dd
void __cdecl Damage_ObjectCollision(GearPtr a, MdlPtr obj)
{
    ShotRecord shotRec;       /* the original's 0x158 bytes: one shot record and 2 unread bytes */
    ShotRecord *shot = &shotRec;
    int own = (a->unit)->number.u32 == g_playerSelf;
    int32_t range;
    double d;
    float speed;

    if (g_steerOn == 0)
        return;
    range = a->atbdb.s32 + (own ? 0x14 : 0x50);
    if (obj != 0 && (obj->flags2 & 0xf0) == 0xb0) {
        W17_HitB0(a, obj);
        return;
    }
    memset(shot, 0, sizeof(shotRec));     /* the sound +0x86 and the kind +0x7c are 0 */
    d = Vec_Length(a->at554[0], a->at554[1], a->at554[2]) * ((double)g_damageK6);
    speed = (float)d;
    if (!(d > ((double)g_damageK0Point333333)))                   /* the original compares st(0) before its rounding to a float */
        return;
    if (!((double)speed >= ((double)g_damageK31))) {
        shot->value70.u = 0xa;
        shot->value74.u = 0x3f000000;
        shot->value78.u = 0;
    } else if (!((double)speed >= ((double)g_damageK51))) {
        shot->value70.u = 0x14;
        shot->value74.u = 0x3f19999a;
        shot->value78.u = 5;
        W17_Shake(a, Rand_Mod(range));
    } else if (!((double)speed >= ((double)g_damageK71))) {
        shot->value70.u = 0x1e;
        shot->value74.u = 0x3f333333;
        shot->value78.u = 0xa;
        W17_Shake(a, Rand_Mod(a->atbdb.s32 + 0xa));
    } else if (!((double)speed >= ((double)g_damageK101))) {
        shot->value70.u = 0x3c;
        shot->value74.u = 0x3f333333;
        shot->value78.u = 0xf;
        W17_Shake(a, Rand_Mod(range / 2));
    } else {
        shot->value70.u = 0x4b;
        shot->value74.u = 0x3f333333;
        shot->value78.u = 0x14;
        W17_Shake(a, 0);
    }
    if (GAMECFG->collisionDamage != 0)
        Damage_Collision(a, 0, shot, 0);
    if (obj != 0 && (obj->flags2 & 0x200) != 0)
        Target_Damage((a->unit)->number.u32, obj, (float)(int64_t)shot->value70.u, obj->bounds[0].world[0].u32, obj->bounds[0].world[1].u32,
                     obj->bounds[0].world[2].u32);
}
