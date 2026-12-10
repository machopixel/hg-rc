#ifndef HG_SIM_DEBUG_MONO_SHOW_7_H
#define HG_SIM_DEBUG_MONO_SHOW_7_H
#include <stdint.h>
#include "../ai/anim_step.h"

/* The AI table of the debug monitor screen (shown while [0x10a3ade8] is set): a header (Mono_PutText) and for each unit a
 * line of side, squad, order, aim, objective, speed, throttle, state, hit, turn and name (Crt_SPrintf) at row id + 4. Each
 * unit is first turned to its wanted aim (Unit_SetTargetKey; +0xf0 for the own unit, else +0x1a8), its block +0xd4..+0xfb put
 * back afterwards; a speed below [0x10111110] stops in the debugger (int 3). Units without an aim or a target are
 * logged (Debug_FileText, 10 times at most: 0x1015d10c). */
void __cdecl Mono_ShowOrders(void);

#endif
