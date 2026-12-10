#ifndef HG_SIM_DEBUG_MONO_SHOW_2_H
#define HG_SIM_DEBUG_MONO_SHOW_2_H
#include <stdint.h>
#include "../libm/hg_math.h"
#include "../sound/mono_show.h"

/*
 * The mono-screen debug dispatcher: Debug_DrawPaletteLines when [0x1015d01c], Mono_TickSpinner when [0x1012dc9c], then one
 * of each pair: Mono_ShowFrameRate ([0x1015d02c]) or Mono_ShowBlankLine ([0x1015d028]), Mono_CountObjects ([0x1015d034]) or
 * Mono_ShowBlankWide ([0x1015d03c]), Mono_ShowPosition([0x1014cae0]) ([0x1015d040]) or Mono_ShowStatusLines ([0x1015d048]),
 * Mono_ShowMemory ([0x1012dc98]) or Mono_ShowStatusShort ([0x1015d050]), Cache_ShowItemCount ([0x1015d054]) or
 * Cache_ClearItemCount ([0x1015d058]). [0x1015d064] = 1 when [0x1015d068]; when [0x1015d060] and the tick count
 * [0x1015dc78] is past [0x1015d05c]: [0x1015d05c] = ticks + 0xb5 and Mono_PageNone.
 */
void __cdecl Mono_Dispatch(void);

/*
 * When [0x1015d030]: counts frames in [0x1015d07c] and sums the frame ticks [0x1015dc80] in [0x1015d078]; after
 * ten frames (with a positive sum) the rate frames * 0x712 / sum goes to [0x1015d070] (whole) and [0x1015d074]
 * (tenths) and is printed "Framerate .." on the mono screen; both counters restart. With a positive rate it also
 * draws the "F:.. P:.. T:.. V:.." line through 0x1007e29a. Sets [0x1015d028] = 1.
 */
void __cdecl Mono_ShowFrameRate(void);

/*
 * When [0x1015d044] or the mono screen [0x10a3ade8] is on: prints "txyz" (floats pos+0, +4, +8) and "rxyz" (+0x10,
 * +0xc, +0x14) on rows 1 and 2 of the mono screen; with [0x1015d044] draws all six through 0x1007e29a. Sets
 * [0x1015d048] = 1.
 */
void __cdecl Mono_ShowPosition(const float *pos);

/* Prints "Mem " (once, [0x1015d050] = 1) and the number 0 on row 0 of the mono screen; draws it with [0x1015d04c]. */
void __cdecl Mono_ShowMemory(void);

/*
 * Formats "%s  Res:%dx%d  Mem:%ld" (name, the two dwords at [0x109e3da4], mem) for Hud_ShowMessage(text, 0, 0x4f3,
 * 0x50); with the mono screen on also writes "WarThink / Heavy Gear %s %ld" (name, mem) as its top line.
 */
void __cdecl Mono_ShowVersion(const char *name, uint32_t mem);

#endif
