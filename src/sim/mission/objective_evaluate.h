/*
 * The side table (g_missions, data/missions.h) and its users: the loader 0x10078f60, the per-row evaluation
 * 0x1007b5db with its helpers 0x1007adfc / 0x1007b1d0, the per-frame walk 0x1007c42f and the lookup 0x1007cbcb; also
 * the panel refresh 0x10078a7f.
 */
#ifndef HG_SIM_UNSORTED_1007_W9F_H
#define HG_SIM_UNSORTED_1007_W9F_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/* ---- mission/mission_load.c ---- */
/*
 * Fills g_missions.sides[p +8] from the record p: (p +4 - 0x26) / 0x97 members of 0x97 bytes from p +0x26
 * (error 0x4a reported when dword p +0x26 is not 0x10): names p +0x12 / +0x1d to the win / lose sounds, force
 * from g_groups[].force[side * 0x6c], time limit from p +0xc, start / end times -1. Each row gets its member's bytes and
 * dwords (see the code), its two sounds and text, 'V' / 'M' flags, 8 conditions (kind C=1 S=2 F=3 else 0, row,
 * side) from the letters at +0xa, state 0, no ids and id 0 = 0x800. Finally the side's current row 0, the row
 * count, and the side count raised to side + 1.
 */
void __cdecl Mission_LoadSide(const uint8_t *p);
/*
 * The word +0x129 of the first row of side with dword +2 = 0x20 (of the side block when none); the high half of
 * the result is whatever the index arithmetic left in eax, as in the original.
 */
uint32_t __cdecl Mission_SideWord(int side);

/* ---- mission/objective_evaluate.c ---- */
/*
 * Sound of row j of side (only for the current side [g_ownSide] and while g_missions.announced[j] is 0): code 5
 * uses the text +0x89 (with [0x101c469c]), code 6 the text +0x99 (with [0x101c468c]); when that name contains
 * "avon" / "avos" the byte +0x8c (of the +0x89 name, for both codes) gets 's' / 'n' by the dword +0x613 of the
 * current block, the name is copied and given to
 * SaveGame_Open and Radio_QueueOne, "%s %s" of text +0xad is collapsed with Str_CollapseSpaces when its first
 * character is not a space and byte +0x74 is set (the global empty text 0x10179d34 otherwise). Then the flag is
 * set. Returns 1. NOTE: with a code other than 5 or 6 the original reads two uninitialised locals (the callers
 * only pass 5 and 6).
 */
int __cdecl Objective_RowSound(int side, int j, int code);
/*
 * The same for the side's own texts: code 2 text +0x18 (also [0x10179d30] = 1 and Net_SendHostOnce in network
 * games), code 3 text +0x28, code 4 "BET68"; nothing while [0x10179d30] and [0x1015ec58] are set or for another
 * side. Returns 1. NOTE: with any other code the name given to Radio_QueueOne is an uninitialised local in the
 * original (Objective_EvaluateAll can pass 0).
 */
int __cdecl Objective_SideSound(int side, int code);
/*
 * Evaluates row j of side: a row in state 5 or 6, or one Objective_RowPasses rejects, gets byte +0x73 = 0. Otherwise
 * the first time (+0x67 = -1) +0x67 = g_objectiveTime and +0x73 = 1; the dword +2 selects the test over the ids at
 * +0xef (Target_FlagsOf / Net_UnitIsLocal / Target_Lookup / Target_LinkOf / 0x1007a005 / 0x1007a4af / 0x1007a955, see
 * the code) giving `ok` and `all`, then (with `expired` = g_objectiveTime - +0x67 > +0x6f) the same dword selects
 * the outcome: state 5 (with Objective_RowSound(side, j, 5)), 6 or 8, side commands 0x10000 / 0x20000 (state 2 or 3
 * of the side +0xa9 through Objective_SideSound), the byte +0x74 of another row toggled (0x40000), other rows set to
 * state 6 / 5 or reset (0x80000..0x400000). The state is
 * stored at +0 and +0x6b = g_objectiveTime unless it is 3.
 * NOTE: for dword +2 = 0x400000 the original clears g_missions.announced[i] with the loop counter i that no loop
 * of this call has set (a stale stack word); this C uses 0 there.
 */
void __cdecl Objective_EvaluateRow(int side, int j);
/*
 * Per-frame walk: g_objectiveTime = [0x1015dc78] / 0xb5, then for every side all rows through Objective_EvaluateRow; a side
 * in state 0 moves to 2 (all flagged rows done, or [0x10179d2c]), 3 (a flagged row failed) or 4 (time +0xc
 * over) with Objective_SideSound and +8 = g_objectiveTime; the current side in another state (networked or
 * [0x1015f1e8] = 0) sets [0x1015f1fc] once all sides are done (Net_SendAe10 when networked). The first row
 * Objective_RowPasses accepts without high bits in +2 becomes g_missions.currentRow[side]; when it changes, a row of kind
 * 0x4000 marks its ids (PTRTAB(i) +0x150 or 0x109e9bec + i * 0x50 = 0x80000000) and Group_OrderNone(side) runs.
 */
void __cdecl Objective_EvaluateAll(void);

#endif
