/*
 * The order dispatcher of a group entry (0x10017263), integer game code.
 */
#ifndef HG_SIM_UNSORTED_1001_W9H_H
#define HG_SIM_UNSORTED_1001_W9H_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* ---- ai/group_tick.c ---- */
/*
 * For group `index` (idx = Group_Leader(index), its record PTRTAB(idx)): hands a pending word +0x1a0 of the record to
 * Group_Order(index, rec + 0x1a0) and clears it. Then, unless idx is the player [0x1017b8c8] or the record's dword
 * +0x14 is 0 or 1, takes the side's current objective (g_missions; selection -1: nothing) with flags = its type
 * (0 or any of 0xe10: nothing) and the records Group_Members(index, list, 0) lists.
 * Walks the objective's ids until Group_KeyAllowed(index, word, flags) is 0 and fewer than
 * `need` (its needCount, or the list count) listed records with word +0x1aa equal to it have the kind (word +0x1a6) the
 * flags ask for (1,2: 2 or 3; 4: 7; 8: 2; 0x20/0x100/0x200/0x400: 8; 0x1000: any; 0x2000: 4; 0x4000: 2 or 3). With such a
 * word: the target is the first listed record of kind 0 (or kind 5 with Weapon_AnyReady(+0x28) == 0) other than the
 * group's own record, else the own record under the same test (else nothing). Unit_SetActionSet(target, 2, lowest set bit
 * of flags + 1, idx) for the first of the low 16 flag bits set; mode 7 for flags 4, 2 for 1/2/8/0x4000, 8 for
 * 0x20/0x100/0x200/0x400, 4 for 0x2000, 0 for 0x1000 (after Blast_Radius(target)); then Unit_QueueAction(target, mode,
 * word) and target +0x1ae |= 0x40 | Side_Other(entry dword +0x7d).
 */
void __cdecl Group_Tick(int index);

#endif
