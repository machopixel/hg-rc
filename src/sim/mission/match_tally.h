#ifndef HG_SIM_MISSION_MATCH_TALLY_H
#define HG_SIM_MISSION_MATCH_TALLY_H
#include <stdint.h>
#include "../misc/match_tally.h"

/* ---- mission/match_tally.c ---- */
/*
 * For every record i < [0x1015dc64]: Gear_ScaleDamage(i) and the word counter [0x1016541a] / [0x1016541e] / [0x1016541c]
 * of Unit_SideOf(i) == 0 / 1 / 2 is incremented. For every entry i < [0x1015dc68] of the 0x50-byte table at
 * 0x109e9ba8: the counter [0x10165420] / [0x10165424] / [0x10165422] of Target_SideOf(i) == 0 / 1 / 2, and when
 * SceneObj_Value2c(entry dword +0) gives a record whose dword +0x8c is set, the entry's dword +0xc = trunc(float +0x50 of
 * that block).
 */
void __cdecl Match_TallyStart(void);

#endif
