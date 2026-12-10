#ifndef HG_SIM_HUD_HUDOBJ_FILL_2_H
#define HG_SIM_HUD_HUDOBJ_FILL_2_H
#include <stdint.h>
#include "../sound/mono_clear.h"

/* With b non-null: runs HudObj_FillFirst, HudObj_FillSecond and HudObj_FillThird on it and returns 1; else 0. a is unused. */
int __cdecl HudObj_FillAll(const void *a, void *b);

#endif
