#include "anim_pick.h"
#include "../data/scenenode.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../util/access.h"
#include "sound_play.h"
#include "anim_fall.h"
#include "../gfx/resource_load.h"
#include "../view/camera_ground.h"
#include "../fx/fx_switch.h"
#include "../util/util.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/consts10.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "anim_set.h"
#include "anim_setup_2.h"
#include "../sound/sound_play.h"
static const char g_strAFXHGWKL[12] = "AFXHGWKL";  /* AFXHGWKL (was 0x1013bab8) */
static const float g_animKTiny = 1.00000001e-07f;  /* (was 0x1012b414) */
static const float g_animK0Point0161133 = 0.0161132812f;  /* (was 0x1012b40c) */
static const float g_animK0Point015625 = 0.015625f;  /* (was 0x1012b410) */
static const float g_animK0Point0142188 = 0.0142187504f;  /* (was 0x1012b428) */
static const float g_animK0Point0129687 = 0.0129687497f;  /* (was 0x1012b424) */
static const float g_animK0Point0117188 = 0.01171875f;  /* (was 0x1012b420) */
static const float g_animK0Point0078125 = 0.0078125f;  /* (was 0x1012b41c) */
static const float g_animK0Point00390625 = 0.00390625f;  /* (was 0x1012b418) */

#define W10_4R562(rec) (rec)->flags

static const uint32_t W10_4FALL[5] = {8, 0xd, 0x11, 0x15, 0x19};

/* falling over (record +0x562 bit 0x800 with no other state and no +0xc3d): the fall animation of the kind (0..4), else
 * (when clear is set) bit 0x800 goes off; 1 when the fall test held */
static int W10_4Fall(UnitPtr obj, GearPtr rec, int32_t kind, int clear)
{
    if ((W10_4R562(rec) & 0x800) == 0 || (W10_4R562(rec) & 0x60e) != 0 || rec->noShotCount != 0)
        return 0;
    if (kind >= 0 && kind <= 4)
        obj->animFlags.u32 = rec->animKind | W10_4FALL[kind];
    else if (clear)
        W10_4R562(rec) &= 0xf7ff;
    return 1;
}

/* a control byte of +0x54 set while the record is in no other state */
static int W10_4Ready(UnitPtr obj, GearPtr rec, uint32_t byte)
{
    return CBYTES(obj->control)[byte] != 0 && (W10_4R562(rec) & 0x60e) == 0 && rec->noShotCount == 0;
}

/* the animation of a speed tier: fall, or base + 1 / + 2 by the control bytes 0x57 / 0x58, or base */
static void W10_4Tier(UnitPtr obj, GearPtr rec, int32_t kind, int clear, uint32_t base)
{
    if (W10_4Fall(obj, rec, kind, clear))
        return;
    if (W10_4Ready(obj, rec, 0x57))
        obj->animFlags.u32 = rec->animKind | (base + 1);
    else if (W10_4Ready(obj, rec, 0x58))
        obj->animFlags.u32 = rec->animKind | (base + 2);
    else
        obj->animFlags.u32 = rec->animKind | base;
}

// FUNCTION: HGSIM 0x1004f257
void __cdecl Anim_PickForUnit(UnitPtr obj)
{
    GearPtr rec = obj->gearRec;
    float out[3], v, a[3], b[3];
    int32_t kind, moving = 1;

    g_animBusy = 1;
    kind = Anim_FallGroup((int)obj->at08c);
    if (!(rec->posY.value.f32 > g_animK0Point0161133)) {
        /* standing */
        moving = 0;
        obj->at094.u32 = 3;
        if (W10_4Fall(obj, rec, kind, 1)) {
        } else if (W10_4Ready(obj, rec, 0x57)) {
            obj->animFlags.u32 = rec->animKind | 1;
        } else if (W10_4Ready(obj, rec, 0x58)) {
            obj->animFlags.u32 = rec->animKind | 2;
        } else if ((W10_4R562(rec) & 0x10) != 0 && (W10_4R562(rec) & 0x60e) == 0 && rec->noShotCount == 0) {
            obj->at094.u32 = 1;
            obj->animFlags.u32 = rec->animKind | 3;
        } else if ((W10_4R562(rec) & 4) != 0) {
            obj->at094.u32 = 2;
            obj->animFlags.u32 = rec->animKind | 4;
        } else if ((W10_4R562(rec) & 0x400) != 0) {
            obj->at094.u32 = 2;
            obj->animFlags.u32 = rec->animKind | 5;
        } else {
            Anim_SetupUnit(obj);
        }
    } else {
        /* moving: the speed over [0x1012b410] picks the tier */
        double d = (double)obj->gearRec->posY.value.f32 - g_animK0Point015625;

        v = (float)d;
        if (!(d >= (double)g_animKTiny))
            v = 0.0f;
        if (W10_4Fall(obj, rec, kind, 1)) {
        } else if (W10_4Ready(obj, rec, 0x57)) {
            obj->at094.u32 = 3;
            obj->animFlags.u32 = rec->animKind | 0xb;
        } else if (W10_4Ready(obj, rec, 0x58)) {
            obj->at094.u32 = 3;
            obj->animFlags.u32 = rec->animKind | 0xc;
        } else {
            obj->animFlags.u32 = rec->animKind | 0xa;
        }
        if (!(v >= g_animK0Point00390625)) {
            obj->at094.u32 = 1;
        } else if (!(v >= g_animK0Point0078125)) {
            obj->at094.u32 = 2;
        } else if (!(v >= g_animK0Point0117188)) {
            obj->at094.u32 = 3;
        } else if (!(v >= g_animK0Point0129687)) {
            obj->at094.u32 = 1;
            W10_4Tier(obj, rec, kind, 1, 0x12);
        } else if (!(v >= g_animK0Point0142188)) {
            obj->at094.u32 = 2;
            W10_4Tier(obj, rec, kind, 0, 0x12);
        } else if (!(v >= g_animK0Point015625)) {
            obj->at094.u32 = 2;
            W10_4Tier(obj, rec, kind, 1, 0x12);
        }
        if (obj->at08c == 0xe && obj->at094.s32 > 2)
            obj->at094.u32 = 2;
        if (obj->control->at059 != 0)
            W10_4Tier(obj, rec, kind, 0, 0xe);
        if (((W10_4R562(rec) & 1) != 0 || (rec->unit)->at15c != 0) && (W10_4R562(rec) & 0x60e) == 0 &&
            rec->noShotCount == 0 && (W10_4R562(rec) & 0x800) == 0)
            obj->animFlags.u32 = rec->animKind | 9;
        if (obj->kind.u32 == 4 || obj->kind.u32 == 0xa)
            obj->at08c = obj->animFlags.u32;
    }
    if (obj->kind.u32 == 5) {
        obj->at094.u32 = 2;
        obj->animFlags.u32 = 0x17;
    }
    Anim_SetKindFlags(obj);
    if ((obj->at088 & 8) != 0) {
        /* 1.2 (0x1003fbb7): a moving unit's step raises dust at the lower foot (+0x4c4, else +0x4c0) against its
           velocity +0x548 */
        if (moving && W32_PARTICLES()) {
            Node_GetPosition(rec->at4c4, (uint32_t *)&a[0], (uint32_t *)&a[1], (uint32_t *)&a[2]);
            Node_GetPosition(rec->at4c0, (uint32_t *)&b[0], (uint32_t *)&b[1], (uint32_t *)&b[2]);
            if (a[1] < b[1]) {
                b[0] = a[0];
                b[1] = a[1];
                b[2] = a[2];
            }
            FootDust_Start(b[0], b[1], b[2], -rec->at548.f32, -rec->at54c.f32, -rec->at550.f32);
        }
        if (obj->number.u32 == g_playerSelf) {
            obj->at088 &= 0xfffffff7u;
            Camera_OffsetTo(obj, out);
            Sound_PlayAtPoint50B(*(uint32_t *)&out[0], *(uint32_t *)&out[1], *(uint32_t *)&out[2], (const char *)g_strAFXHGWKL,
                         g_ownMarkOn, obj);
        }
    }
    g_animBusy = 0;
}
