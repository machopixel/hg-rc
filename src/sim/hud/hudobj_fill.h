#ifndef HG_SIM_HUD_HUDOBJ_FILL_H
#define HG_SIM_HUD_HUDOBJ_FILL_H
#include <stdint.h>
#include "../ai/hudobj_fill.h"

/*
 * Three variants of one routine, selected by the offsets they use: obj holds a destination
 * string pointer (+0x1c / +0x44 / +0x6c) and a pointer to the record rec (+0x24 / +0x4c / +0x74)
 * that receives an index at its +0xc. Does nothing when obj or rec is null or rec+8 is 0.
 * Otherwise rec[+0xc] = 0, the string at [0x101c5158] is copied to the destination and
 * every objective i of side [g_ownSide] that is visible and whose type is
 * 0x8000 / 0x8001 / 0x8002 copies its text to the destination and stores i in rec[+0xc].
 */
void __cdecl HudObj_FillFirst(void *obj, void *rec);

void __cdecl HudObj_FillSecond(void *obj, void *rec);

void __cdecl HudObj_FillThird(void *obj, void *rec);

#endif
