#include "../hud/hud_draw_7.h"
#include "../data/scenenode.h"
#include "../data/targetrecord.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "target_step.h"
#include "../gear/sound_pan.h"
#include "../misc/fns_1004.h"
#include "array_clear.h"
#include "../world/sceneobj_all.h"
#include "../debug/fns.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "ai_state_2.h"
#include "../data/readout.h"
#include "../data/consts9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/view9.h"
#include "../data/state9.h"
#include "../data/strings9.h"
#include "group_leader_3.h"
#include "target_check.h"
#include "../sound/sound_pan.h"
#include "../world/fields.h"
#include "../world/sceneobj_value2c.h"
#include "../util/vec_to.h"
static const char g_readoutStrAFXHDSAT[12] = "AFXHDSAT";  /* AFXHDSAT (was 0x10151d34) */

typedef float HG_MAY_ALIAS w7qf32;


/* The bits of a - b in single precision (the original: fld, fsub dword, fstp dword). */
static uint32_t W7q_Sub(uint32_t a, uint32_t b)
{
    union {
        float f;
        uint32_t u;
    } x, y;

    x.u = a;
    y.u = b;
    x.f = x.f - y.f;
    return x.u;
}

static float W7q_Float(uint32_t u)
{
    union {
        float f;
        uint32_t u;
    } x;

    x.u = u;
    return x.f;
}

/* The navigation point (g_nav.points). */

// FUNCTION: HGSIM 0x100ca996
int __cdecl Target_Relative(void)
{
    UnitPtr ent = PTRTAB(g_playerSelf);
    uint32_t index = ent->navSelection.u32 & 0xffu;
    NavPoint *t = &g_nav.points[(uint32_t)index];
    uint32_t x, y, z;
    float a, b, c, d;

    if ((uint32_t)t->state == 0)
        return 0;
    if (t->node != 0)
        Node_GetPosition(t->node, &t->pos[0], &t->pos[1], &t->pos[2]);
    x = t->pos[0];
    y = t->pos[1];
    z = t->pos[2];
    Vec_ToAngles(Float_OfBits(W7q_Sub(x, ent->posX.u32)), Float_OfBits(W7q_Sub(y, ent->posY.u32)), Float_OfBits(W7q_Sub(z, ent->posZ.u32)), &a, &b,
                      &c, &d);
    g_navAnswer.point[0] = Float_OfBits(x);
    g_navAnswer.point[1] = Float_OfBits(y);
    g_navAnswer.point[2] = Float_OfBits(z);
    g_navAnswer.heading = a;
    g_navAnswer.distance = b;
    g_navAnswer.flatDistance = c;
    g_navAnswer.pitch = d;
    g_navAnswer.selection = ent->navSelection.u32;
    t = &g_nav.points[(uint32_t)index];
    if (!(g_navAnswer.flatDistance >= t->radius) && ent->gearRec->turretMode.u32 != 1 &&
        ((int16_t)t->flags & 0x20) == 0) {
        t->flags = (uint16_t)(t->flags | 0x20u);
        t->sides = (uint16_t)(t->sides | (uint16_t)(1u << (ent->group.u32 & 31u)));
        Target_Step(ent, 1, 0);
        Sound_PlayNamedSlot((const char *)(g_readoutStrAFXHDSAT), 0xfffff63cu, 0, 5, 0x50);
    }
    return 1;
}

// FUNCTION: HGSIM 0x100cab7b
int __cdecl Nav_Check(int who, int index, uint32_t flags)
{
    UnitPtr ent;
    NavPoint *t;
    uint32_t x, y, z;
    uint32_t a, b, c, d;

    if (index < 0)
        return -1;
    if (index >= ((int32_t)g_nav.count))
        return -2;
    if ((flags & 0xeu) != 0)
        return -9;
    ent = PTRTAB(who);
    t = &g_nav.points[(uint32_t)index];
    if ((uint32_t)t->state == 0)
        return -3;
    if ((flags & 0x10000u) != 0 && ((int16_t)t->flags & 0x40) == 0)
        return -4;
    if (((int16_t)t->flags & 1) != 0) {
        if (t->owner != ((uint32_t)who | 0x200u))
            return -6;
    } else if ((flags & 0x100u) != 0) {
        return -6;
    }
    if ((uint32_t)t->group != ent->group.u32)
        return -6;
    if (t->node != 0)
        Node_GetPosition(t->node, &t->pos[0], &t->pos[1], &t->pos[2]);
    x = t->pos[0];
    y = t->pos[1];
    z = t->pos[2];
    Vec_ToAngles(Float_OfBits(W7q_Sub(x, ent->posX.u32)), Float_OfBits(W7q_Sub(y, ent->posY.u32)), Float_OfBits(W7q_Sub(z, ent->posZ.u32)), (float *)(&a), (float *)(&b),
                      (float *)(&c), (float *)(&d));
    ent->at0dc.u32 = x;
    ent->at0e0.u32 = y;
    ent->at0e4.u32 = z;
    ent->at0e8.u32 = a;
    ent->targetRange2.u32 = b;
    ent->targetRange.u32 = c;
    ent->at0ec = Float_OfBits(d);
    ent->at104 = Float_OfBits(x);
    ent->at108 = Float_OfBits(y);
    ent->at10c = Float_OfBits(z);
    ent->at110.u32 = a;
    ent->at100 = b;
    ent->at0fc = c;
    ent->at114 = d;
    return 1;
}

// FUNCTION: HGSIM 0x100cb299
int __cdecl Target_CheckObject(int who, int index, uint32_t flags)
{
    UnitPtr ent;
    TargetRecord *r;
    uint32_t x, y, z;
    uint32_t a, b, c, d;

    if (index < 0)
        return -1;
    if (index >= g_slotTableCount)
        return -2;
    if ((flags & 0x23u) != 0)
        return -9;
    ent = PTRTAB(who);
    r = TGT_AT((uint32_t)index);
    if ((r->flags.s16 & 4) != 0)
        return -3;
    /* the original masks 0x10000 with a 0/1 value, so this test never fires; kept as written */
    if (((flags & 0x10000u) & ((r->flags.s16 & 0x40) == 0 ? 1u : 0u)) != 0)
        return -4;
    if ((flags & 0x20000u) != 0 && Target_SideOf(index) != 0)
        return -9;
    if ((flags & 0x40000u) != 0 && Target_SideOf(index) != 1)
        return -9;
    if (g_targetsLocked == 0 && (r->flags.s16 & 0x1400) == 0 && (uint32_t)who == g_playerSelf)
        return -5;
    if ((r->flags.s16 & 0x800) != 0 && (uint32_t)who == g_playerSelf)
        return -5;
    if (SceneObj_Value2c(r->object.s32) == 0)
        return -8;
    if (SceneObj_Object(r->object.s32) == 0)
        return -8;
    SceneObj_GetPosition(r->object.s32, &x, &y, &z);
    Vec_ToAngles(Float_OfBits(W7q_Sub(x, ent->posX.u32)), Float_OfBits(W7q_Sub(y, ent->posY.u32)), Float_OfBits(W7q_Sub(z, ent->posZ.u32)), (float *)(&a), (float *)(&b),
                      (float *)(&c), (float *)(&d));
    if ((r->flags.s16 & 0x1000) == 0 && W7q_Float(b) > *((w7qf32 *)&g_aimK175000) &&
        (uint32_t)who == g_playerSelf)
        return -7;
    ent->at0dc.u32 = x;
    ent->at0e0.u32 = y;
    ent->at0e4.u32 = z;
    ent->at0e8.u32 = a;
    ent->targetRange2.u32 = b;
    ent->targetRange.u32 = c;
    ent->at0ec = Float_OfBits(d);
    return 1;
}
