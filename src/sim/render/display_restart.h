#ifndef HG_SIM_RENDER_DISPLAY_RESTART_H
#define HG_SIM_RENDER_DISPLAY_RESTART_H
#include <stdint.h>
#include "../ai/display_restart.h"
#include <stddef.h>

/* Calls the function at +0x14 of the record [0x1015e68c] and the one at +0x10 of the record [0x1015e688] (each only when the record exists), then sets [0x1013a2c8] = 1. */
void __cdecl Display_Restart(void);

/* Rebuilds four multiples (5, 7, 0x11, 0x13) of [0x1013abc8] / 0x18 at 0x1015eba0.. and a few related state values. */
void __cdecl Sky_SetupDay(void);

#endif
