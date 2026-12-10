#include "anim_step.h"
#include "../data/unitparts.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../data/mono.h"
#ifdef _MSC_VER
#include <intrin.h>
#endif
#include "../util/access.h"
#include "../util/util.h"
#include "menu_set.h"
#include "radio_expire.h"
#include "../misc/fns_1004.h"
#include "debug_file.h"
#include "../world/cell_for.h"
#include "ai_state.h"
#include "../world/str_compare.h"
#include "../crt/crt_c.h"
#include "../files/crt_f.h"
#include "audio_mission.h"
#include "../hud/render_submit.h"
#include "../debug/mono_clear.h"
#include "../libm/hg_math.h"
#include "../data/objectives.h"
#include "../data/missions.h"
#include "../data/readout.h"
#include "../data/orders.h"
#include "../data/consts9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "group_leader_3.h"
#include "nav_add.h"
#include "../crt/crt_f_4.h"
#include "../crt/str_compare.h"
#include "../debug/debug_file.h"
#include "../util/vec_normalise_2.h"
static const char g_orderLogState[64] = "%6ld : %2d Mech %2d : state %8s %4s %2d, objective %4s %-12s\n";  /* "%6ld : %2d Mech %2d : state %8s %4s %2d, objective" (was 0x10131324) */
static const char g_orderTagNav[4] = "nav";  /* "nav" (was 0x10131320) */
static const char g_orderTagGt[4] = "gt";  /* "gt" (was 0x1013131c) */
static const char g_orderTagMech[8] = "mech";  /* "mech" (was 0x10131314) */

typedef double(__cdecl *W10_1SqrtFn)(double x);

/* the original's frame bytes ebp-k (k <= 0xc4) that hold the log line's strings: the sprintf output at ebp-0xa0 may run
 * on into the words above it as in the original */
#define W10_1FR(k) (frame + 0xc4 - (k))

// FUNCTION: HGSIM 0x1001484e
void __cdecl Ai_ExecuteOrder(UnitPtr obj, uint32_t order)
{
    uint8_t frame[0xc4];
    uint32_t side;
    const char *cc, *c8;
    UnitPtr unit;
    UnitPtr me;
    UnitPtr tgt;
    const MissionRow *p;
    int16_t at, z;
    int32_t zone;
    float dx, dy, dz, dist, ax, ay, az, sign, zero = 0.0f;

    if ((obj->flags.s16 & 0x10) != 0) {
        obj->flags.u16 &= 0xffef;
        obj->gearRec->mode.u32 = 0;
    }
    if ((order & 0xffff) != 3 && obj->group.u32 == (PTRTAB(g_playerSelf))->group.u32)
        obj->orderFlags.u32 &= 3;
    switch (order & 0xffff) {
    case 0:
        obj->control->at008.u32 = 0;
        obj->targetRange.u32 = 0;
        break;
    case 2:
        obj->fireTime.u32 = g_simTime + (uint32_t)Rand_Mod(10) * 0x16u;
        if ((uint32_t)Group_Leader(obj->group.s32) != g_playerSelf && obj->orderState.s16 == 7 &&
            (obj->navMark.u32 & 0x1000) != 0) {
            zone = Nav_Add(obj->number.u32, obj->posX.u32, obj->posY.u32, obj->posZ.u32);
            if (zone != -1) {
                g_nav.points[(uint32_t)zone].flags |= 1;
                g_nav.points[(uint32_t)zone].owner = obj->number.u32 | 0x200u;
                obj->navMark.u32 = (uint32_t)zone | 0x100u;
            }
        }
        break;
    case 3:
        obj->control->at008.u32 = 0;
        break;
    case 4:
        obj->control->at059 = 0;
        obj->orderFlags.u32 = 1;
        break;
    case 5:
        Nav_AddOwn(obj);
        break;
    case 7:
        Nav_AddAround(obj);
        break;
    case 8:
        side = obj->group.u32;
        p = Mission_Row((int32_t)side, g_missions.currentRow[side]);
        if (p->type == 0x100 && p->timeLimit > 0 && obj->kind.u32 == 1) {
            obj->control->at056 = 0;
            obj->at224.u32 = 0x100;
            obj->at228 = 1;
        }
        break;
    case 11:
        obj->orderFlags.u32 = 1;
        /* fall through */
    case 10:
        obj->flags.u16 |= 0x10;
        obj->gearRec->mode.u32 |= 3;
        obj->control->at008.u32 = 0;
        obj->targetRange.u32 = 0;
        break;
    case 13:
        at = obj->partnerKey.s16;
        if (at != 0 && (at & 0x200) != 0) {
            tgt = PTRTAB((uint32_t)(int32_t)at & 0xff);
            me = PTRTAB(Group_Leader(obj->group.s32));
            dx = (float)((double)*(float *)BYTES(UADDR(me, posX)) - tgt->posX.f32);
            dy = (float)((double)*(float *)BYTES(UADDR(me, posY)) - tgt->posY.f32);
            dz = (float)((double)*(float *)BYTES(UADDR(me, posZ)) - tgt->posZ.f32);
            dist = (float)hg_sqrt((double)dx * dx + (double)dy * dy + (double)dz * dz);
            sign = Rand_Mod(2) != 0 ? 1.0f : -1.0f;
            /* the cross product with (sign, 0, 0) as the original computes it */
            ax = (float)((double)dz * sign - (double)dy * zero);
            ay = (float)((double)dx * zero - (double)dz * zero);
            az = (float)((double)dy * zero - (double)dx * sign);
            Vec_Normalise(&ax, &ay, &az);
            ax = (float)((double)ax * dist);
            ay = (float)((double)ay * dist);
            az = (float)((double)az * dist);
            ax = (float)((double)tgt->posX.f32 + ax);
            ay = (float)((double)tgt->posY.f32 + ay);
            az = (float)((double)tgt->posZ.f32 + az);
            z = (int16_t)Nav_Add(obj->number.u32, *(uint32_t *)&ax, *(uint32_t *)&ay, *(uint32_t *)&az);
            if (z != -1)
                obj->orderKey.u16 = (uint16_t)(z | 0x100);
        }
        obj->control->at008.u32 = 0x3c800000;
        break;
    case 14:
        obj->control->at008.u32 = 0x3c800000;
        break;
    case 15:
        obj->coverEntry.u32 = 0;
        obj->at228 = 0x80000000u;
        obj->coverEntry.u32 = (uint32_t)Ai_PickEntry(obj, (void *)(uintptr_t)PTRTAB(obj->partnerKey.u16 & 0xff), 0x46ea6000u);
        break;
    default:     /* 1, 6, 9, 12 */
        break;
    }
    obj->orderState.u16 = (uint16_t)order;
    /* the AI log line "<time> : <side> Mech <id> : state <name> <kind> <n>, objective <kind> <goal>" */
    U32(W10_1FR(0xc4), 0) = U32(g_orderTagMech, 0);     /* "mech" */
    *W10_1FR(0xc0) = (uint8_t)g_orderTagMech[4];
    U16(W10_1FR(0xb8), 0) = U16(g_orderTagGt, 0);     /* "gt" */
    *W10_1FR(0xb6) = (uint8_t)g_orderTagGt[2];
    U32(W10_1FR(0x50), 0) = U32(g_orderTagNav, 0);     /* "nav" */
    unit = obj->gearRec->unit;
    cc = (const char *)((unit->orderKey.u16 & 0x200) != 0 ? W10_1FR(0xc4) : W10_1FR(0xb8));
    if ((unit->orderKey.u16 & 0x100) != 0)
        cc = (const char *)W10_1FR(0x50);
    c8 = (const char *)((unit->partnerKey.u16 & 0x200) != 0 ? W10_1FR(0xc4) : W10_1FR(0xb8));
    if ((unit->partnerKey.u16 & 0x100) != 0)
        c8 = (const char *)W10_1FR(0x50);
    if ((unit->partnerKey.u16 & 0x6000) != 0) {
        Str_Copy((char *)W10_1FR(0xb4),
                 Pairs_Find((short)unit->partnerKey.u16, g_orderGoalNames, 7));
        c8 += Str_Length(c8);
    } else {
        Text_IntToRadix(unit->partnerKey.u16 & 0xff, (char *)W10_1FR(0xb4), 10);
    }
    Crt_SPrintf((char *)W10_1FR(0xa0), g_orderLogState, g_simTime, unit->group.u32, unit->number.u32,
                g_orderStateNames[(int32_t)unit->orderState.s16].text, cc,
                unit->orderKey.u16 & 0xff, c8, (const char *)W10_1FR(0xb4));
    Debug_FileText((const char *)W10_1FR(0xa0));
}

/* the original's frame from ebp-0x378: the log line (0x6c bytes), the table line at ebp-0x30c (0x68 bytes) and the copy
 * of the unit at ebp-0x2a4 (1.0's 0x2a0 bytes; here sizeof(Unit), 1.2's 0x29c), one block so that a long line runs on as in the original */
