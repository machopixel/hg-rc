#ifndef HG_SIM_AI_UNIT_HANDLE_H
#define HG_SIM_AI_UNIT_HANDLE_H
#include <stdint.h>
#include "../debug/unit_handle.h"

/* ---- ai/unit_handle.c ---- */
/*
 * Handles selection `kind` (2..15) for the record whose dword +0x10 is `value` (Unit_FindBySlot; 0 when there is
 * none) on behalf of the current record cur = PTRTAB([0x1017b8c8]): chooses a selector word from cur +0xf0 (kinds
 * 2, 3, 7, 13), cur +0x118 (kind 14), Ai_PickNearEntry (kind 15) or a constant (5: 0x2201, 8: 0x2100, 11: 0), with
 * Radio_Call messages (code 0xc when nothing is selected, 8 / 9 / 0xa / 0xb otherwise). A selector with bit
 * 0x1000 ends with 0. Otherwise the selection goes out with Net_SendOrder(cur, idx | 0x200, kind, selector) when
 * the found record (+0x14 = 3) belongs to another player (+0xc), else with Group_StartAction (key 0x4200 for the
 * current player, also Net_SendOrder(cur, 0x4200, ...) in network games [0x1015ec58]); kinds 2, 5 and 7 may end
 * with Radio_Call(1 / 2 / 3, value). Returns 1.
 */
int __cdecl Unit_HandleSelection(int value, int16_t kind);

#endif
