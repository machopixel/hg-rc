#include "../debug/unit_handle.h"
#include "../data/units.h"
#include "unit_anim.h"
#include "unit_pick.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../weapon/shot_add.h"
#include "../misc/fns_1004.h"
#include "../net/net_send.h"
#include "../data/netgame.h"
#include "../data/game9.h"
#include "group_leader_3.h"
#include "unit_find.h"
#include "unit_handle.h"
#include "../sound/radio_call.h"

// FUNCTION: HGSIM 0x10016117
int __cdecl Unit_HandleSelection(int value, int16_t kind)
{
    int16_t after = -1;
    UnitPtr cur = PTRTAB(g_playerSelf);
    int idx = Unit_FindBySlot(value);
    int16_t sel;
    int16_t word;
    int32_t flags;
    UnitPtr found;

    if (idx == -1)
        return 0;
    sel = 0x1000;
    switch (kind) {
    case 2:
        if (cur->selection.u32 != 0)
            sel = (int16_t)cur->selection.u16;
        if (sel == -1) {
            Radio_Call(0xc, value);
            sel = 0x1000;
        } else if ((sel & 0x200) != 0 && ((sel & 0xff) == idx || Unit_SideOf(sel & 0xff) == 0)) {
            Radio_Call(0xc, value);
            sel = 0x1000;
        } else if ((sel & 0x100) != 0) {
            sel = -1;
            Radio_Call(0xc, value);
        } else {
            after = 1;
        }
        break;
    case 3:
        if (cur->selection.u32 != 0)
            sel = (int16_t)cur->selection.u16;
        if (sel <= 0 || ((sel & 0x200) != 0 && (sel & 0xff) == idx)) {
            sel = 0x1000;
            Radio_Call(0xc, value);
        } else {
            sel = 0;
        }
        break;
    case 5:
        sel = 0x2201;
        after = 2;
        break;
    case 7:
        if (cur->selection.u32 != 0)
            sel = (int16_t)cur->selection.u16;
        if (sel <= 0 || ((sel & 0x200) != 0 && (sel & 0xff) == idx)) {
            sel = 0x1000;
            Radio_Call(0xc, value);
        } else {
            after = 3;
        }
        break;
    case 8:
        sel = 0x2100;
        break;
    case 11:
        sel = 0;
        break;
    case 13:
        word = (int16_t)cur->selection.u16;
        if (word > 0 && (word & 0x200) != 0 && (word & 0xff) != (int32_t)g_playerSelf) {
            sel = word;
            Radio_Call(8, value);
        } else {
            sel = 0x1000;
            Radio_Call(0xc, value);
        }
        break;
    case 14:
        flags = cur->navSelection.s32;
        if (flags > 0 && (flags & 0x100) != 0) {
            sel = (int16_t)flags;
            Radio_Call(0xa, value);
        } else {
            sel = 0x1000;
            Radio_Call(0xc, value);
        }
        break;
    case 15:
        word = Ai_PickNearEntry(cur, PTRTAB(idx));
        if (word == 0x1000) {
            sel = 0x1000;
            Radio_Call(0xb, value);
        } else {
            sel = word;
            Radio_Call(9, value);
        }
        break;
    default:
        break;
    }
    if ((sel & 0x1000) != 0)
        return 0;
    found = PTRTAB(idx & 0xff);
    /*
     * The original pushes `kind` and `sel` as 16-bit values in registers whose upper halves hold leftovers; the
     * callees read only the low 16 bits (Net_SendOrder casts to uint16_t / uint8_t, Group_StartAction takes int16_t),
     * so clean values are passed here.
     */
    if (found->driver.u32 == 3 && found->owner.u32 != g_playerSelf) {
        Net_SendOrder(cur, idx | 0x200, (int)(uint16_t)kind, (int)(uint16_t)sel);
        return 1;
    }
    if (idx == (int32_t)g_playerSelf) {
        Group_StartAction(cur, 0x4200, kind, sel);
        if (g_netActive != 0)
            Net_SendOrder(cur, 0x4200, (int)(uint16_t)kind, (int)(uint16_t)sel);
    } else {
        Group_StartAction(cur, (int16_t)(idx | 0x200), kind, sel);
    }
    if (after != -1)
        Radio_Call(after, value);
    return 1;
}
