/*
 * Functions of HGSIM.DLL at 0x10012af0 and 0x10016de7 (integer game code). The per-star mission table is
 * g_missions.sides[star] (data/missions.h).
 */
#ifndef HG_SIM_UNSORTED_1001_W9G_H
#define HG_SIM_UNSORTED_1001_W9G_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* ---- ai/group_give.c ---- */
/*
 * Gives key `key` (16 bits; bits 0xf000 set: nothing, 0) to a member of group `kind`: with the group's current
 * objective (g_missions.currentRow[kind]) of type 4 every eligible member (and the fifth when the group's dword +8 is set) gets
 * Unit_StartAction(member, 2, key, 1) and the result is 1 when any did; otherwise the eligible member other than
 * Group_Leader(kind) whose word +0x1ac is nearest to that of PTRTAB(key & 0xff) (when key's bits 0xf00 are
 * 0x200, else 0) gets it, or the Group_Leader(kind) one when none, with bit 0x20 set and 0x40 cleared in its
 * dword +0x1ae; 1 when one was found. Eligible: word +0x1a6 not 2 or 3, Weapon_AnyReady(dword +0x28) == 0, dword
 * +0x1b2 set (and, for the nearest search, no bits 0..1 in +0x1ae). Nothing (0) when Group_Leader(kind) is -1
 * or Group_Members(kind, list, 1) lists nobody.
 */
int __cdecl Group_GiveOrder(int kind, uint32_t key);

#endif
