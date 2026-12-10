#ifndef HG_SIM_DEBUG_MONO_COUNT_H
#define HG_SIM_DEBUG_MONO_COUNT_H
#include <stdint.h>
#include "../ai/ai_target.h"
#include "../libm/hg_math.h"

/*
 * Only when [0x10a3ade8] or [0x1015d038] is set: clears the dwords 0x1015d010, 0x1015d018, 0x1015d00c,
 * 0x1015d014, calls World_AllCells, then List_ForEach(list, Mono_AddObjectTotals) for every list of the null-ended table
 * g_visibleCells and for [g_world.apartCell]. With [0x10a3ade8] set it prints the counters on the mono screen: the two
 * title lines and (with [0x1015d038]) Hud_ShowMessage of the summary text once ([0x1015d03c] 0, then 1), then the
 * four counters (format "%4.4d").
 */
void __cdecl Mono_CountObjects(void);

#endif
