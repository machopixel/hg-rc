#include "target_check.h"
#include "../data/scenenode.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../misc/fns_1004.h"
#include "ai_state_2.h"
#include "sight_has.h"
#include "../data/readout.h"
#include "../data/consts9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/records10.h"
#include "group_leader_3.h"
#include "../util/vec_to.h"
static const float g_aimKHundredB = 100.0f;  /* (was 0x1012bc4c) */
static const float g_aimK0Point7 = 0.699999988f;  /* (was 0x1012bc44) */


static float W10d_Sub(float a, float b)
{
    return (float)((double)a - (double)b);
}

static int W10d_Close(UnitPtr w)
{
    return w->driver.s32 == 2 || (w->driver.s32 == 3 && w->owner.u32 == g_playerSelf);
}

// FUNCTION: HGSIM 0x100cada2
int __cdecl Target_CheckUnit(int32_t who, int32_t index, uint32_t flags)
{
    int isme = who == ((s32a)g_playerSelf);
    NodePtr node; GearPtr trec;
    UnitPtr t;
    UnitPtr w;
    float tx, ty, tz, dx, dy, dz, a, b, c, d, p0, p1, p2;
    int32_t level;
    int close;

    g_w24TargetSet = 0;
    if (index < 0)
        return -1;
    if (index >= g_unitCount)
        return -2;
    if ((flags & 0x15) != 0)
        return -9;
    w = PTRTAB(who);
    t = PTRTAB(index);
    close = W10d_Close(w);
    if (g_targetsLocked == 0 && (t->flags.s16 & 0x10) != 0 && who == ((s32a)g_playerSelf))
        return -3;
    if ((t->flags.s16 & 6) != 0)
        return -3;
    if (t->number.s32 == who)
        return -3;
    if ((flags & 0x10000) != 0 && (t->flags.s16 & 0x40) == 0)
        return -4;
    if ((flags & 0x20000) != 0 && Unit_SideOf(index) != 0)
        return -9;
    if ((flags & 0x40000) != 0 && Unit_SideOf(index) != 1)
        return -9;
    if (g_targetsLocked == 0 && (t->flags.s16 & 0x1400) == 0 && who == ((s32a)g_playerSelf))
        return -5;
    if ((t->flags.s16 & 0x800) != 0 && who == ((s32a)g_playerSelf))
        return -5;
    if (t->node == 0)
        return -8;
    if (Node_Object(t->node) == 0)
        return -8;
    tx = t->posX.f32;
    ty = t->posY.f32;
    tz = t->posZ.f32;
    if (close) {
        if (t->kind.s32 == 1) {
            trec = t->gearRec;
            if ((trec->flags & 8) != 0) {
                ty = W10d_Sub(ty, trec->speedLimit.f32);
            } else if (w->at1f0.s32 == 1) {
                /* the product of two floats is exact in the 53-bit register */
                ty = (float)((double)ty - (double)trec->speedLimit.f32 * (double)g_aimK0Point7);
            } else if (w->kind.s32 == 1 && Rand_Mod(2) != 0) {
                node = trec->aimNode;
                if (node != 0) {
                    Node_GetPosition(NPTR(node), (uint32_t *)&p0, (uint32_t *)&p1, (uint32_t *)&p2);
                    ty = p1;
                }
            }
        }
        if (w->kind.s32 == 1 && W10d_Close(w) && (w->orderState.s16 == 3 || w->orderState.s16 == 2)) {
            node = w->at04c;
            if (node != 0) {
                Node_GetPosition(NPTR(node), (uint32_t *)&p0, (uint32_t *)&p1, (uint32_t *)&p2);
                dx = W10d_Sub(tx, p0);
                dy = W10d_Sub(ty, p1);
                dz = W10d_Sub(tz, p2);
            } else {
                dx = W10d_Sub(tx, w->posX.f32);
                dy = W10d_Sub(ty, w->posY.f32);
                dz = W10d_Sub(tz, w->posZ.f32);
            }
        } else {
            dx = W10d_Sub(tx, w->posX.f32);
            dy = W10d_Sub(ty, w->posY.f32);
            dz = W10d_Sub(tz, w->posZ.f32);
        }
    } else {
        dx = W10d_Sub(tx, w->posX.f32);
        dy = W10d_Sub(ty, w->posY.f32);
        dz = W10d_Sub(tz, w->posZ.f32);
    }
    Vec_ToAngles(dx, dy, dz, &a, &b, &c, &d);
    /* the original leaves dy ([ebp-0x3c]) and the angle a ([ebp-0x10] of 0x100cbc6b) on the stack, where
       0x1000aa9e later reads them */
    g_w24TargetDy = dy;
    g_w24TargetAngle = a;
    g_w24TargetSet = 1;
    if ((t->flags.s16 & 0x1000) == 0 && b > g_aimK175000 && who == ((s32a)g_playerSelf))
        return -7;
    level = (int32_t)(t->gearRec->atbdf.u32 - w->gearRec->atbe3.u32);
    if (level > 4)
        level = 4;
    if (level < 0)
        level = 0;
    /* the range is an unsigned dword (fild of a qword with a zero top half); the quotient rounds to double */
    if (isme && level > 0 && (double)b / (double)g_aimKHundredB > (double)(*(u32a *)(((uint8_t *)g_readoutRanks) + ((uint32_t)level * 0x1du))) &&
        isme)
        return -7;
    w->at0dc.f32 = tx;
    w->at0e0.f32 = ty;
    w->at0e4.f32 = tz;
    w->at0e8.f32 = a;
    w->targetRange2.f32 = b;
    w->targetRange.f32 = c;
    w->at0ec = d;
    return 1;
}
