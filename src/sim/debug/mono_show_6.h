#ifndef HG_SIM_DEBUG_MONO_SHOW_6_H
#define HG_SIM_DEBUG_MONO_SHOW_6_H
#include <stdint.h>
#include "../ai/unit_anim.h"
#include "../libm/hg_math.h"

/*
 * Prints the record list on the mono screen (when [0x10a3ade8] is set): a title line at row 3, and for each
 * record PTRTAB(i), i < [0x1015dc64], a line (format 0x10131158) at row +4 of its dword +4 (when below 25),
 * marked '>' for the record [0x1015ef14], attribute 7, or 0xf when bit 4 of +0x4f0 of its block +0x28 is clear.
 */
void __cdecl Mono_ShowUnits(void);

#endif
