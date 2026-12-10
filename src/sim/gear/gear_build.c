#include "gear_build.h"
#include "../data/design.h"
#include "../data/designpart.h"
#include "../data/scenenode.h"
#include "../data/gearparts.h"
#include "../data/unitparts.h"
#include "../data/units.h"
#include "../menu/input_key.h"
#include "gear_kind.h"
#include "group_renumber.h"
#include "input_reload.h"
#include "../util/access.h"
#include "../data/gearblock.h"
#include "../world/bits_of.h"
#include "../hud/render_submit.h"
#include "../misc/fns_1004.h"
#include "gearstat_sum3.h"
#include "gearstat_sum.h"
#include "net_on.h"
#include "../gfx/lzw_add.h"
#include "gearflags_bit10.h"
#include "gearword_low.h"
#include "camera_path.h"
#include "../net/net_send.h"
#include "gearstat_weighted.h"
#include "gearstat_ratio.h"
#include "gearstat_sqrt.h"
#include "geartype_value1e.h"
#include "../world/node_set.h"
#include "../world/str_compare.h"
#include "../files/crt_str.h"
#include "gear_close_2.h"
#include "../libm/hg_math.h"
#include "../../platform/damagelog.h"
#include "../data/weapons.h"
#include "../data/pof.h"
#include "../data/netgame.h"
#include "../data/pool.h"
#include "../data/world.h"
#include "../data/gear.h"
#include "../data/state9.h"
#include "../data/strings10.h"
#include "../crt/crt_str_2.h"
#include "../crt/str_compare.h"
#include "gear_count.h"
#include "geartype_value2a.h"
#include "gearword_field0.h"
#include "../input/input_reload.h"
#include "../misc/misc_mounts.h"
#include "../util/value_move_linear.h"
static const char g_textInfantry[8] = "infa";  /* "infa" (was 0x101441bc) */
static const char g_formatPofSegMissing[48] = "the POF seg: %s is missing in the gdf:%s!!!!";  /* "the POF seg: %s is missing in the gdf:%s!!!!" (was 0x10144120) */
static const char g_strPofTwru[12] = "pof_twru";  /* pof_twru (was 0x1014418c) */
static const char g_strPofTwrl[12] = "pof_twrl";  /* pof_twrl (was 0x101441a4) */
static const char g_strPofTwlu[12] = "pof_twlu";  /* pof_twlu (was 0x10144198) */
static const char g_strPofTwll[12] = "pof_twll";  /* pof_twll (was 0x101441b0) */
static const char g_strPofHwrh[12] = "pof_hwrh";  /* pof_hwrh (was 0x10144168) */
static const char g_strPofHwlh[12] = "pof_hwlh";  /* pof_hwlh (was 0x10144180) */
static const char g_strPofEwen[12] = "pof_ewen";  /* pof_ewen (was 0x10144150) */
static const char g_strPofAwra[12] = "pof_awra";  /* pof_awra (was 0x1014415c) */
static const char g_strPofAwla[12] = "pof_awla";  /* pof_awla (was 0x10144174) */
static const float g_pofTwo = 2.0f;  /* (was 0x1012b4cc) */
static const float g_pofTen = 10.0f;  /* (was 0x1012b4c8) */
static const char g_pofSegments[9][9] = {"POF_AWLA", "POF_AWRA", "POF_EWEN", "POF_HWLH", "POF_HWRH", "POF_TWLL", "POF_TWLU",
                                    "POF_TWRL", "POF_TWRU"};
static const float g_pof0Point9 = 0.899999976f;  /* (was 0x1012b4d0) */
static const float g_pof0Point148 = 0.148000002f;  /* (was 0x1012b4d8) */


// FUNCTION: HGSIM 0x1005bb7a
// FUNCTION: HGSIM12 0x1004e6a0
int __cdecl Gear_BuildFromDesign(GearPtr obj, DesignRecord *design)
{
    const DesignTail *base = &design->tail;
    int32_t parts = base->partCount, i, j;
    int32_t links = 0, mounts = 0, col = 0, col2 = 0, armour = 0, value, top = 0, sensors = 0, cockpit = 0;
    int32_t weight = 0, x18 = 0, total = 0, speed = 0, jets = 0;
    uint32_t c35 = 0, bb7 = 0, bb3 = 0, baf = 0, bab = 0, bbf = 0, bc3 = 0, bc7 = 0, flags = 0;
    /* Set by the chassis part (kind 2) only; every shipped design has exactly one with a sub-kind 0..15, so these start
       values only matter for a design without one. */
    int32_t class_ = 0, chassis = 0, chassis_row = 0, pof = 0;
    float jump = 0.0f, scale, lim;
    LinkPtr link; const DesignPart *part; PartPtr e; WSlotPtr slot;
    char name[12];

    obj->at594 = 0;
    obj->flags = 0;
    obj->stateFlags = 0;
    obj->animKind = 0;
    obj->atbcb = base->words[0];
    obj->atbcf = base->words[1];
    obj->atbd3 = base->words[2];
    obj->at60b.u32 = 0xb5;
    obj->cockpitLayout.u32 = base->layout;
    obj->atc15.u32 = 0;
    obj->at5fb.s32 = -1;       /* 1.2 (0x1004e6a0): no selected weapon slot yet (the mount 0x10038ad5 takes the first) */
    for (i = 0; i < 10; i++)
        obj->mountNodes[i] = 0;
    slot = obj->slots;
    link = obj->links;
    part = design->parts;
    for (i = 0; i < parts; i++, part++) {
        int32_t kind = part->kind, sub = part->sub, size = part->size;
        uint32_t c = (uint32_t)part->value;

        if (kind != 4 && kind != 6)
            total += size;
        value = 0;
        switch (kind) {
        case 1:
            value = GearType_Value2aB(sub);
            cockpit += GearStat_FlagSum36(sub, c);
            sensors += GearStat_FlagSum32(sub, c);
            weight += GearStat_FlagSum1e(sub, c);
            bb7 = (uint32_t)GearFlags_Bit11(c);
            c35 = (uint32_t)GearFlags_Bit4(c);
            bb3 = (uint32_t)GearFlags_Bit7(c);
            baf = (uint32_t)GearFlags_Bit1(c);
            bab = (uint32_t)GearFlags_Bit0(c);
            bc3 = (uint32_t)GearFlags_Bit6(c);
            bc7 = (uint32_t)GearFlags_Bit5(c);
            break;
        case 2:
            chassis = size;
            chassis_row = (int32_t)g_gearTypes[sub].at02a;
            armour += GearStat_Sum3_2e(sub, c);
            sensors += GearStat_SumOptions24(sub, (int)c, chassis);
            speed += GearStat_Sum3_3a(sub, c);
            top += GearStat_Sum3_3e(sub, c);
            weight += GearStat_Sum1e(sub, (int)c);
            x18 += GearStat_Sum3_22(sub, c);
            col = part->at064;
            col2 = part->at068;
            value = GearStat_SumOptions18(sub, (int)c);
            jets = GearWord_Bit12((int)c);
            if (GearWord_Field1Plus9((int)c) == 9)
                bbf = 1;
            switch (sub) {
            case 0:
            case 1:
            case 8:
            case 9:
                class_ = 1;
                jump = 0.25f;
                break;
            case 2:
            case 10:
                class_ = 2;
                jump = 0.283f;
                break;
            case 3:
            case 4:
            case 11:
            case 12:
                class_ = 3;
                jump = 0.316f;
                break;
            case 5:
            case 6:
            case 13:
            case 14:
                class_ = 4;
                jump = 0.35f;
                break;
            case 7:
            case 15:
                class_ = 5;
                jump = 0.0f;
                break;
            }
            break;
        case 3:
            value = GearStat_Weighted(sub, c);
            armour += GearStat_SumFirst_2e(sub, c);
            weight += GearStat_SumFirst_1e(sub, c);
            x18 += GearStat_SumFirst_22(sub, c);
            flags |= (uint32_t)GearStat_FlagOneA();
            break;
        case 4:
            value = GearStat_Weighted(sub, c);
            break;
        case 5:
            value = GearStat_Product(sub, (int)c);
            speed += GearStat_SumSecond_3a(sub, c);
            top += GearStat_SumSecond_3e(sub, c);
            weight += GearStat_SumSecond_1e(sub, c);
            x18 += GearStat_SumSecond_22(sub, c);
            flags |= (uint32_t)GearStat_FlagOneB();
            break;
        case 6:
            value = GearStat_Product(sub, (int)c);
            break;
        case 7: {
            int r = GearWord_High((int)c);

            if (r == 0x2d)
                obj->at5cb[0] = 0;
            else if (r == 0x2e)
                obj->at5cb[0] = 1;
            value = GearWord_LowScaled(c);
            speed += GearStat_SqrtPlusOption(c);
            armour += GearWord_LowBand(c);
            sensors += GearStat_LowAdjusted(c);
            top += GearStat_Sum1_3e(sub, (int)c);
            weight += GearStat_Sum1_1e(sub, (int)c);
            x18 += GearStat_Sum1_22(sub, (int)c);
            break;
        }
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16: {
            static const int32_t index[9] = {2, 1, 4, 0, 3, 8, 6, 7, 5};

            value = GearType_Value2a(sub);
            pof = index[kind - 8];
            break;
        }
        }
        if (kind > 0 && kind < 0x11) {
            e = PART_AT(obj->parts, kind - 1);
            e->at036.u16 = 0;
            e->at038.u32 = 0;
            e->at000.f32 = (float)size;
            e->at004.f32 = (float)size;
            if ((obj->atbd3 & 2) != 0) {
                e->at000.f32 = (float)((double)e->at000.f32 + (double)g_pofTen);
                e->at004.f32 = (float)((double)e->at004.f32 + (double)g_pofTen);
            } else if ((obj->atbd3 & 1) != 0) {
                e->at000.f32 = (float)((double)e->at000.f32 + (double)g_pof5);
                e->at004.f32 = (float)((double)e->at004.f32 + (double)g_pof5);
            }
            e->at008.f32 = (float)value;
            e->at034 = part->count.u16;
            for (j = 0; j < 0x14; j++)
                e->at00c[j] = (uint16_t)part->words[j];
        }
        if (kind > 7 && kind < 0x11) {
            const char *seg = g_pofSegments[pof];
            NodePtr found;
            uint32_t wk;
            int32_t mode;

            weight += GearType_Value1e(sub);
            x18 += (int32_t)g_gearTypes[sub].at026;
            Str_Copy(name, seg);
            found = Tree_FindByNameUpper((obj->unit)->node, name);
            obj->mountNodes[mounts] = found;
            if (obj->mountNodes[mounts] != 0)
                Node_SetFlagsTree(obj->mountNodes[mounts], 0x70);
            else
                Debug_DamageLogPrint(g_formatPofSegMissing, seg, base->name);
            if (kind == 10)
                obj->at5fb.s32 = mounts;
            slot->at11c = (uint32_t)mounts;
            wk = g_gearTypes[sub].at042;
            mode = (int32_t)g_gearOptionTable.rows[GearWord_LowB(c)].at034;
            if (mode == 1) {
                slot->at024 = 1;
                slot->at028 = 5;
            } else if (mode == 2) {
                slot->at024 = 1;
                slot->at028 = 10;
            } else if (mode == 3) {
                slot->at024 = 0xffffffffu;
                slot->at028 = 10;
            } else {
                slot->at024 = 0;
                slot->at028 = 0;
            }
            slot->inUse.u32 = 1;
            slot->weaponKind.u32 = wk;
            obj->animKind = (uint32_t)Gear_KindGroup((int)slot->weaponKind.u32, (int32_t)obj->animKind);
            slot->state.u32 = 1;
            slot->at118.u32 = g_pofSlotNext;
            g_pofSlotNext += 1;
            slot->at114 = 0;
            slot->at010.u32 = 0;
            slot->at014 = 0;
            slot->at030.s32 = Gear_PartGroup((unsigned)kind);
            if (g_netActive == 0 || ((int32_t)g_spawnPlayer) == -1)
                slot->group.s32 = Word_High((int)c);
            slot->at034 = wk;
            slot->at110 = link;
            slot->at108 = 0;
            slot->at020.u32 = 0;
            link->at000 = slot->weaponKind.u16;
            link->at002.u16 = (uint16_t)g_gearTypes[sub].at03e;
            link->at006 = (uint16_t)mounts;
            link->at008 = link->at000;
            link->at00c = Weapon_Get((int32_t)(link->at000))->value40.u;
            link->at014 = Weapon_Get((int32_t)(link->at000))->value44.u;
            link->at010 = Weapon_Get((int32_t)(link->at000))->value48.u;
            link->at020.s32 = mode;
            slot->at020.u32 += (uint32_t)(int32_t)link->at002.s16;
            slot->at03c[0].s32 = links;
            slot->at038.u32 += 1;
            link = LINK_AT(link, 1);
            links++;
            if ((uintptr_t)Weapon_Get((int32_t)(wk))->ammo != 0)
                slot->state.u32 = 1;
            else
                slot->state.u32 = 0xffffffffu;
            Sim_NoteWeaponMount(obj, slot, kind);    /* the part this weapon sits on */
            slot = WSLOT_AT(slot, 1);
            mounts++;
        }
    }
    obj->slotCount.s32 = mounts;
    weight = (int32_t)((uint32_t)weight + (uint32_t)total * (uint32_t)(int32_t)g_gearOptionTable.rows[col2].at00c + (uint32_t)(int32_t)g_gearOptionTable.rows[col].at00c);
    GearStat_StepRatio(&top, chassis, chassis_row, weight, x18);
    scale = GearStat_RatioFactor(weight, x18);
    speed += GearStat_RatioStep(weight, x18);
    e = obj->parts;
    for (i = 0; i < 0x11; i++, e = PART_AT(e, 1)) {
        uint32_t v;

        if ((e->at036.u16 & 0x800) != 0)
            continue;
        e->at036.u16 &= 0xff00;
        e->at008.f32 = (float)((double)e->at008.f32 * (double)scale);
        v = (uint32_t)Render_Ftol(((double)e->at008.f32 * (double)g_pofHalf +
                                   (double)e->at000.f32 * (double)g_pofHalf) /
                                  (double)g_pof5);
        if (v > 0xffff)
            v = 0xffff;
        e->at038.u32 = v;
    }
    lim = 7.62939453125e-04f;
    if (g_temperature <= -0x64)
        lim = (float)((double)lim * (double)g_pof5);
    else if (g_temperature < -0x1e)
        lim = (float)((double)lim * (double)g_pofTwo);
    else if (g_temperature > 0x32)
        lim = (float)((double)lim * (double)g_pof0Point9);
    obj->at4ec = lim;
    obj->at538 = 0;
    obj->at5e3 = Render_Ftol((double)obj->at4d4.f32);
    obj->at5e7[2] = obj->slotCount.u32;
    obj->at5cb[1] = 0;
    obj->at5cb[2] = 0;
    obj->at5cb[3] = 0;
    obj->at5cb[4] = 0;
    obj->at5cb[5] = 0;
    obj->at5e7[0] = 0;
    obj->at5e7[1] = 0;
    obj->at5e7[3] = 0;
    (obj->unit)->at1ac = 0;
    if (speed < 1)
        speed = 1;
    else if (speed > top)
        speed = top;
    obj->at60b.u32 = (obj->atbd3 & 0x20) != 0 ? 0x5a : 0xb5;
    obj->at4d4.f32 = (float)((double)speed * (double)g_pof47Point1744);
    obj->atbd7.s32 = armour;
    obj->atbdb.s32 = class_;
    obj->atbdf.s32 = sensors;
    obj->atbe3.s32 = cockpit;
    obj->atbe7 = 1;
    obj->atc35 = c35;
    obj->atbb3 = bb3;
    obj->atbaf = baf;
    obj->atbab = bab;
    obj->atbb7[2] = bbf;
    obj->atbb7[0] = bb7;
    obj->atbb7[1] = flags;
    obj->atbb7[3] = bc3;
    obj->atbb7[4] = bc7;
    obj->atc39.u32 = 0;
    obj->noShotCount = 0;
    obj->damageFlash = 0;
    if (jets == 0) {
        obj->at510.s32 = -2;
        obj->at514.u32 = 0;
        obj->at540.u32 = 0;
        obj->at518 = 0;
    } else {
        obj->at510.u32 = 0x2d4;
        obj->at514.u32 = 10;
        obj->at540.f32 = (float)((double)g_pof0Point148 * (double)jump);
        obj->at518 = 0;
    }
    Gear_CountParts(obj);
    return 1;
}

/* The system slot of an old-format part kind (0x1005cd4a): -1 none, 0..15 the entry +0x88, 7..15 a weapon mount whose
 * POF segment name is copied (the names are 8 characters). */
static int32_t W14P_OldSlot(int32_t kind, char *name)
{
    static const struct {
        int32_t kind, slot;
        const char *seg;
    } mounts[9] = {{0x21, 0xd, g_strPofTwlu}, {0x22, 0xf, g_strPofTwll}, {0x23, 0xc, g_strPofTwru},
                   {0x24, 0xe, g_strPofTwrl}, {0x26, 10, g_strPofAwla},  {0x27, 8, g_strPofAwra},
                   {0x29, 0xb, g_strPofHwlh}, {0x2a, 9, g_strPofHwrh},   {0x2c, 7, g_strPofEwen}};
    unsigned i;

    if (kind == 1 || kind == 2)
        return 1;
    if (kind == 3)
        return 0;
    if (kind >= 5 && kind <= 0xc)
        return 3;
    if (kind >= 0xd && kind <= 0x14)
        return 2;
    if (kind >= 0x16 && kind <= 0x1a)
        return 5;
    if (kind >= 0x1b && kind <= 0x1f)
        return 4;
    if (kind == 0x20)
        return 6;
    for (i = 0; i < 9; i++) {
        if (mounts[i].kind == kind) {
            Str_Copy(name, mounts[i].seg);
            return mounts[i].slot;
        }
    }
    return -1;
}

/* Kind 1 (the chassis of the old format): its sub-kind's weight, weight sum, armour and jump factor. */
static void W14P_OldChassis(int32_t sub, int32_t *weight, int32_t *wsum, int32_t *armour, float *jump)
{
    static const int32_t add64[6] = {3, 12, 9, 10, 8, 8}, add18[6] = {0, -10, -15, -14, -25, -30};
    static const int32_t addb0[6] = {0, 1, 2, 3, 5, 10};
    static const uint32_t f[6] = {0, 0x3e800000u, 0x3e90e560u, 0x3ea1cac1u, 0x3eb33333u, 0};
    union {
        uint32_t u;
        float f;
    } v;

    if (sub < 0 || sub > 5) {
        *weight += 3;
        *jump = 0.0f;
        return;
    }
    *weight += add64[sub];
    *wsum += add18[sub];
    *armour += addb0[sub];
    v.u = f[sub];
    *jump = v.f;
}

/* Kind 3 (cockpit): the cockpit total by sub-kind and the part's words; word 7 sets the flag +0xc35, word 0xe trades
 * 2 cockpit for 5 sensors. */
static void W14P_OldCockpit(const DesignPart *part, int32_t *cockpit, int32_t *sensors, uint32_t *c35)
{
    int32_t j;

    switch (part->sub) {
    case 3:
        *cockpit += 6;
        break;
    case 4:
        *cockpit += 7;
        break;
    case 5:
        *cockpit += 2;
        break;
    case 6:
    case 7:
    case 8:
    case 9:
        *cockpit += 3;
        break;
    }
    for (j = 0; j < 0x14; j++) {
        switch (part->words[j]) {
        case 1:
            *cockpit += 2;
            break;
        case 2:
            *cockpit += 1;
            break;
        case 5:
        case 0xd:
            *cockpit += 4;
            break;
        case 6:
            *cockpit += 3;
            break;
        case 7:
            *c35 = 1;
            break;
        case 0xe:
            *cockpit -= 2;
            *sensors += 5;
            break;
        }
    }
}

/* Kinds 0xd..0x14 (armour): armour by sub-kind and words, and the extra value of the system entry. */
static void W14P_OldArmour(const DesignPart *part, int32_t *armour, int32_t *extra)
{
    int32_t j, sub = part->sub;

    if (sub == 0) {
        *armour += 1;
    } else if (sub == 1) {
        *armour += 2;
        *extra = 0x32;
    } else {
        *armour += 3;
    }
    for (j = 0; j < 0x14; j++) {
        switch (part->words[j]) {
        case 2:
        case 7:
        case 0xc:
        case 0x11:
        case 4:
        case 9:
        case 0xe:
        case 0x13:
        case 0x15:
        case 0x17:
            *armour += 1;
            break;
        case 5:
        case 10:
        case 0xf:
        case 0x14:
        case 0x16:
        case 0x18:
            *armour += 2;
            break;
        case 0x19:
            *extra += 0x32;
            break;
        case 0x1a:
            *extra += 100;
            break;
        case 0x1b:
            *extra += 0x96;
            break;
        }
    }
}

/* Kinds 0x1b..0x1f (engine): weight sum and weight by sub-kind and words, and the extra value. */
static void W14P_OldEngine(const DesignPart *part, int32_t *wsum, int32_t *weight, int32_t *extra)
{
    int32_t j, sub = part->sub;

    if (sub == 0) {
        *wsum += 1;
        *weight += 2;
    } else if (sub == 1) {
        *wsum += 2;
        *weight += 3;
        *extra = 0x32;
    } else if (sub == 2) {
        *wsum += 3;
        *weight += 6;
        *extra = 0x32;
    }
    for (j = 0; j < 0x14; j++) {
        switch (part->words[j]) {
        case 1:
        case 6:
        case 0xb:
        case 0x10:
            *extra -= 0x19;
            break;
        case 2:
        case 7:
        case 0xc:
        case 0x11:
            *wsum += 1;
            *weight += 1;
            break;
        case 4:
        case 9:
        case 0xe:
        case 0x13:
            *wsum += 1;
            *weight += 2;
            break;
        case 5:
        case 10:
        case 0xf:
        case 0x14:
            *wsum += 2;
            *weight += 1;
            break;
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x18:
            *extra += 0x32;
            break;
        case 0x19:
            *extra += 100;
            break;
        case 0x1a:
            *extra += 200;
            *wsum -= 1;
            *weight -= 1;
            break;
        case 0x1b:
            *extra += 300;
            *wsum -= 1;
            *weight -= 1;
            break;
        }
    }
}

typedef double(__cdecl *W14pSqrtFn)(double);

// FUNCTION: HGSIM 0x1005cd4a
int __cdecl Gear_BuildDesign(GearPtr obj, DesignRecord *design)
{
    /* the design header +0x8c..+0xc7 (kind, name +4, part count +0x24, flags +0x2c..+0x38), copied as the original
     * does; the name is a NUL-terminated design name */
    DesignTail hdr;
    int32_t parts, i, j, links = 0, mounts = 0, weight = 0, wsum = 0, armour = 0, cls = 0, sensors = 0, cockpit = 0;
    int32_t jets = 0, slot_code, extra;
    uint32_t c35 = 0;
    float jump = 0.0f, lim;
    LinkPtr link; const DesignPart *part; PartPtr e; WSlotPtr slot;
    char name[12];

    if (design->tail.format == 2)
        return Gear_BuildFromDesign(obj, design);
    obj->at594 = 0;
    obj->flags = 0;
    obj->stateFlags = 0;
    obj->animKind = 0;
    hdr = design->tail;
    parts = hdr.partCount;
    part = design->parts;
    for (i = 0; i < 10; i++)
        obj->mountNodes[i] = 0;
    slot = obj->slots;
    link = obj->links;
    for (i = 0; i < parts; i++, part++) {
        int32_t kind = part->kind;

        extra = 0;
        c35 = 0;
        if (kind == 1) {
            sensors = part->at064;
            cls = part->sub;
            W14P_OldChassis(cls, &weight, &wsum, &armour, &jump);
            jets = 0;
            for (j = 0; j < 0x14; j++)
                if (part->words[j] == 1)
                    jets = 1;
        } else if (kind == 3) {
            W14P_OldCockpit(part, &cockpit, &sensors, &c35);
        } else if (kind >= 0xd && kind <= 0x14) {
            W14P_OldArmour(part, &armour, &extra);
        } else if (kind >= 0x1b && kind <= 0x1f) {
            W14P_OldEngine(part, &wsum, &weight, &extra);
        } else if (kind == 0x20) {
            obj->at5cb[0] = (uint32_t)part->sub;
            wsum += Render_Ftol(hg_sqrt(
                (double)(part->at064 == 0 ? part->value : part->at064)));
        }
        slot_code = W14P_OldSlot(kind, name);
        if (slot_code > -1 && slot_code < 0x10) {
            e = PART_AT(obj->parts, slot_code);
            e->at036.u16 = 0;
            e->at038.u32 = 0;
            e->at000.f32 = (float)part->size;
            e->at004.f32 = (float)part->size;
            if ((obj->atbd3 & 2) != 0) {
                e->at000.f32 = (float)((double)e->at000.f32 + (double)g_pofTen);
                e->at004.f32 = (float)((double)e->at004.f32 + (double)g_pofTen);
            } else if ((obj->atbd3 & 1) != 0) {
                e->at000.f32 = (float)((double)e->at000.f32 + (double)g_pof5);
                e->at004.f32 = (float)((double)e->at004.f32 + (double)g_pof5);
            }
            e->at008.f32 = (float)((double)part->value + (double)extra);
            e->at034 = part->count.u16;
            for (j = 0; j < 0x14; j++)
                e->at00c[j] = (uint16_t)part->words[j];
        }
        if (slot_code > 6) {
            uint32_t wk, s;
            int32_t k, mode;

            /* offset reads: k reaches 10 when all ten mounts are taken, and the original then writes +0x4c0 */

            for (k = 0; k < 10 && obj->mountNodes[k] != 0; k++)
                ;
            obj->mountNodes[k] =
                Tree_FindByNameUpper((obj->unit)->node, name);
            if (obj->mountNodes[k] != 0)
                Node_SetFlagsTree(obj->mountNodes[k], 0x70);
            if (slot_code == 9)
                obj->at5fb.s32 = k;
            slot->at11c = (uint32_t)k;
            wk = (uint32_t)part->sub;
            mode = part->at064;
            if (mode == 1) {
                slot->at024 = 1;
                slot->at028 = 5;
            } else if (mode == 2) {
                slot->at024 = 1;
                slot->at028 = 10;
            } else if (mode == 3) {
                slot->at024 = 0xffffffffu;
                slot->at028 = 10;
            } else {
                slot->at024 = 0;
                slot->at028 = 0;
            }
            slot->inUse.u32 = 1;
            slot->weaponKind.u32 = wk;
            if (Crt_StrStr(hdr.name, g_textInfantry) != 0) {
                if (slot->weaponKind.u32 == 0)
                    obj->animKind = 0x100;
                if (slot->weaponKind.u32 == 0x29)
                    obj->animKind = 0x200;
            } else {
                obj->animKind = (uint32_t)Gear_KindGroup((int)slot->weaponKind.u32, (int32_t)obj->animKind);
            }
            slot->state.u32 = 1;
            slot->at118.u32 = g_pofSlotNext;
            g_pofSlotNext += 1;
            slot->at114 = 0;
            slot->at010.u32 = 0;
            slot->at014 = 0;
            slot->at030.s32 = slot_code;
            if (g_netActive == 0 || ((int32_t)g_spawnPlayer) == -1) {
                slot->group.u32 = 0;
                for (j = 0; j < part->count.s32; j++) {
                    if ((uint32_t)part->words[j] != 0) {
                        slot->group.s32 = j;
                        break;
                    }
                }
            }
            slot->at034 = (uint32_t)part->kind;
            slot->at108 = 0;
            slot->at110 = link;
            s = hdr.name[0] == 's' || hdr.name[0] == 'S';
            slot->at020.u32 = Weapon_Get((int32_t)(wk))->ammo[s].i == -1 ? 0xffffffffu : 0;
            for (j = 0; j < part->at068; j++) {
                link->at000 = slot->weaponKind.u16;
                link->at002.u16 = (uint16_t)(Weapon_Get((int32_t)(link->at000))->ammo[s].u *
                                          Weapon_Get((int32_t)(link->at000))->ammoScale.u);
                link->at006 = (uint16_t)mounts;
                link->at008 = link->at000;
                link->at00c = Weapon_Get((int32_t)(link->at000))->value40.u;
                link->at014 = Weapon_Get((int32_t)(link->at000))->value44.u;
                link->at010 = Weapon_Get((int32_t)(link->at000))->value48.u;
                link->at020.u32 = (uint32_t)part->at064;
                slot->at020.u32 += (uint32_t)(int32_t)link->at002.s16;
                slot->at03c[j].s32 = links;
                slot->at038.u32 += 1;
                link = LINK_AT(link, 1);
                links++;
            }
            if ((uintptr_t)Weapon_Get((int32_t)(wk))->ammo != 0)
                slot->state.u32 = 1;
            else
                slot->state.u32 = 0xffffffffu;
            Sim_ForgetWeaponMount(slot);             /* these codes already match */
            slot = WSLOT_AT(slot, 1);
            mounts++;
        }
    }
    obj->slotCount.s32 = mounts;
    e = obj->parts;
    for (i = 0; i < 0x11; i++, e = PART_AT(e, 1)) {
        uint32_t v;

        if ((e->at036.u16 & 0x800) != 0)
            continue;
        e->at036.u16 &= 0xff00;
        v = (uint32_t)Render_Ftol(((double)e->at008.f32 * (double)g_pofHalf +
                                   (double)e->at000.f32 * (double)g_pofHalf) /
                                  (double)g_pof5);
        if (v > 0xffff)
            v = 0xffff;
        e->at038.u32 = v;
    }
    lim = 7.62939453125e-04f;
    if (g_temperature <= -0x64)
        lim = (float)((double)lim * (double)g_pof5);
    else if (g_temperature < -0x1e)
        lim = (float)((double)lim * (double)g_pofTwo);
    else if (g_temperature > 0x32)
        lim = (float)((double)lim * (double)g_pof0Point9);
    obj->at4ec = lim;
    obj->at538 = 0;
    obj->at5e3 = Render_Ftol((double)obj->at4d4.f32);
    obj->at5e7[2] = obj->slotCount.u32;
    obj->at5cb[1] = 0;
    obj->at5cb[2] = 0;
    obj->at5cb[3] = 0;
    obj->at5cb[4] = 0;
    obj->at5cb[5] = 0;
    obj->at5e7[0] = 0;
    obj->at5e7[1] = 0;
    obj->at5e7[3] = 0;
    (obj->unit)->at1ac = 0;
    obj->atbd7.s32 = armour;
    obj->atbdb.s32 = cls;
    obj->atbdf.s32 = sensors;
    obj->atbe3.s32 = cockpit;
    obj->atbe7 = 1;
    obj->atbcb = hdr.words[0];
    obj->atbcf = hdr.words[1];
    obj->atbd3 = hdr.words[2];
    obj->at60b.u32 = 0xb5;
    obj->cockpitLayout.u32 = hdr.layout;
    obj->atc15.u32 = 0;
    obj->atc35 = c35;
    obj->atc39.u32 = 0;
    obj->noShotCount = 0;
    if (jets == 0) {
        obj->at510.s32 = -2;
        obj->at514.u32 = 0;
        obj->at540.u32 = 0;
        obj->at518 = 0;
    } else {
        obj->at510.u32 = 0x2d4;
        obj->at514.u32 = 10;
        obj->at540.f32 = (float)((double)g_pof0Point148 * (double)jump);
        obj->at518 = 0;
    }
    Gear_CountParts(obj);
    Gear_ClampScaled(obj, weight, wsum);
    return 1;
}
