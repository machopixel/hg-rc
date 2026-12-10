#include "objective_test.h"
#include "../data/targetrecord.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../view/view.h"
#include "../debug/fns.h"
#include "../gear/sound_pan.h"
#include "../gear/flashtext_start.h"
#include "../data/groups.h"
#include "../data/objtext.h"
#include "../data/netgame.h"
#include "../data/readout.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/consts10.h"
#include "../ai/target_flags.h"
#include "../misc/flashtext_start.h"
#include "../sound/sound_pan.h"
#include "../world/fields.h"
static const float g_zoneKZero = 0.0f;  /* (was 0x1012b848) */
static const float g_zoneK4000 = 4000.0f;  /* (was 0x1012b844) */
static const float g_zoneK20000 = 20000.0f;  /* (was 0x1012b84c) */


/* Squared distance as the x87 at 53-bit precision: the float differences are stored, their products are exact. */
static double W10d_Dist2(float dx, float dy, float dz)
{
    return (double)dx * (double)dx + (double)dy * (double)dy + (double)dz * (double)dz;
}

static float W10d_Sub(float a, float b)
{
    return (float)((double)a - (double)b);
}

// FUNCTION: HGSIM 0x1007a4af
int __cdecl Objective_TestRow(const uint8_t *id, int32_t side)
{
    uint32_t index = id[0];
    uint32_t kind = (uint32_t)id[1] << 8;
    float dy = 0.0f, dx, dz, r;
    TargetRecord *rec;
    NavPoint *nav;
    UnitPtr o;
    UnitPtr me;
    float px, py, pz;
    int32_t i, count, inside;

    if (g_groups[side].leader < 0 && g_netActive == 0)
        return 0;
    if (kind == 0x200) {
        me = PTRTAB(index);
        for (i = 0; i < g_unitCount; i++) {
            o = PTRTAB(i);
            if (o->group.s32 != side || (o->flags.s16 & 6) != 0)
                continue;
            if (Unit_IsVehicleKind(o->kind.s32) == Unit_IsVehicleKind(me->kind.s32))
                dy = W10d_Sub(o->posY.f32, me->posY.f32);
            else
                dy = 0.0f;
            dz = W10d_Sub(o->posZ.f32, me->posZ.f32);
            dx = W10d_Sub(o->posX.f32, me->posX.f32);
            if ((double)g_zoneK4000 * (double)g_zoneK4000 >= W10d_Dist2(dx, dy, dz))
                return 1;
        }
        return 0;
    }
    if (kind == 0x400) {
        rec = TGT_AT(index);
        SceneObj_GetPosition(rec->object.s32, (uint32_t *)&px, (uint32_t *)&py, (uint32_t *)&pz);
        for (i = 0; i < g_unitCount; i++) {
            o = PTRTAB(i);
            if (o->group.s32 != side)
                continue;
            if (Unit_IsVehicleKind(o->kind.s32) != 0)
                dy = W10d_Sub(o->posY.f32, py);
            else
                dy = 0.0f;
            dz = W10d_Sub(o->posZ.f32, pz);
            dx = W10d_Sub(o->posX.f32, px);
            if ((double)g_zoneK20000 * (double)g_zoneK20000 >= W10d_Dist2(dx, dy, dz))
                return 1;
        }
        return 0;
    }
    if (kind == 0x100) {
        count = 0;
        inside = 0;
        nav = &g_nav.points[index];
        r = nav->radius;
        if (!(r > g_zoneKZero))
            r = 20000.0f;     /* 0x469c4000 */
        for (i = 0; i < g_unitCount; i++) {
            o = PTRTAB(i);
            if (o->group.s32 != side || (o->flags.s16 & 4) != 0)
                continue;
            count++;
            if (Unit_IsVehicleKind(o->kind.s32) != 0)
                dy = W10d_Sub(o->posY.f32, (*(const float *)&nav->pos[1]));
            else
                dy = 0.0f;
            dz = W10d_Sub(o->posZ.f32, (*(const float *)&nav->pos[2]));
            dx = W10d_Sub(o->posX.f32, (*(const float *)&nav->pos[0]));
            if (!((double)r * (double)r >= W10d_Dist2(dx, dy, dz)))
                continue;
            if (i == ((s32a)g_playerSelf) && (o->flags.s16 & 0x2000) != 0 && ((int16_t)nav->flags & 0x20) == 0 &&
                nav->state != 0) {
                nav->flags |= 0x20;
                nav->sides |= (uint16_t)(1u << ((uint32_t)side & 31u));
                Sound_PlayNamedSlot(g_soundAreaMarkedAll, 0xfffff63cu, 0, 5, 0x50);
            }
            inside++;
        }
        return count != 0 && inside != 0 && count == inside;
    }
    return 0;
}

// FUNCTION: HGSIM 0x1007a955
int __cdecl Objective_TestArea(const uint8_t *id, int32_t side)
{
    uint32_t index = id[0];
    uint32_t kind = (uint32_t)id[1] << 8;
    float dy = 0.0f, dx, dz, r;
    TargetRecord *rec;
    NavPoint *nav;
    UnitPtr o;
    UnitPtr me;
    float px, py, pz;
    int32_t i;

    if (g_groups[side].leader < 0 && g_netActive == 0)
        return 0;
    if (kind == 0x200) {
        me = PTRTAB(index);
        for (i = 0; i < g_unitCount; i++) {
            o = PTRTAB(i);
            if (o->group.s32 != side || (o->flags.s16 & 6) != 0)
                continue;
            if (Unit_IsVehicleKind(o->kind.s32) == Unit_IsVehicleKind(me->kind.s32))
                dy = W10d_Sub(o->posY.f32, me->posY.f32);
            else
                dy = 0.0f;
            dz = W10d_Sub(o->posZ.f32, me->posZ.f32);
            dx = W10d_Sub(o->posX.f32, me->posX.f32);
            if ((double)g_zoneK4000 * (double)g_zoneK4000 >= W10d_Dist2(dx, dy, dz))
                return 1;
        }
        return 0;
    }
    if (kind == 0x400) {
        rec = TGT_AT(index);
        SceneObj_GetPosition(rec->object.s32, (uint32_t *)&px, (uint32_t *)&py, (uint32_t *)&pz);
        for (i = 0; i < g_unitCount; i++) {
            o = PTRTAB(i);
            if (o->group.s32 != side)
                continue;
            if (Unit_IsVehicleKind(o->kind.s32) != 0)
                dy = W10d_Sub(o->posY.f32, py);
            else
                dy = 0.0f;
            dz = W10d_Sub(o->posZ.f32, pz);
            dx = W10d_Sub(o->posX.f32, px);
            if ((double)g_zoneK20000 * (double)g_zoneK20000 >= W10d_Dist2(dx, dy, dz))
                return 1;
        }
        return 0;
    }
    if (kind == 0x100) {
        nav = &g_nav.points[index];
        r = nav->radius;
        if (!(r > g_zoneKZero))
            r = 20000.0f;     /* 0x469c4000 */
        for (i = 0; i < g_unitCount; i++) {
            o = PTRTAB(i);
            if (o->group.s32 != side)
                continue;
            if (Unit_IsVehicleKind(o->kind.s32) != 0)
                dy = W10d_Sub(o->posY.f32, (*(const float *)&nav->pos[1]));
            else
                dy = 0.0f;
            dz = W10d_Sub(o->posZ.f32, (*(const float *)&nav->pos[2]));
            dx = W10d_Sub(o->posX.f32, (*(const float *)&nav->pos[0]));
            if ((double)r * (double)r >= W10d_Dist2(dx, dy, dz)) {
                if (i == ((s32a)g_playerSelf) && (o->flags.s16 & 0x2000) != 0 && ((int16_t)nav->flags & 0x20) == 0 &&
                    nav->state != 0) {
                    nav->flags |= 0x20;
                    nav->sides |= (uint16_t)(1u << ((uint32_t)side & 31u));
                    Sound_PlayNamedSlot(g_soundAreaMarkedAny, 0xfffff63cu, 0, 5, 0x50);
                }
                return 1;
            }
            /* outside: the entity's count +0x16c; at 2 its block +0x28 is scored to nobody (-2) */
            o->at16c += 1;
            if (o->at16c == 2 && o->gearRec != 0)
                Score_RecordKill(-2, o->gearRec);
        }
        return 0;
    }
    return 0;
}
/* dx * dx + c * c + dz * dz as the x87 at 53-bit precision (the height term is the constant c squared) */
static double W10d_Dist2Flat(float dx, float c, float dz)
{
    return (double)dx * (double)dx + (double)c * (double)c + (double)dz * (double)dz;
}

// FUNCTION: HGSIM 0x1007a005
int __cdecl Objective_TestOwn(const uint8_t *id, int32_t side)
{
    uint32_t index = id[0];
    uint32_t kind = (uint32_t)id[1] << 8;
    /* the side's entity, read before the side is tested (as the original does) */
    UnitPtr me = *(UnitPtr volatile *)&PTRTAB_SLOT(g_groups[side].leader);
    TargetRecord *rec;
    NavPoint *nav;
    UnitPtr o;
    float px, py, pz, r, dx, dy, dz;
    double d2;

    if (g_groups[side].leader < 0 && g_netActive == 0)
        return 0;
    if (kind == 0x200) {
        o = PTRTAB(index);
        if (Unit_IsVehicleKind(me->kind.s32) == Unit_IsVehicleKind(o->kind.s32)) {
            if ((o->flags.s16 & 6) != 0)
                return 0;
            dz = W10d_Sub(me->posZ.f32, o->posZ.f32);
            dy = W10d_Sub(me->posY.f32, o->posY.f32);
            dx = W10d_Sub(me->posX.f32, o->posX.f32);
            d2 = W10d_Dist2(dx, dy, dz);
        } else {
            if ((o->flags.s16 & 6) != 0)
                return 0;
            dz = W10d_Sub(me->posZ.f32, o->posZ.f32);
            dx = W10d_Sub(me->posX.f32, o->posX.f32);
            d2 = W10d_Dist2Flat(dx, g_zoneKZero, dz);
        }
        return (double)g_zoneK4000 * (double)g_zoneK4000 >= d2;
    }
    if (kind == 0x400) {
        rec = TGT_AT(index);
        SceneObj_GetPosition(rec->object.s32, (uint32_t *)&px, (uint32_t *)&py, (uint32_t *)&pz);
        if (Unit_IsVehicleKind(me->kind.s32) != 0) {
            dz = W10d_Sub(me->posZ.f32, pz);
            dx = W10d_Sub(me->posX.f32, px);
            d2 = W10d_Dist2Flat(dx, g_zoneKZero, dz);
        } else {
            dz = W10d_Sub(me->posZ.f32, pz);
            dy = W10d_Sub(me->posY.f32, py);
            dx = W10d_Sub(me->posX.f32, px);
            d2 = W10d_Dist2(dx, dy, dz);
        }
        return (double)g_zoneK20000 * (double)g_zoneK20000 >= d2;
    }
    if (kind == 0x100) {
        nav = &g_nav.points[index];
        r = nav->radius;
        if (!(r > g_zoneKZero))
            r = 20000.0f;     /* 0x469c4000 */
        if (Unit_IsVehicleKind(me->kind.s32) != 0) {
            dz = W10d_Sub(me->posZ.f32, (*(const float *)&nav->pos[2]));
            dx = W10d_Sub(me->posX.f32, (*(const float *)&nav->pos[0]));
            d2 = W10d_Dist2Flat(dx, g_zoneKZero, dz);
        } else {
            dz = W10d_Sub(me->posZ.f32, (*(const float *)&nav->pos[2]));
            dy = W10d_Sub(me->posY.f32, (*(const float *)&nav->pos[1]));
            dx = W10d_Sub(me->posX.f32, (*(const float *)&nav->pos[0]));
            d2 = W10d_Dist2(dx, dy, dz);
        }
        if (!((double)r * (double)r >= d2))
            return 0;
        if ((uint32_t)g_groups[side].leader == g_playerSelf && (me->flags.s16 & 0x2000) != 0 &&
            ((int16_t)nav->flags & 0x20) == 0 && nav->state != 0) {
            nav->flags |= 0x20;
            nav->sides |= (uint16_t)(1u << (me->group.u32 & 31u));
            Sound_PlayNamedSlot(g_soundAreaMarked, 0xfffff63cu, 0, 5, 0x50);
        }
        return 1;
    }
    return 0;
}