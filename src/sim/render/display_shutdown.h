#ifndef HG_SIM_RENDER_DISPLAY_SHUTDOWN_H
#define HG_SIM_RENDER_DISPLAY_SHUTDOWN_H
#include <stdint.h>
#include "../crt/crt_c.h"
#include "../crt/crt_f.h"
#include "../hud/cache_load.h"

/*
 * Display shutdown: kills the timer event 0x1017d5cc (timeKillEvent, timeEndPeriod(0x10199448)) and frees the
 * blocks 0x1017d5d0 and 0x1017d5d4 (HeapFree, 0x1017d5d8 cleared too) when they are set. Then the driver's
 * function +0x20 of the table 0x1015e688 is asked (when 0x1017b920 is set); when it answers 0: 0x1017d5b8/bc take
 * 0x109e3e20/24, 0x100eb070(0x1017d5a0, 0xf0) and the function +0x1c of the table 0x1015e68c is called with the
 * rectangle (x, y, x + 0x27f, y + 0x1df) of 0x10199440 / 0x10199444.
 */
void __cdecl Display_Shutdown(void);

#endif
