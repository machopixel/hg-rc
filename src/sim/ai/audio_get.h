/*
 * Functions of HGSIM.DLL at 0x10016632, 0x10017b3e and 0x1001edd0 (integer game code).
 */
#ifndef HG_SIM_UNSORTED_1001_W9D_H
#define HG_SIM_UNSORTED_1001_W9D_H


#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* ---- ai/group_apply.c ---- */
/*
 * Applies the selection of group `index`: the records Group_Members(index, list, 1) lists (and the fifth one when
 * the group's dword +8 is set) that have dword +0x14 = 2, or 3 with +0xc = [0x1017b8c8], get
 * Unit_SetActionSet(rec, 2, first set bit of the kind word + 1, idx), Unit_QueueAction(rec, mode, idx | 0x200) (or (0, 0)
 * when rec +4 is idx and the mode is 5), bits 0..1 of +0x1ae replaced by 0x40 | Side_Other(the objective's order flags), and
 * Nav_Release(rec). idx = (short)Group_Leader(index), or Group_PickLeader(index) when that is -1 (nothing happens
 * when both are). The objective is side index's current row (g_missions), its kind the low word of its type
 * (0x200 when the selection is -1; its order flags are read even then): 0x400 gives mode 10, 0x800 or
 * 0x10 mode 11, anything else mode 5. A record is left alone when [0x1015d120 + index * 4] is set and (with
 * [0x1015ec58]) PTRTAB(idx) +0x14 is 0 or 1, or (without) idx is [0x1017b8c8]. Finally [0x1015d120 + index * 4]
 * = 1 under the same condition on Group_Leader(index) unless the kind is 0x10.
 */
void __cdecl Group_ApplySelection(int index);

/* ---- ai/unit_set_4.c ---- */
/* obj +0x23e = value and dword +0x58c of the block obj +0x28 = 1. */
void __cdecl Unit_SetSpeed(UnitPtr obj, uint32_t value);

#endif
