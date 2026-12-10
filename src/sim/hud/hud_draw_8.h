/*
 * Functions at 0x10050e7e..0x1005f949: HUD gauges (compass needle and ring, bars, frame), the HG.INI reader, the
 * input mapping files (inputw.map, chords, analog controls), small record files and the hg.log file.
 */
#ifndef HG_SIM_UNSORTED_1005_W8V_H
#define HG_SIM_UNSORTED_1005_W8V_H

#include "../util/access.h"
#include "../view/screen_types.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#define __stdcall
#endif

void __cdecl Hud_DrawStance(HudPtr gauge);

#endif
