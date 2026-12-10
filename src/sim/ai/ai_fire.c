#include "ai_fire.h"
#include "../world/bits_of.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../hud/render_submit.h"
#include "../util/access.h"
#include "segment_compute.h"
#include "fns.h"
#include "ai_better.h"
#include "ai_pick.h"
#include "../sound/mono_show.h"
#include "../world/model_point.h"
#include <stdint.h>
#include "list_for.h"
#include "ai_target.h"
#include "audio_mission.h"
#include "radio_expire.h"
#include "../util/util.h"
#include "ai_state_2.h"
#include "../libm/hg_math.h"
#include "../data/sight.h"
#include "../data/weapons.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/consts10.h"
#include "../input/ctl_nudge.h"
#include "../input/ctl_nudge_2.h"
#include "../misc/sight_can.h"
#include "../util/math_inside.h"
#include "../util/segment_compute.h"
#include "../weapon/weapon_curve.h"
#include "../weapon/weapon_slot_2.h"
#include "../weapon/weapon_slot_3.h"
#include "../util/vec_to.h"
static const float g_sightTinyB = 1.00000001e-07f;  /* (was 0x10111074) */
static const float g_sightMinus180 = -180.0f;  /* (was 0x10111084) */
static const float g_sightHalfB = 0.5f;  /* (was 0x10111078) */
static const float g_sight3840 = 3840.0f;  /* (was 0x10111068) */
static const float g_sight360B = 360.0f;  /* (was 0x10111080) */
static const float g_sight180 = 180.0f;  /* (was 0x1011107c) */
static const float g_sight11520 = 11520.0f;  /* (was 0x10111064) */

static uint32_t W10_Bits(float f)
{
    union {
        float f;
        uint32_t u;
    } v;

    v.f = f;
    return v.u;
}

static float W10_Float(uint32_t u)
{
    union {
        float f;
        uint32_t u;
    } v;

    v.u = u;
    return v.f;
}

// FUNCTION: HGSIM 0x10009fe8
float __cdecl Sight_SphereSegmentDistance(float x, float y, float z, float r, void *seg)
{
    const float *s = (const float *)seg;
    float dx, dy, dz, d, e, w, t;
    double dz53, q53;

    if (!(r >= g_sightTiny))
        return g_sightHuge;
    /* x87 at 53-bit precision. A value the original keeps on the stack after `fst dword` stays a double
     * here (dz53, q53); the stored float copy is the float. */
    dx = (float)((double)x - (double)s[0]);
    dy = (float)((double)y - (double)s[1]);
    dz53 = (double)z - (double)s[2];
    dz = (float)dz53;
    d = (float)(dz53 * (double)dz + (double)dx * (double)dx + (double)dy * (double)dy - (double)r * (double)r);
    if (W10_Bits(d) & 0x80000000u)
        return g_sightTen;
    e = (float)((double)dx * (double)s[6] + (double)dy * (double)s[7] + (double)dz * (double)s[8]);
    if (W10_Bits(e) & 0x80000000u)
        return g_sightHuge;
    q53 = (double)e / (double)s[0xc];
    e = (float)q53;
    w = (float)(q53 * (double)e - (double)d);
    if (W10_Bits(w) & 0x80000000u)
        return g_sightHuge;
    t = (float)((double)e - (double)r);
    if (W10_Bits(t) & 0x80000000u)
        return g_sightZero;
    if (!((double)Segment_Length(seg) > (double)t))
        return W10_Float(0x7f7fc99eu);
    return t;
}

typedef double(__cdecl *W10FmodFn)(double, double);

typedef double(__cdecl *W10SqrtFn)(double);
typedef double(__cdecl *W10FabsFn)(double);
#define W10_FABS(x) hg_fabs((double)(x))

/* One coordinate of the prediction, as the original's x87 sequence: n = trunc(t); s = n * [g_sightZeroB] (kept in
 * the register, stored as float for the velocity update); p += ((s * [g_sightHalfB] + v) * n); v += (float)s. */
static void W10_Predict(float t, float *v, float *p)
{
    int32_t n = Render_Ftol((double)t);
    double s = (double)n * (double)g_sightZeroB;

    *p = (float)(((s * (double)g_sightHalfB + (double)*v) * (double)n) + (double)*p);
    *v = (float)((double)*v + (double)(float)s);
}

// FUNCTION: HGSIM 0x1000c1ea
void __cdecl Ai_LeadAim(UnitPtr unit, float *heading, float *d, float *out)
{
    UnitPtr u = unit;
    uint32_t sel; WSlotPtr slot; GearPtr rec; GearPtr trec;
    UnitPtr tgt;
    const WeaponDef *kind;
    float dx, dy, dz, dot, vx, vy, vz, spd, speed, t, px, py, pz, a, b, c;

    sel = u->number.u32 == g_playerSelf ? u->selection.u32 : u->partnerKey.u16;
    if ((sel & 0xf00) != 0x200)
        return;
    tgt = PTRTAB(sel & 0xff);
    rec = u->gearRec;
    trec = tgt->gearRec;
    slot = WSLOT_AT(rec->slots, rec->selectedSlot.u32);
    kind = Weapon_Get((int32_t)(slot->weaponKind.u32));
    speed = kind->speed.f;
    dx = tgt->posX.f32 - u->posX.f32;
    dy = tgt->posY.f32 - u->posY.f32;
    dz = tgt->posZ.f32 - u->posZ.f32;
    vx = trec->at548.f32;
    vy = trec->at54c.f32;
    vz = trec->at550.f32;
    /* x87 at 53-bit precision: products of floats are exact, sums round to double */
    dot = (float)((double)dx * (double)vx + (double)dy * (double)vy + (double)dz * (double)vz);
    if (!(W10_FABS(vx) >= (double)g_sightTinyB) && !(W10_FABS(vy) >= (double)g_sightTinyB) &&
        !(W10_FABS(vz) >= (double)g_sightTinyB))
        return;
    spd = (float)hg_sqrt((double)vx * (double)vx + (double)vy * (double)vy +
                                                (double)vz * (double)vz);
    if (W10_Bits(dot) & 0x80000000u)
        spd = -spd;
    /* fcomp: equal or unordered gives 2.0 */
    if (!(W10_FABS(spd) < (double)speed || W10_FABS(spd) > (double)speed))
        t = W10_Float(0x40000000u);
    else
        t = (float)((double)u->targetRange2.f32 / ((double)speed - (double)spd));
    if (!(W10_FABS(t) >= (double)g_sightTinyB))
        return;
    if (!((double)kind->life.i >= (double)t))
        return;
    if ((double)((s32a)g_frameTime) >= (double)t)     /* only when t is past [0x1015dc80] */
        return;
    px = tgt->posX.f32;
    py = tgt->posY.f32;
    pz = tgt->posZ.f32;
    W10_Predict(t, &vx, &px);
    W10_Predict(t, &vy, &py);
    W10_Predict(t, &vz, &pz);
    out[0] = px;
    out[1] = py;
    out[2] = pz;
    px = px - u->posX.f32;
    py = py - u->posY.f32;
    pz = pz - u->posZ.f32;
    Vec_ToAngles(px, py, pz, &a, &b, &c, d);
    *heading = a - u->heading.f32;
    if (*heading > g_sight180)
        *heading = *heading - g_sight360B;
    else if (!(*heading >= g_sightMinus180))
        *heading = *heading + g_sight360B;
}

// FUNCTION: HGSIM 0x1000b587
int __cdecl Ai_FireDecisionChecked(UnitPtr obj, float a)
{
    UnitPtr o = obj;
    GearPtr rec = o->gearRec;
    int flag = 0, result = 0, ok = 0, okw, k = 0;
    int r = 0;
    float f1 = 10.0f, f2 = 10.0f;      /* 0x41200000 */
    const float base = 0.0f;
    float d = 0.0f, w = 0.0f, chk = 0.0f;
    const WeaponDef *entry = 0;
    int twin = o->kind.u32 == 1 || o->kind.u32 == 9;

    if (!(o->fireTime.s32 > ((s32a)g_simTime))) {
        r = Rand_Mod((int)o->byte1b6);
        o->fireTime.u32 = g_simTime + (uint32_t)r * 0xbu;
        if (Ai_WeaponBlocked(obj) != 0) {
            if (o->at1c2.u32 != 0)
                okw = Ai_MarkWeapons(obj, &flag);
            else
                okw = Ai_PickWeapon(obj, (uint32_t *)&flag);
            if (okw != 0)
                ok = 1;
            else
                ok = Ai_PickReadyWeapon(rec, 0, 0, &entry, 0);
        } else {
            if (Weapon_SlotHasFlags(rec, rec->selectedSlot.s32, 1) != 0)
                flag = 1;
            ok = Ai_PickReadyWeapon(rec, 0, 0, &entry, 0);
        }
        k = Weapon_SlotHasFlags(rec, rec->selectedSlot.s32, 0x40);
        if (k == 1) {
            WSlotPtr slot = WSLOT_AT(rec->slots, rec->selectedSlot.u32);

            Weapon_CurveLookup(slot->weaponKind.s32, o->targetRange.f32, &chk);
            o->at1c6 = chk;
        } else {
            o->at1c6 = 0;
        }
        /* x87 at 53-bit precision: each step rounds to double, the fstp to float */
        if (twin)
            d = (float)(((double)a - (double)o->at074.f32) / (double)g_sightTwoB);
        else
            d = a - o->at074.f32;
        if (k == 0)
            w = (float)hg_fmod((double)o->at064.f32 + (double)rec->ramp14.value.f32 +
                                                         (double)o->at0ec - (double)base, 360.0);
        else
            w = (float)hg_fmod((double)o->at064.f32 + (double)rec->ramp14.value.f32 +
                                                         (double)o->at0ec + (double)o->at1c6,
                                                     360.0);
        Ai_TargetRanges(rec, &f1, &f2);
        if (ok != 0 && Math_InsideBox2D(d, f1, w, f2) != 0 && r == 0) {
            if (Sight_CanSeeTarget(obj, 1) != 0) {
                if (o->at1c2.u32 != 0)
                    o->control->at028 = 1;
                else
                    o->control->at026 = 1;
                result = 1;
            }
            if (Weapon_SlotKindIs(rec, rec->selectedSlot.s32, 0x45) != 0) {
                o->control->at026 = 1;
                result = 1;
            }
        }
    }
    if (flag != 0 && result != 0)
        Ai_RandomHold(obj);
    if (result == 0)
        r = 0;
    if (twin) {
        o->control->at004.f32 =
            (float)((double)Ctl_NudgeFine(obj, a, r) * (double)g_sight11520 /
                    (double)g_sightOneAndHalfB);
        if (k == 0)
            o->control->at000.f32=
                (float)((double)-Ctl_NudgeSmall(obj, o->at0ec - base, r) *
                        (double)g_sight3840);
        else
            o->control->at000.f32=
                (float)((double)-Ctl_NudgeSmall(obj, o->at0ec + o->at1c6, r) *
                        (double)g_sight3840);
    } else {
        o->control->at004.f32 =
            (float)((double)Ctl_NudgeFine(obj, a, r) * (double)g_sight11520);
        o->control->at000.f32=
            (float)((double)-Ctl_NudgeSmall(obj, o->at0ec, r) * (double)g_sight3840);
    }
    if (result != 0) {
        if (entry != 0)
            rec->at4dc.u32 = g_simTime + WDEF(entry)->value54.u;
        else
            rec->at4dc.u32 = g_simTime + 0xbu;
    }
    return result;
}

/* the original's fcomp test "equal": also holds for an unordered compare */
#define W10_EQUAL(a, b) (!((a) < (b) || (a) > (b)))

// FUNCTION: HGSIM 0x1000b070
int __cdecl Ai_FireControl(UnitPtr obj, float heading)
{
    GearPtr rec = obj->gearRec;
    uint32_t flag = 0; const WeaponDef *entry = 0; WSlotPtr w;
    int fired = 0, shoot = 0, kind = 0, hit;
    int32_t r = 0;
    float v28 = 0.0f, v3c = 0.0f, dist, out[3], v30, v8, v40, arg;
    double base;

    if (obj->fireTime.s32 <= ((s32a)g_simTime)) {
        r = Rand_Mod(obj->byte1b6);
        obj->fireTime.u32 = g_simTime + (uint32_t)r * 11u;
        if (Ai_WeaponBlocked(obj) != 0) {
            if (obj->at1c2.u32 != 0)
                hit = Ai_MarkWeapons(obj, (int *)&flag);
            else
                hit = Ai_PickWeapon(obj, &flag);
            if (hit != 0)
                shoot = 1;
            else
                shoot = Ai_PickReadyWeapon(rec, 0, 0, &entry, 0);
        } else {
            if (Weapon_SlotHasFlags(rec, rec->selectedSlot.s32, 1) != 0)
                flag = 1;
            shoot = Ai_PickReadyWeapon(rec, 0, 0, &entry, 0);
        }
        kind = Weapon_SlotHasFlags(rec, rec->selectedSlot.s32, 0x40);
        if (kind == 1) {
            w = WSLOT_AT(rec->slots, rec->selectedSlot.u32);
            Weapon_CurveLookup(w->weaponKind.s32, obj->targetRange.f32, &v3c);
            obj->at1c6 = Float_OfBits(W10_Bits(v3c));
        } else {
            obj->at1c6 = 0;
        }
        Ai_LeadAim(obj, &heading, &dist, out);
        if (obj->kind.u32 == 1 || obj->kind.u32 == 9)
            v30 = (float)(((double)heading - obj->at074.f32) / g_sightTwoB);
        else
            v30 = (float)((double)heading - obj->at074.f32);
        base = (double)obj->at064.f32 + obj->gearRec->ramp14.value.f32 + obj->at0ec;
        if (kind == 0)
            v8 = (float)hg_fmod(base - v28, 360.0);
        else
            v8 = (float)hg_fmod(base + obj->at1c6, 360.0);
        v40 = rec->selectedSlot.u32 == rec->at5fb.u32 ? 5.0f : 10.0f;
        if (shoot != 0 && Math_InsideBox2D(v30, 1.0f, v8, v40) != 0) {
            Unit_SetTargetKey(obj, (short)obj->partnerKey.u16);
            if (r == 0) {
                if (Sight_CanSeeTarget(obj, 1) != 0) {
                    if (obj->at1c2.u32 != 0)
                        obj->control->at028 = 1;
                    else
                        obj->control->at026 = 1;
                    fired = 1;
                }
                if (Weapon_SlotKindIs(rec, rec->selectedSlot.s32, 0x45) != 0) {
                    obj->control->at026 = 1;
                    fired = 1;
                }
            }
        }
    }
    if (flag != 0 && fired)
        Ai_RandomHold(obj);
    if ((obj->partnerKey.u16 & 0xf00) == 0x200 &&
        !W10_EQUAL((UNIT(obj->partnerKey.u16 & 0xff)->control)->at008.f32, g_sightZeroB))
        r = 0;
    if (!fired)
        r = 0;
    obj->control->at004.f32 = (float)((double)Ctl_NudgeFine(obj, heading, r) *
                                                     g_sight11520);
    if (obj->kind.u32 == 1 || obj->kind.u32 == 9) {
        obj->control->at004.f32 =
            (float)((double)Ctl_NudgeFine(obj, heading, r) * g_sight11520 / g_sightOneAndHalfB);
        if (kind == 0)
            arg = (float)((double)obj->at0ec - v28);
        else
            arg = (float)((double)obj->at0ec + obj->at1c6);
        obj->control->at000.f32=
            (float)(-(double)Ctl_NudgeSmall(obj, arg, r) * g_sight3840);
    } else {
        obj->control->at004.f32 = (float)((double)Ctl_NudgeFine(obj, heading, r) *
                                                         g_sight11520);
        obj->control->at000.f32=
            (float)(-(double)Ctl_NudgeSmall(obj, obj->at0ec, r) * g_sight3840);
    }
    if (fired) {
        if (entry != 0)
            rec->at4dc.u32 = g_simTime + WDEF(entry)->value54.u;
        else
            rec->at4dc.u32 = g_simTime + 11u;
    }
    return fired;
}
