#ifndef HG_SIM_HUD_COCKPIT_LOAD_2_H
#define HG_SIM_HUD_COCKPIT_LOAD_2_H
#include <stdint.h>
#include "../data/missions.h"
#include "../menu/objective_add.h"

/*
 * For the block of the current entry of 0x109e8b40: Cockpit_LoadLayout(block +0x613), Cockpit_ScaleRects, then for each of
 * the 14 entries of the table 0x10149958 that has +0 and +0x18 set: stores 0x109e3e20 through +0x18 and that value
 * through +0; 0x10074cea(entry, index); then the check functions (+0x14) of the block +0x80 and of its
 * +0xc sub-blocks (pointers at +0x28 + 0x14 * i) are called with (entry, block); an entry for which any check
 * gives 0 (or that has no block) is removed from the table.
 */
void __cdecl Cockpit_Load(void);

/*
 * For an object with word +4 set and dword +0x30 not 0, 1 or 2 that has a pair +0xf4: calls 0x100782a9(obj),
 * with the 20-byte entry of g_viewRects at index +0xc and the 20 bytes at [+0xec] replaced by the rectangle of
 * Anim_FrameRectAlt(0, pair) for the call when there is one (the pair is first passed to Pair_Start unless +0xf8 is
 * 1). Then +0xf8 = [0x109e89d8].
 */
void __cdecl Hud_DrawPaneRect(HudPtr obj);

#endif
