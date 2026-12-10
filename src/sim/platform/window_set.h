#ifndef HG_SIM_PLATFORM_WINDOW_SET_H
#define HG_SIM_PLATFORM_WINDOW_SET_H
#include <stdint.h>
#include "../ai/entry_collect.h"
#include "../util/access.h"

/* Switches the window style and placement for mode rec[1] (2 = windowed) and the cursor; sets [0x1015e9bc]. */
void __cdecl Window_SetMode(const uint32_t *rec);

#endif
