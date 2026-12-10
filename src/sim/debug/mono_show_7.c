#include "../ai/anim_step.h"
#include "../data/modelobject.h"
#include "../data/gameconfig.h"
#include "../data/gearparts.h"
#include "../data/unitparts.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../data/mono.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../ai/menu_set.h"
#include "../ai/radio_expire.h"
#include "../misc/fns_1004.h"
#include "../ai/debug_file.h"
#include "../world/cell_for.h"
#include "../ai/ai_state.h"
#include "../world/str_compare.h"
#include "../crt/crt_c.h"
#include "../files/crt_f.h"
#include "../ai/audio_mission.h"
#include "../hud/render_submit.h"
#include "mono_clear.h"
#include "../libm/hg_math.h"
#include "../data/objectives.h"
#include "../data/missions.h"
#include "../data/readout.h"
#include "../data/orders.h"
#include "../data/consts9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../ai/group_leader_3.h"
#include "../ai/nav_add.h"
#include "../crt/crt_f_4.h"
#include "../crt/str_compare.h"
#include "debug_file.h"
#include "../util/vec_normalise_2.h"
#include "mono_show_7.h"
static const char g_orderLogBadTarget[48] = "%6ld : %2d **** Mech %2d has invalid target\n";  /* "%6ld : %2d **** Mech %2d has invalid target\n" (was 0x101310d4) */
static const char g_orderMonoLine[120] = "%c%2.2d/%1.1d % 2.2d/%3.3s/%3.3d  %3.3s %1.1s% 3.3d %1.1s %3.3d %4.4s %6.6ld %4.4d %2.2s %4.0f %5.4f %10.10s %c%c%1.1s";  /* "%c%2.2d/%1.1d % 2.2d/%3.3s/%3.3d  %3.3s %1.1s% 3.3" (was 0x1013105c) */
static const char g_orderModeNone[8] = "    ";  /* "    " (was 0x10131054) */
static const char g_orderAimNone[4] = " ";  /* " " (was 0x10131050) */
static const char g_orderMonoHeader[84] = " GP     Objective  AIs  cTgt  aTgt  Man  Range Thtl St THit  Turn        Name   ";  /* " GP     Objective  AIs  cTgt  aTgt  Man  Range Tht" (was 0x10130ffc) */
static const char g_orderMarkOther[4] = " ";  /* " " (was 0x10130ff8) */
static const char g_orderMarkOwn[4] = "!";  /* "!" (was 0x10130ff4) */
static const float g_unitK0Point1 = 0.100000001f;  /* (was 0x10111114) */

/* the original's frame from ebp-0x378: the log line (0x6c bytes), the table line at ebp-0x30c (0x68 bytes) and the copy
 * of the unit at ebp-0x2a4 (1.0's 0x2a0 bytes; here sizeof(Unit), 1.2's 0x29c), one block so that a long line runs on as in the original */
#define W10_1LOG (block)

#define W10_1LINE (block + 0x6c)

#define W10_1COPY (block + 0xd4)

// FUNCTION: HGSIM 0x10011c28
void __cdecl Mono_ShowOrders(void)
{
    uint8_t block[0x6c + 0x68 + sizeof(Unit)];
    uint32_t side, colour; CtrlPtr ctl; GearPtr rec;
    UnitPtr unit;
    const MissionRow *p;
    const char *aim, *mode, *order, *n1, *n2, *n3, *n4, *n5;
    int32_t i, base, d4, c8;
    uint16_t want;
    char mark, fire;

    /* (a debug branch the original can never take, for a [ebp-0x310] (1.2 0x1000afa8) it sets to 0, is left out) */
    if (g_monoEnabled != 0)
        Mono_PutText(GAMECFG->at001 != 0 ? g_orderMarkOwn : g_orderMarkOther, 0,
                     0, 0x78);
    if (g_monoEnabled != 0)
        Mono_PutText(g_orderMonoHeader, 0, 3, 0x78);
    for (i = 0; i < g_unitCount; i++) {
        mark = 0x20;
        unit = PTRTAB(i);
        side = unit->group.u32;
        p = Mission_Row((int32_t)side, g_missions.currentRow[side]);
        if (g_missions.currentRow[side] == -1 || p->timeLimit < 0)
            base = 0;
        else
            base = (int32_t)((uint32_t)p->timeLimit - (((uint32_t)g_objectiveTime) - (uint32_t)p->startTime));
        want = unit->number.u32 == g_playerSelf ? (uint16_t)unit->selection.u32 : unit->orderKey.u16;
        Mem_Move(W10_1COPY, (const void *)(uintptr_t)unit, sizeof(Unit));
        Unit_SetTargetKey((void *)(uintptr_t)unit, (short)want);
        if (!(unit->targetRange.f32 >= g_unitKZero)) {
#ifdef _MSC_VER
            __debugbreak();
#else
            __asm__ volatile("int3");
#endif
        }
        ctl = unit->control;
        if (ctl->jumpjetEnabled != 0) {
            if (ctl->at01f != 0)
                mark = 0x3c;
            else if (ctl->at020 != 0)
                mark = 0x3e;
            else if (ctl->jumpjetFireForward != 0)
                mark = 0x5e;
            else if (ctl->jumpjetFireBackward != 0)
                mark = 0x76;
            else
                mark = 0x2b;
            if ((int8_t)ctl->at01f + (int8_t)ctl->at020 + (int8_t)ctl->jumpjetFireForward + (int8_t)ctl->jumpjetFireBackward > 1)
                mark = 0x3f;
        }
        if (unit->at24a != 0)
            aim = Pairs_Find((short)((unit->at24a)->flags2 & 0xf00),
                                                        g_orderAimKinds, 3);
        else
            aim = g_orderAimNone;
        fire = (unit->control->at026 != 0 || unit->control->at028 != 0) ? 0x2a : 0x20;
        if (unit->orderState.s16 == 3)
            mode = Pairs_Find((short)unit->aiOrder.u16, g_orderManeuvers, 0x1d);
        else
            mode = g_orderModeNone;
        rec = unit->gearRec;
        n5 = Pairs_Find((short)rec->mode.u16, g_orderUnitStates, 8);
        c8 = Render_Ftol((double)unit->control->at008.f32);
        d4 = Render_Ftol((double)*(float *)BYTES(UADDR(unit, targetRange)));
        n4 = Pairs_Find((short)(unit->partnerKey.u16 & 0xf00), g_orderTargetKinds, 3);
        n3 = Pairs_Find((short)((int32_t)(int16_t)want & 0xf00), g_orderTargetKinds, 3);
        n2 = Pairs_Find((short)unit->orderState.u16, g_orderStateCodes, 0x11);
        n1 = Pairs_Find((short)(uint16_t)p->type, g_orderEventCodes, 0x13);
        order = (const char *)(UADDR(unit, name));
        Crt_SPrintf((char *)W10_1LINE, g_orderMonoLine, unit != g_selectedUnit ? 0x20 : 0x3e,
                    unit->number.u32, unit->group.u32, g_missions.currentRow[unit->group.u32], n1, base, n2, n3,
                    (int32_t)(int16_t)want & 0xff, n4, unit->partnerKey.u16 & 0xff, mode, d4, c8, n5,
                    (double)(PART_AT(rec->parts, 1))->at008.f32 * g_unitK0Point1,
                    (double)unit->control->at00c.f32, order, (int)mark, fire, aim);
        colour = 7;
        if ((unit->gearRec->mode.u32 & 4) == 0)
            colour |= 8;
        if (unit->number.s32 + 4 < 0x19 && g_monoEnabled != 0)
            Mono_PutText((const char *)W10_1LINE, 0, (short)(unit->number.u32 + 4), (short)colour);
        if (unit->partnerKey.u16 == 0 || unit->orderKey.u16 == 0) {
            g_orderLogCount += 1;
            if ((int16_t)g_orderLogCount < 10) {
                Crt_SPrintf((char *)W10_1LOG, g_orderLogBadTarget, g_simTime, unit->group.u32,
                            unit->number.u32);
                Debug_FileText((const char *)W10_1LOG);
            }
        }
        Mem_Move(UADDR(unit, targetRange), UADDR((Unit *)(void *)W10_1COPY, targetRange), UNIT_TARGET_BYTES);
    }
}
