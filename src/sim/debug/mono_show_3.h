#ifndef HG_SIM_DEBUG_MONO_SHOW_3_H
#define HG_SIM_DEBUG_MONO_SHOW_3_H
#include <stdint.h>
#include "../ai/group_give.h"

/* ---- debug/mono_show_3.c ---- */
/*
 * Mono-screen page of star `star`'s missions: a headline "Star %d mission: ..." from the byte +0x38 (0: "%d sec
 * left" / "in progress", 2: "Successful", 3: "Failed", 4: "Out of time"; 1 and above 4 print the line buffer as
 * it was) on row 3, then one row per entry from [0x101303d8] to [0x101303d4] (a window of 0x15 rows moved
 * after the cursor [0x1015d108], blanked by Mono_BlankRows when it moves) with the kind ("Primary  " ...),
 * the key's name from the pair table 0x10130678 and the state. Printed only when [0x10a3ade8] is set.
 */
void __cdecl Mono_ShowMissions(int star);

#endif
